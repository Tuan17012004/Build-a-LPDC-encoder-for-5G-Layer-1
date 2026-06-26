/*
 * tbs_reader.h - Doc va truy xuat du lieu TBS tu file tbs.txt.
 *
 * Dinh dang file: moi hang gom <chieu_dai> <chuoi_bit>
 * Vi du: 102400 10010011...
 *
 * Su dung cap phat dong de ho tro chuoi bit lon (5-6 chu so).
 * Goi tbs_free() khi khong dung nua de giai phong bo nho.
 */
#ifndef TBS_READER_H
#define TBS_READER_H

#define TBS_MAX_ENTRIES  64

/* Mot ban ghi TBS */
typedef struct {
    int            len;   /* Chieu dai chuoi bit             */
    unsigned char *bits;  /* Chuoi bit (moi phan tu = 0/1)   */
} TBSEntry;

/*
 * Doc file tbs.txt vao bo dem noi bo.
 *  fname : ten file (NULL = dung "tbs.txt")
 * Tra ve so ban ghi doc duoc, 0 neu loi.
 */
int tbs_load(const char *fname);

/*
 * Giai phong toan bo bo nho da cap phat.
 */
void tbs_free(void);

/*
 * Tra ve so ban ghi hien co.
 */
int tbs_count(void);

/*
 * Tra ve con tro den ban ghi thu idx (0-based).
 * Tra ve NULL neu idx ngoai pham vi.
 */
const TBSEntry *tbs_get(int idx);

/*
 * In toan bo danh sach ra stdout.
 *  max_bits: so bit toi da in cho moi hang (-1 = in het)
 */
void tbs_print_all(int max_bits);

#endif /* TBS_READER_H */
