/*
 * bg_select.c - Chon Base Graph theo TS 38.212 §5.2.2.
 */
#include "bg_select.h"

int bg_select(int A, double R)
{
    if (A <= 292)
        return 2;
    if (A <= 3824 && R <= 0.67)
        return 2;
    if (R <= 0.25)
        return 2;
    return 1;
}

int bg_get_kcb(int bg)
{
    return (bg == 1) ? BG1_KCB : BG2_KCB;
}
