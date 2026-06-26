/*
 * tb_crc.c - Gan CRC vao Transport Block theo TS 38.212 §5.1.
 */
#include "tb_crc.h"
#include "crc.h"

int tb_crc_len(int A)
{
    return (A > 3824) ? 24 : 16;
}

int tb_crc_attach(unsigned char *b, const unsigned char *a, int A)
{
    int L;
    unsigned int crc_val;

    L = tb_crc_len(A);

    if (L == 24)
        crc_val = crc24a(a, A);
    else
        crc_val = crc16(a, A);

    crc_attach(b, a, A, crc_val, L);

    return A + L;
}
