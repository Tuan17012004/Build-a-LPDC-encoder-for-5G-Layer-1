/*
 * bg_select.h - Chon Base Graph theo TS 38.212 §5.2.2.
 */
#ifndef BG_SELECT_H
#define BG_SELECT_H

#define BG1_KCB  8448
#define BG2_KCB  3840

/*
 * Chon base graph tu chieu dai TBS A (bit) va coding rate R.
 * Tra ve 1 (BG1) hoac 2 (BG2).
 *
 * Quy tac (§5.2.2):
 *   BG2 neu: A <= 292
 *         hoac (A <= 3824 va R <= 0.67)
 *         hoac R <= 0.25
 *   BG1 trong moi truong hop con lai.
 */
int bg_select(int A, double R);

/*
 * Tra ve Kcb tuong ung voi base graph bg (1 hoac 2).
 * BG1 -> 8448, BG2 -> 3840.
 */
int bg_get_kcb(int bg);

#endif /* BG_SELECT_H */
