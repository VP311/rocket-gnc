#ifndef ROCKET_GNC_LINALG_H
#define ROCKET_GNC_LINALG_H

#include <stddef.h>

/* Row-major dense matrices stored as flat double arrays.
 * Access element (i, j) of an MxN matrix A via A[i*N + j]. */
#define MAT_IDX(ncols, i, j) ((size_t) (i) * (size_t) (ncols) + (size_t) (j))

/* out = a + b, all length n. Buffers must not alias. */
void vec_add(const double *a, const double *b, double *out, size_t n);

#endif /* ROCKET_GNC_LINALG_H */
