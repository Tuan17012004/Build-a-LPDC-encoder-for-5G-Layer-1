/*
 * tbs_reader.c - Doc va truy xuat du lieu TBS tu file tbs.txt.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tbs_reader.h"

static TBSEntry g_entries[TBS_MAX_ENTRIES];
static int      g_count = 0;

int tbs_load(const char *fname)
{
    FILE *f;
    int len, i;
    char ch;

    if (!fname) fname = "tbs.txt";

    tbs_free();

    f = fopen(fname, "r");
    if (!f) {
        fprintf(stderr, "[tbs_reader] Khong mo duoc %s\n", fname);
        return 0;
    }

    while (g_count < TBS_MAX_ENTRIES) {
        /* Doc chieu dai */
        if (fscanf(f, "%d ", &len) != 1) break;

        /* Bo qua dong comment */
        if (len <= 0) {
            while ((ch = (char)fgetc(f)) != '\n' && ch != EOF);
            continue;
        }

        /* Cap phat bo nho cho chuoi bit */
        g_entries[g_count].bits = (unsigned char *)malloc(len * sizeof(unsigned char));
        if (!g_entries[g_count].bits) {
            fprintf(stderr, "[tbs_reader] Khong du bo nho cho entry %d (len=%d)\n",
                    g_count, len);
            break;
        }

        /* Doc tung ky tu bit */
        for (i = 0; i < len; i++) {
            ch = (char)fgetc(f);
            g_entries[g_count].bits[i] = (ch == '1') ? 1 : 0;
        }
        g_entries[g_count].len = len;
        g_count++;
    }

    fclose(f);
    return g_count;
}

void tbs_free(void)
{
    int i;
    for (i = 0; i < g_count; i++) {
        free(g_entries[i].bits);
        g_entries[i].bits = NULL;
        g_entries[i].len  = 0;
    }
    g_count = 0;
}

int tbs_count(void)
{
    return g_count;
}

const TBSEntry *tbs_get(int idx)
{
    if (idx < 0 || idx >= g_count) return NULL;
    return &g_entries[idx];
}

void tbs_print_all(int max_bits)
{
    int i, j, lim;
    printf("Danh sach TBS (%d ban ghi):\n", g_count);
    printf("%-5s  %-8s  %s\n", "IDX", "LEN", "BITS");
    printf("-----  --------  --------\n");
    for (i = 0; i < g_count; i++) {
        lim = (max_bits < 0 || max_bits > g_entries[i].len)
              ? g_entries[i].len : max_bits;
        printf("[%2d]   %6d    ", i, g_entries[i].len);
        for (j = 0; j < lim; j++)
            printf("%d", g_entries[i].bits[j]);
        if (lim < g_entries[i].len) printf("...");
        printf("\n");
    }
}
