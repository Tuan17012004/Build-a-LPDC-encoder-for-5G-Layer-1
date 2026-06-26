/*
 * lifting_table.h - Table 5.3.2-1: Lifting size sets (TS 38.212).
 *
 * 8 lifting sets, moi set co den 8 gia tri Zc.
 * Gia tri -1 = vi tri trong trong set.
 */
#ifndef LIFTING_TABLE_H
#define LIFTING_TABLE_H

#define LIFTING_NUM_SETS  8
#define LIFTING_SET_SIZE  8

/*
 * Tra ve set index iLS (0..7) chua Zc.
 * Tra ve -1 neu Zc khong hop le.
 */
int lifting_get_set_index(int Zc);

/*
 * Kiem tra Zc co nam trong Table 5.3.2-1 khong.
 * Tra ve 1 neu hop le, 0 neu khong.
 */
int lifting_is_valid(int Zc);

/*
 * Tra ve con tro den mang 8 gia tri Zc cua set iLS.
 * Tra ve NULL neu iLS ngoai pham vi 0..7.
 * Gia tri -1 trong mang = vi tri trong.
 */
const int *lifting_get_set(int iLS);

/*
 * In toan bo bang ra stdout (de debug).
 */
void lifting_print_table(void);

#endif /* LIFTING_TABLE_H */
