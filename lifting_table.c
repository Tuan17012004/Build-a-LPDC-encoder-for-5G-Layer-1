/*
 * lifting_table.c - Table 5.3.2-1: Lifting size sets (TS 38.212).
 */
#include <stdio.h>
#include "lifting_table.h"

/*
 * Table 5.3.2-1.
 * Hang = set index iLS (0..7).
 * Cot = vi tri trong set (0..7), gia tri -1 = khong ton tai.
 */
static const int LIFT_SETS[LIFTING_NUM_SETS][LIFTING_SET_SIZE] = {
    /* iLS=0 */ {  2,   4,   8,  16,  32,  64, 128, 256 },
    /* iLS=1 */ {  3,   6,  12,  24,  48,  96, 192, 384 },
    /* iLS=2 */ {  5,  10,  20,  40,  80, 160, 320,  -1 },
    /* iLS=3 */ {  7,  14,  28,  56, 112, 224,  -1,  -1 },
    /* iLS=4 */ {  9,  18,  36,  72, 144, 288,  -1,  -1 },
    /* iLS=5 */ { 11,  22,  44,  88, 176, 352,  -1,  -1 },
    /* iLS=6 */ { 13,  26,  52, 104, 208,  -1,  -1,  -1 },
    /* iLS=7 */ { 15,  30,  60, 120, 240,  -1,  -1,  -1 }
};

int lifting_get_set_index(int Zc)
{
    int s, j;
    for (s = 0; s < LIFTING_NUM_SETS; s++)
        for (j = 0; j < LIFTING_SET_SIZE; j++)
            if (LIFT_SETS[s][j] == Zc) return s;
    return -1;
}

int lifting_is_valid(int Zc)
{
    return lifting_get_set_index(Zc) >= 0;
}

const int *lifting_get_set(int iLS)
{
    if (iLS < 0 || iLS >= LIFTING_NUM_SETS) return NULL;
    return LIFT_SETS[iLS];
}

void lifting_print_table(void)
{
    int s, j;
    printf("Table 5.3.2-1: Lifting size sets\n");
    printf("iLS | Zc values\n");
    printf("----+------------------------------------------\n");
    for (s = 0; s < LIFTING_NUM_SETS; s++) {
        printf("  %d |", s);
        for (j = 0; j < LIFTING_SET_SIZE; j++) {
            if (LIFT_SETS[s][j] >= 0)
                printf(" %3d", LIFT_SETS[s][j]);
        }
        printf("\n");
    }
}
