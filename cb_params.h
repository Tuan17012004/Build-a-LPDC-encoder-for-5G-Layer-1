/*
 * cb_params.h - Phan doan code block theo TS 38.212 §5.2.2.
 *
 * Dau vao : B (so bit sau TB CRC), bg (1 hoac 2)
 * Dau ra  : C, L, Bp, Kb, Zc, iLS, K trong cau truc CBParams
 *
 *   C   = so luong code block
 *   L   = do dai CRC them vao moi CB (0 hoac 24)
 *   Bp  = so bit moi CB (bao gom CB CRC) = ceil((B + C*L) / C)
 *   Kb  = so hang information cua BG (BG1=22, BG2 phu thuoc B)
 *   Zc  = lifting size nho nhat thoa Kb*Zc >= Bp
 *   iLS = chi so tap lifting trong bang 5.3.2-1 (0..7)
 *   K   = kich thuoc dau vao LDPC encoder = Kb * Zc
 */
#ifndef CB_PARAMS_H
#define CB_PARAMS_H

typedef struct {
    int C;    /* so luong code block                    */
    int L;    /* do dai CB CRC: 0 (khong co) hoac 24   */
    int Bp;   /* so bit moi CB (bao gom CB CRC)         */
    int Kb;   /* so hang information cua BG             */
    int Zc;   /* lifting size                           */
    int iLS;  /* chi so tap lifting (0..7), -1 neu loi  */
    int K;    /* kich thuoc dau vao LDPC = Kb * Zc      */
} CBParams;

/*
 * Tinh day du cac tham so phan doan CB.
 *   B   : tong so bit sau TB CRC (ket qua cua tb_crc_attach)
 *   bg  : base graph (1 hoac 2)
 *   out : dia chi cau truc nhan ket qua
 * Tra ve 0 neu thanh cong, -1 neu khong tim duoc Zc hop le.
 */
int cb_calc_params(int B, int bg, CBParams *out);

/*
 * Phan doan b[0..B-1] thanh C code block, moi block K bit.
 *   blocks : mang dau ra, kich thuoc >= C * K (do caller cap phat)
 *   b      : mang bit sau TB CRC
 *   B      : so bit cua b[]
 *   p      : tham so tu cb_calc_params
 *
 * Bo cuc moi CB trong blocks[r*K .. (r+1)*K-1]:
 *   [F bit filler=0 | Bp-L bit message | L bit CRC24B]
 *   voi F = K - Bp
 */
void cb_segment(unsigned char *blocks, const unsigned char *b, int B,
                const CBParams *p);

#endif /* CB_PARAMS_H */
