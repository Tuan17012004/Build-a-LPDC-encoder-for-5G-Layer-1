/*
 * crc.c - Tinh va gan CRC theo TS 38.212 §5.1.
 *
 * Thuat toan: chia da thuc tren GF(2) lay phan du.
 *   Buoc 1 - nap tung bit message vao thanh ghi:
 *       reg = (reg << 1) | bit_dau_vao
 *       neu bit D^crc_bits cua reg == 1: reg ^= poly_full
 *   Buoc 2 - flush crc_bits bit 0 de hoan tat phep chia:
 *       reg = reg << 1
 *       neu bit D^crc_bits == 1: reg ^= poly_full
 *   Ket qua: reg & mask = phan du = CRC
 *
 * poly_full bao gom ca bit D^crc_bits (vi du CRC24A = 0x1864CFB).
 */
#include <string.h>
#include "crc.h"

static unsigned int compute_crc(const unsigned char *bits, int len,
                                 unsigned int poly_full, int crc_bits)
{
    unsigned int reg      = 0;
    unsigned int crc_mask = (1u << crc_bits) - 1u;
    unsigned int top_bit  = 1u << crc_bits;
    int i;

    for (i = 0; i < len; i++) {
        reg = (reg << 1) | (bits[i] & 1u);
        if (reg & top_bit) reg ^= poly_full;
    }
    for (i = 0; i < crc_bits; i++) {
        reg <<= 1;
        if (reg & top_bit) reg ^= poly_full;
    }
    return reg & crc_mask;
}

/* CRC24A: g(D) = D^24+D^23+D^18+D^17+D^14+D^11+D^10+D^7+D^6+D^5+D^4+D^3+D+1 */
unsigned int crc24a(const unsigned char *bits, int len)
{
    return compute_crc(bits, len, 0x1864CFBu, 24);
}

/* CRC24B: g(D) = D^24+D^23+D^6+D^5+D+1 */
unsigned int crc24b(const unsigned char *bits, int len)
{
    return compute_crc(bits, len, 0x1800063u, 24);
}

/* CRC16: g(D) = D^16+D^12+D^5+1 */
unsigned int crc16(const unsigned char *bits, int len)
{
    return compute_crc(bits, len, 0x11021u, 16);
}

void crc_attach(unsigned char *out, const unsigned char *in, int in_len,
                unsigned int crc_val, int crc_bits)
{
    int i;
    memcpy(out, in, (size_t)in_len * sizeof(unsigned char));
    for (i = 0; i < crc_bits; i++)
        out[in_len + i] = (unsigned char)((crc_val >> (crc_bits - 1 - i)) & 1u);
}
