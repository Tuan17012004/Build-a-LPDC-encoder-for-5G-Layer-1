/*
 * coding_rate.h - Doc va truy xuat danh sach coding rate R tu file.
 */
#ifndef CODING_RATE_H
#define CODING_RATE_H

#define MAX_CODING_RATES  64

/*
 * Doc file coding_rates.txt vao bo dem noi bo.
 *  fname : ten file (NULL = dung "coding_rates.txt")
 * Tra ve so gia tri doc duoc, 0 neu loi.
 */
int cr_load(const char *fname);

/*
 * Tra ve so gia tri R hien co.
 */
int cr_count(void);

/*
 * Tra ve gia tri R thu idx (0-based).
 * Tra ve -1.0 neu idx ngoai pham vi.
 */
double cr_get(int idx);

/*
 * In toan bo danh sach ra stdout.
 */
void cr_print_all(void);

#endif /* CODING_RATE_H */
