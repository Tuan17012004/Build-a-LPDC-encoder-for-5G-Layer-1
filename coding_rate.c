/*
 * coding_rate.c - Doc va truy xuat coding rate R tu file.
 */
#include <stdio.h>
#include "coding_rate.h"

static double g_rates[MAX_CODING_RATES];
static int    g_count = 0;

int cr_load(const char *fname)
{
    FILE *f;
    double r;

    if (!fname) fname = "coding_rates.txt";

    f = fopen(fname, "r");
    if (!f) {
        fprintf(stderr, "[coding_rate] Khong mo duoc %s\n", fname);
        return 0;
    }

    g_count = 0;
    while (g_count < MAX_CODING_RATES && fscanf(f, "%lf", &r) == 1)
        g_rates[g_count++] = r;

    fclose(f);
    return g_count;
}

int cr_count(void)
{
    return g_count;
}

double cr_get(int idx)
{
    if (idx < 0 || idx >= g_count) return -1.0;
    return g_rates[idx];
}

void cr_print_all(void)
{
    int i;
    printf("Danh sach coding rate (%d gia tri):\n", g_count);
    for (i = 0; i < g_count; i++)
        printf("  [%2d] R = %.4f\n", i, g_rates[i]);
}
