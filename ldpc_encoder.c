/*
 * ldpc_encoder.c - LDPC encoding theo TS 38.212 §5.3.2.
 */
#include "ldpc_encoder.h"
#include "basegraph.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

/* out[k] = in[(k+v) mod Zc]  <=>  P^v x in */
static void rotate_block(unsigned char *out, const unsigned char *in, int v, int Zc)
{
    v = ((v % Zc) + Zc) % Zc; // Tính module cho phép nhân
    if (v == 0) { memcpy(out, in, Zc); return; } //Hàm memcpy copy Zc byte từ dữ liệu chưa con trỏ in sang vị trí được chỉ định bởi con trỏ out
    memcpy(out,          in + v, Zc - v); //Dịch phải v lần, Zc-v bit từ vị trí v đến Zc-1 sang vị trí 0 đến Zc-v-1
    memcpy(out + Zc - v, in,     v); //v bit từ vị trí 0 đến v-1 sang vị trí Zc-v đến Zc-1
}

static void xor_block(unsigned char *out, const unsigned char *in, int Zc)
{
    int i;
    for (i = 0; i < Zc; i++) out[i] ^= in[i];
}

/* ------------------------------------------------------------------ */
/* Pha 1: Gauss-Jordan GF(2) cho 4 core parity block                  */
/* ------------------------------------------------------------------ */

#define CORE_ROWS  4
#define MAX_ZC_    384
#define CORE_N    (CORE_ROWS * MAX_ZC_) // Số lượng hàng tối đa có thể có trong ma trận Hbg khi chuyển sang ma trận H với 4 hàng đầu của Hbg
#define CORE_AUG  ((CORE_N + 1 + 63) / 64 + 1) 

static int solve_core(unsigned char *w_out, const unsigned char *S,
                      int Zc, int iLS, int bg, int Kb_max)
{
    static uint64_t M[CORE_N][CORE_AUG]; // Tạo ra một mảng tĩnh có kích thước CORE_N x CORE_AUG
    int n     = CORE_ROWS * Zc; // Số hàng thực tế trong ma trận Hbg khi chuyển sang ma trận H với 4 hàng đầu của Hbg
    int aug_w = (n + 1 + 63) / 64; 
    int i, q, r, rr, ww;

    for (i = 0; i < n; i++) // Bắt đầu tại từng hàng
        memset(M[i], 0, sizeof(uint64_t) * (size_t)aug_w); // Khởi tạo tất cả các phần tử của mảng M thành 0 bắt đầu tại con trỏ tại M[i] và kích thước là sizeof(uint64_t) * aug_w
    
    // Khởi tạo ma trận H cho 4 hàng đầu tiên của Hbg 
    for (i = 0; i < CORE_ROWS; i++) {
        for (q = 0; q < CORE_ROWS; q++) {
            int v = bg_get_shift(bg, iLS, i, Kb_max + q); //Trả về giá trị Vi,j, Kb_max = 22 đối với BG1 và 10 đối với BG2
            if (v < 0) continue; 
            v = ((v % Zc) + Zc) % Zc; //Tính giá trị Pi,j
            //Ở mỗi vị trí i,q của Hbgm tạo một ma trận đơn vị kích thước Zc x Zc, ta tìm vị trí bit 1 sau khi dịch
            for (r = 0; r < Zc; r++) {
                int row = i * Zc + r; //Chỉ số hàng trong ma trận Hbg khi chuyển sang ma trận H
                int col = q * Zc + (r + v) % Zc; //Chỉ số cột với vị trí cần đặt bit 1 sau khi dịch, r tương ứng với vị trí bit 1 trong ma trận đơn vị
                M[row][col >> 6] |= (uint64_t)1u << (col & 63);  //OR vị 
            }
        }
        //
        for (r = 0; r < Zc; r++) {
            int row = i * Zc + r;
            if (S[row])
                M[row][n >> 6] |= (uint64_t)1u << (n & 63);
        }
    }

    /* Gauss-Jordan GF(2) */
    for (i = 0; i < n; i++) {
        int found = -1;
        for (rr = i; rr < n; rr++)
            if ((M[rr][i >> 6] >> (i & 63)) & 1u) { found = rr; break; }
        if (found < 0) return -1;

        if (found != i) {
            for (ww = 0; ww < aug_w; ww++) {
                uint64_t t = M[i][ww];
                M[i][ww] = M[found][ww]; M[found][ww] = t;
            }
        }

        for (rr = 0; rr < n; rr++) {
            if (rr != i && ((M[rr][i >> 6] >> (i & 63)) & 1u)) {
                for (ww = 0; ww < aug_w; ww++)
                    M[rr][ww] ^= M[i][ww];
            }
        }
    }

    for (i = 0; i < n; i++)
        w_out[i] = (unsigned char)((M[i][n >> 6] >> (n & 63)) & 1u);

    return 0;
}

