/*
 * main.c - Ket noi toan bo pipeline LDPC theo TS 38.212.
 *
 * Pipeline:
 *   TBS (A bit)
 *     -> tb_crc_attach       -> B bit (them CRC24A hoac CRC16)
 *     -> bg_select           -> BG1 hoac BG2
 *     -> cb_calc_params      -> CBParams (C, Bp, K, Zc, iLS, Kb, L)
 *     -> cb_segment          -> C khoi, moi khoi K bit
 *     -> ldpc_encode_block   -> moi khoi cho N bit output
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "tbs_reader.h"
#include "coding_rate.h"
#include "bg_select.h"
#include "tb_crc.h"
#include "cb_params.h"
#include "ldpc_encoder.h"

#define SMALL_TBS_THRESHOLD 64

static void print_bits(const char *label, const unsigned char *bits, int n)
{
    int k;
    printf("  %-22s(%4d bit): ", label, n);
    for (k = 0; k < n; k++) printf("%d", bits[k]);
    printf("\n");
}

int main(void)
{
    int i, r, ci;

    if (tbs_load(NULL) == 0) {
        fprintf(stderr, "Loi: khong doc duoc tbs.txt\n");
        return 1;
    }
    if (cr_load(NULL) == 0) {
        fprintf(stderr, "Loi: khong doc duoc coding_rates.txt\n");
        return 1;
    }

    printf("%-6s %-5s %-5s %-6s %-6s\n",
           "TBS#", "BG", "Zc", "K(in)", "N(out)");
    printf("----------------------------------\n");

    for (i = 0; i < tbs_count(); i++) {
        const TBSEntry *tbs = tbs_get(i);
        int A = tbs->len;
        for (r = 0; r < cr_count(); r++) {
            double R = cr_get(r);
            clock_t t_start = clock();
            int bg = bg_select(A, R);

            unsigned char *b = (unsigned char *)malloc((size_t)(A + 24));
            if (!b) return 1;
            int B = tb_crc_attach(b, tbs->bits, A);

            CBParams p;
            if (cb_calc_params(B, bg, &p) != 0) { free(b); continue; }

            unsigned char *blocks = (unsigned char *)calloc((size_t)(p.C * p.K), 1);
            if (!blocks) { free(b); return 1; }
            cb_segment(blocks, b, B, &p);

            int N = ldpc_output_len(bg, p.Zc);
            unsigned char *d = (unsigned char *)malloc((size_t)N);
            if (!d) { free(b); free(blocks); return 1; }

            int ok = 1;
            for (ci = 0; ci < p.C; ci++) {
                if (ldpc_encode_block(d, blocks + (size_t)ci * p.K, &p, bg) != N)
                    { ok = 0; break; }
            }

            clock_t t_end = clock();
            double ms = (double)(t_end - t_start) * 1000.0 / CLOCKS_PER_SEC;
            printf("%-6d BG%-3d %-5d %-6d %-6d  %s  %.3f ms\n",
                   i, bg, p.Zc, p.K, N, ok ? "OK" : "FAIL", ms);

            if (ok && A <= SMALL_TBS_THRESHOLD) {
                char label[32];

                print_bits("Input TBS", tbs->bits, A);
                print_bits("Sau TB-CRC", b, B);

                for (ci = 0; ci < p.C; ci++) {
                    snprintf(label, sizeof(label),
                             p.C > 1 ? "Khoi[%d] (co filler)" : "Khoi[%d]", ci);
                    print_bits(label, blocks + (size_t)ci * p.K, p.K);
                }

                ldpc_encode_block(d, blocks + (size_t)(p.C - 1) * p.K, &p, bg);
                snprintf(label, sizeof(label),
                         p.C > 1 ? "Encoded CB[%d]" : "Encoded", p.C - 1);
                print_bits(label, d, N);
                printf("\n");

                free(b); free(d); free(blocks);
                break;  /* chi in 1 lan cho moi TBS nho */
            }

            free(b);
            free(d);
            free(blocks);
        }
    }

    tbs_free();
    return 0;
}
