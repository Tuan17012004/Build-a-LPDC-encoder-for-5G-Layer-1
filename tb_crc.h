/*
 * tb_crc.h - Gan CRC vao Transport Block theo TS 38.212 §5.1.
 *
 * A > 3824 : dung CRC24A (L = 24), output B = A + 24
 * A <= 3824: dung CRC16  (L = 16), output B = A + 16
 */
#ifndef TB_CRC_H
#define TB_CRC_H

/*
 * Tinh va gan CRC vao TB.
 *   a    : mang bit dau vao (TBS), moi phan tu = 0 hoac 1
 *   A    : so bit cua TBS
 *   b    : mang bit dau ra, kich thuoc >= A + 24
 * Tra ve B = tong so bit sau khi gan CRC (A+24 hoac A+16).
 */
int tb_crc_attach(unsigned char *b, const unsigned char *a, int A);

/*
 * Tra ve do dai CRC tuong ung voi A.
 * A > 3824 -> 24, nguoc lai -> 16.
 */
int tb_crc_len(int A);

#endif /* TB_CRC_H */
