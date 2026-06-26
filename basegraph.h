/*
 * basegraph.h - Base graph tables 5.3.2-2 (BG1) va 5.3.2-3 (BG2).
 *
 * BG1: 46 hang x 68 cot, Kb=22 cot thong tin.
 * BG2: 42 hang x 52 cot, Kb=10 cot thong tin.
 *
 * Moi vi tri (row, col) luu 8 gia tri shift - mot cho moi lifting set.
 * Gia tri -1 = khong co ket noi (zero trong base graph).
 *
 * Du lieu doc tu bg1.txt / bg2.txt (dinh dang: row col v0 v1 v2 v3 v4 v5 v6 v7).
 */
#ifndef BASEGRAPH_H
#define BASEGRAPH_H

/* Kich thuoc base graph */
#define BG1_ROWS   46
#define BG1_COLS   68
#define BG1_KB     22   /* so cot thong tin */

#define BG2_ROWS   42
#define BG2_COLS   52
#define BG2_KB     10

/* So lifting set */
#define BG_NUM_SETS  8

/*
 * Load base graph tu file (bg1.txt hoac bg2.txt).
 *  bg : 1 hoac 2
 * Tra ve so dong doc duoc, 0 neu loi.
 */
int bg_load(int bg);

/*
 * Tra ve shift value V(iLS, row, col) cua base graph bg.
 *  bg   : 1 hoac 2
 *  iLS  : set index (0..7)
 *  row  : chi so hang  (0..BG_ROWS-1)
 *  col  : chi so cot   (0..BG_COLS-1)
 * Tra ve gia tri shift, -1 neu khong co ket noi hoac tham so sai.
 */
int bg_get_shift(int bg, int iLS, int row, int col);

/*
 * Kiem tra vi tri (row, col) co ket noi trong base graph bg khong
 * (bat ky lifting set nao cung duoc).
 * Tra ve 1 neu co ket noi, 0 neu khong.
 */
int bg_has_edge(int bg, int row, int col);

/*
 * Tra ve so hang va so cot cua base graph bg.
 */
int bg_rows(int bg);
int bg_cols(int bg);
int bg_kb(int bg);

/*
 * In thong tin base graph ra stdout (de debug).
 *  bg  : 1 hoac 2
 *  iLS : lifting set muon xem shift values (-1 = chi in cau truc 0/1)
 */
void bg_print_info(int bg, int iLS);

#endif /* BASEGRAPH_H */
