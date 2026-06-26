/*
 * crc.h - Tinh va gan CRC theo TS 38.212 §5.1.
 *
 * CRC24A : polynomial 0x864CFB  (dung cho TB khi A > 3824)
 * CRC24B : polynomial 0x800063  (dung cho tung CB khi co phan doan)
 * CRC16  : polynomial 0x1021    (dung cho TB khi A <= 3824)
 */
#ifndef CRC_H
#define CRC_H

/*
 * Tinh CRC24A tren chuoi bits[0..len-1].
 * Moi phan tu la 0 hoac 1.
 * Tra ve gia tri CRC 24-bit.
 */
unsigned int crc24a(const unsigned char *bits, int len);

/*
 * Tinh CRC24B tren chuoi bits[0..len-1].
 * Tra ve gia tri CRC 24-bit.
 */
unsigned int crc24b(const unsigned char *bits, int len);

/*
 * Tinh CRC16 tren chuoi bits[0..len-1].
 * Tra ve gia tri CRC 16-bit.
 */
unsigned int crc16(const unsigned char *bits, int len);

/*
 * Sao chep in[0..in_len-1] vao out[], sau do them crc_bits bit CRC (MSB truoc).
 *   out    : bo dem dau ra, kich thuoc >= in_len + crc_bits
 *   in     : chuoi bit goc
 *   in_len : so bit goc
 *   crc_val: gia tri CRC (tu crc24a/crc24b/crc16)
 *   crc_bits: 24 hoac 16
 */
void crc_attach(unsigned char *out, const unsigned char *in, int in_len,
                unsigned int crc_val, int crc_bits);

#endif /* CRC_H */
