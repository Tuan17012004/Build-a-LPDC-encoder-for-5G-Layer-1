/*
 * ldpc_encoder.h - LDPC encoding theo TS 38.212 §5.3.2.
 *
 * Dau vao : c[0..K-1] — mot code block sau segmentation (K = Kb*Zc bit)
 * Dau ra  : d[0..N-1] — bit sau encode
 *             N = (nb-2)*Zc = 66*Zc (BG1) hoac 50*Zc (BG2)
 *
 * Bo cuc d[]:
 *   d[0 .. K-2Zc-1]    = c[2Zc .. K-1]          (he thong, bo 2 block dau)
 *   d[K-2Zc .. N-1]    = w[0 .. (nb-Kb)*Zc-1]   (parity)
 */
#ifndef LDPC_ENCODER_H
#define LDPC_ENCODER_H

#include "cb_params.h"

/*
 * Tra ve kich thuoc dau ra N = (nb-2)*Zc.
 */
int ldpc_output_len(int bg, int Zc);

/*
 * LDPC encode mot code block.
 *   d   : mang dau ra, kich thuoc >= ldpc_output_len(bg, Zc)
 *   c   : mang dau vao K bit (tu cb_segment)
 *   p   : tham so tu cb_calc_params
 *   bg  : base graph (1 hoac 2)
 * Tra ve N neu thanh cong, -1 neu loi.
 */
int ldpc_encode_block(unsigned char *d, const unsigned char *c,
                      const CBParams *p, int bg);

#endif /* LDPC_ENCODER_H */