/* ------------------------------------------------------------------ */
/* Interface cong khai                                                  */
/* ------------------------------------------------------------------ */

int ldpc_output_len(int bg, int Zc)
{
    return (((bg == 1) ? BG1_COLS : BG2_COLS) - 2) * Zc;
}

int ldpc_encode_block(unsigned char *d, const unsigned char *c,
                      const CBParams *p, int bg)
{
    int Zc     = p->Zc;
    int iLS    = p->iLS;
    int K      = p->K;
    int Kb     = p->Kb;
    int Kb_max = bg_kb(bg);
    int nb     = (bg == 1) ? BG1_COLS : BG2_COLS;
    int mb     = (bg == 1) ? BG1_ROWS : BG2_ROWS;
    int N      = (nb - 2) * Zc;
    int mp     = nb - Kb_max;
    int offset = (Kb_max - Kb) * Zc;
    int i, i2, j, q, k;
    int total_found, iter_found;
    unsigned char *S      = NULL;
    unsigned char *w      = NULL;
    unsigned char *tmp    = NULL;
    int           *w_known = NULL;

    if (bg_load(bg) < 0) return -1;

    S       = (unsigned char *)calloc((size_t)(mb * Zc), 1);
    w       = (unsigned char *)calloc((size_t)((nb - Kb) * Zc), 1);
    w_known = (int *)calloc((size_t)mp, sizeof(int));
    tmp     = (unsigned char *)malloc((size_t)Zc);
    if (!S || !w || !w_known || !tmp) goto fail;

    /* BUOC 0: S = H_sys x c */
    for (i = 0; i < mb; i++) {
        for (j = 0; j < Kb; j++) {
            int v = bg_get_shift(bg, iLS, i, j);
            if (v < 0) continue;
            rotate_block(tmp, c + j * Zc, v, Zc);
            xor_block(S + i * Zc, tmp, Zc);
        }
    }

    /* BUOC 1: Giai core parities w_0..w_3 bang Gauss-Jordan */
    if (solve_core(w + offset, S, Zc, iLS, bg, Kb_max) != 0) {
        fprintf(stderr, "[ldpc_encoder] Khong giai duoc core parities\n");
        goto fail;
    }

    total_found = CORE_ROWS;
    for (q = 0; q < CORE_ROWS; q++) {
        w_known[q] = 1;
        for (i2 = 0; i2 < mb; i2++) {
            int v2 = bg_get_shift(bg, iLS, i2, Kb_max + q);
            if (v2 < 0) continue;
            rotate_block(tmp, w + offset + q * Zc, v2, Zc);
            xor_block(S + i2 * Zc, tmp, Zc);
        }
    }

    /* BUOC 2: Back-substitution staircase parities w_4..w_{mp-1} */
    iter_found = 1;
    while (iter_found && total_found < mp) {
        iter_found = 0;
        for (i = 0; i < mb; i++) {
            int unk = 0, unk_q = -1;
            for (q = 0; q < mp; q++)
                if (!w_known[q] && bg_get_shift(bg, iLS, i, Kb_max + q) >= 0) {
                    unk++; unk_q = q;
                }
            if (unk != 1) continue;

            {
                int v    = bg_get_shift(bg, iLS, i, Kb_max + unk_q);
                int vinv = (v == 0) ? 0 : Zc - (v % Zc);
                rotate_block(w + offset + unk_q * Zc, S + i * Zc, vinv, Zc);
            }
            w_known[unk_q] = 1;
            total_found++;
            iter_found = 1;

            for (i2 = 0; i2 < mb; i2++) {
                int v2 = bg_get_shift(bg, iLS, i2, Kb_max + unk_q);
                if (v2 < 0) continue;
                rotate_block(tmp, w + offset + unk_q * Zc, v2, Zc);
                xor_block(S + i2 * Zc, tmp, Zc);
            }
        }
    }

    if (total_found < mp) {
        fprintf(stderr, "[ldpc_encoder] Khong giai duoc het parity (%d/%d)\n",
                total_found, mp);
        goto fail;
    }

    /* BUOC 3: d = [c_sys | w] */
    for (k = 2 * Zc; k < K; k++)
        d[k - 2 * Zc] = c[k];
    for (k = K; k < N + 2 * Zc; k++)
        d[k - 2 * Zc] = w[k - K];

    free(S); free(w); free(w_known); free(tmp);
    return N;

fail:
    free(S); free(w); free(w_known); free(tmp);
    return -1;
}
