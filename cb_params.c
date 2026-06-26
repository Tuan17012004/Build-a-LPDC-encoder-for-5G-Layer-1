/*
 * cb_params.c - Phan doan code block theo TS 38.212 §5.2.2.
 */
#include "cb_params.h"
#include "bg_select.h"
#include "lifting_table.h"
#include "crc.h"

static int ceil_div(int a, int b)
{
    return (a + b - 1) / b;
}

/* Kb cho BG2 phu thuoc B (§5.2.2) */
static int get_kb_bg2(int B)
{
    if (B > 640) return 10;
    if (B > 560) return  9;
    if (B > 192) return  8;
    return 6;
}

static int find_zc(int Kb, int Bp, int *iLS_out, int *zc_out)
{
    int best_zc  = -1;
    int best_ils = -1;
    int s, j;

    for (s = 0; s < LIFTING_NUM_SETS; s++) {
        const int *set = lifting_get_set(s);
        for (j = 0; j < LIFTING_SET_SIZE; j++) {
            int zc = set[j];
            if (zc < 0) break;
            if (Kb * zc >= Bp && (best_zc < 0 || zc < best_zc)) {
                best_zc  = zc;
                best_ils = s;
            }
        }
    }

    *iLS_out = best_ils;
    *zc_out  = best_zc;
    return (best_zc < 0) ? -1 : 0;
}

int cb_calc_params(int B, int bg, CBParams *out)
{
    int Kcb = bg_get_kcb(bg);

    if (B <= Kcb) {
        out->C  = 1;
        out->L  = 0;
        out->Bp = B;
    } else {
        out->L  = 24;
        out->C  = ceil_div(B, Kcb - out->L);
        out->Bp = ceil_div(B + out->C * out->L, out->C);
    }

    out->Kb = (bg == 1) ? 22 : get_kb_bg2(B);

    if (find_zc(out->Kb, out->Bp, &out->iLS, &out->Zc) != 0)
        return -1;

    out->K = out->Kb * out->Zc;
    return 0;
}

void cb_segment(unsigned char *blocks, const unsigned char *b, int B,
                const CBParams *p)
{
    int K   = p->K;
    int Bp  = p->Bp;   /* K' trong pseudo-code */
    int L   = p->L;
    int C   = p->C;
    int msg = Bp - L;  /* K' - L: so bit message moi CB */
    int s   = 0;       /* vi tri hien tai trong b[] */
    int r, k;
    unsigned char *cb;
    unsigned int crc_val;

    for (r = 0; r < C; r++) {
        cb = blocks + r * K;

        /* Buoc 1: sao chep K'-L bit tu b[] vao c[r][0..K'-L-1] */
        for (k = 0; k < msg; k++)
            cb[k] = (s < B) ? b[s++] : 0;

        /* Buoc 2: neu C > 1, tinh CRC24B va them vao c[r][K'-L..K'-1] */
        if (C > 1) {
            crc_val = crc24b(cb, msg);
            for (k = msg; k < Bp; k++)
                cb[k] = (unsigned char)((crc_val >> (L - 1 - (k - msg))) & 1u);
        }

        /* Buoc 3: dien NULL (0) vao c[r][K'..K-1] */
        for (k = Bp; k < K; k++)
            cb[k] = 0;
    }
}
