/*
 * basegraph.c - Load va truy xuat base graph BG1/BG2 (Table 5.3.2-2/5.3.2-3).
 */
#include <stdio.h>
#include <string.h>
#include "basegraph.h"

/* Luu shift values: [bg-1][iLS][row][col] */
static int g_bg1[BG_NUM_SETS][BG1_ROWS][BG1_COLS];
static int g_bg2[BG_NUM_SETS][BG2_ROWS][BG2_COLS];

/* Trang thai load */
static int g_loaded[3] = {0, 0, 0}; /* index 1=BG1, 2=BG2 */

/* ------------------------------------------------------------------ */

static void reset_bg1(void)
{
    int s, r, c;
    for (s = 0; s < BG_NUM_SETS; s++)
        for (r = 0; r < BG1_ROWS; r++)
            for (c = 0; c < BG1_COLS; c++)
                g_bg1[s][r][c] = -1;
}

static void reset_bg2(void)
{
    int s, r, c;
    for (s = 0; s < BG_NUM_SETS; s++)
        for (r = 0; r < BG2_ROWS; r++)
            for (c = 0; c < BG2_COLS; c++)
                g_bg2[s][r][c] = -1;
}

/* ------------------------------------------------------------------ */

int bg_load(int bg)
{
    const char *fname = (bg == 1) ? "bg1.txt" : "bg2.txt";
    int rows = bg_rows(bg);
    int cols = bg_cols(bg);
    FILE *f;
    int r, c, v[BG_NUM_SETS], s, count = 0;

    if (bg == 1) reset_bg1();
    else         reset_bg2();

    f = fopen(fname, "r");
    if (!f) {
        fprintf(stderr, "[basegraph] Khong mo duoc %s\n", fname);
        return 0;
    }

    while (1) {
        int n = fscanf(f, "%d %d %d %d %d %d %d %d %d %d",
                       &r, &c,
                       &v[0], &v[1], &v[2], &v[3],
                       &v[4], &v[5], &v[6], &v[7]);
        if (n != 10) break;

        if (r < 0 || r >= rows || c < 0 || c >= cols) {
            fprintf(stderr, "[basegraph] BG%d: chi so ngoai pham vi (%d,%d)\n",
                    bg, r, c);
            continue;
        }

        for (s = 0; s < BG_NUM_SETS; s++) {
            if (bg == 1) g_bg1[s][r][c] = v[s];
            else         g_bg2[s][r][c] = v[s];
        }
        count++;
    }

    fclose(f);
    g_loaded[bg] = 1;
    return count;
}

/* ------------------------------------------------------------------ */

int bg_get_shift(int bg, int iLS, int row, int col)
{
    if (iLS < 0 || iLS >= BG_NUM_SETS) return -1;

    if (bg == 1) {
        if (row < 0 || row >= BG1_ROWS || col < 0 || col >= BG1_COLS) return -1;
        if (!g_loaded[1]) bg_load(1);
        return g_bg1[iLS][row][col];
    } else {
        if (row < 0 || row >= BG2_ROWS || col < 0 || col >= BG2_COLS) return -1;
        if (!g_loaded[2]) bg_load(2);
        return g_bg2[iLS][row][col];
    }
}

int bg_has_edge(int bg, int row, int col)
{
    /* Kiem tra bat ky set nao co shift >= 0 thi co ket noi */
    int s;
    for (s = 0; s < BG_NUM_SETS; s++)
        if (bg_get_shift(bg, s, row, col) >= 0) return 1;
    return 0;
}

int bg_rows(int bg) { return (bg == 1) ? BG1_ROWS : BG2_ROWS; }
int bg_cols(int bg) { return (bg == 1) ? BG1_COLS : BG2_COLS; }
int bg_kb(int bg)   { return (bg == 1) ? BG1_KB   : BG2_KB;   }

/* ------------------------------------------------------------------ */

void bg_print_info(int bg, int iLS)
{
    int rows = bg_rows(bg);
    int cols = bg_cols(bg);
    int kb   = bg_kb(bg);
    int r, c, edges = 0;

    if (!g_loaded[bg]) bg_load(bg);

    printf("=== Base Graph %d (Table 5.3.2-%d) ===\n", bg, bg + 1);
    printf("Kich thuoc : %d hang x %d cot\n", rows, cols);
    printf("Kb         : %d cot thong tin\n", kb);
    printf("Parity cols: %d\n", rows);

    /* Dem so canh */
    for (r = 0; r < rows; r++)
        for (c = 0; c < cols; c++)
            if (bg_has_edge(bg, r, c)) edges++;
    printf("So canh    : %d\n", edges);

    if (iLS >= 0 && iLS < BG_NUM_SETS) {
        printf("\nCau truc (iLS=%d), 'x'=co canh, '.'=khong:\n", iLS);
        printf("     ");
        for (c = 0; c < cols && c < 40; c++) printf("%2d", c % 10);
        printf("\n");
        for (r = 0; r < rows; r++) {
            printf("%3d: ", r);
            for (c = 0; c < cols && c < 40; c++) {
                int v = bg_get_shift(bg, iLS, r, c);
                printf(" %c", (v >= 0) ? 'x' : '.');
            }
            printf("\n");
        }
    }
}
