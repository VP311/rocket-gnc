#include "linalg.h"

void vec_add(const double *a, const double *b, double *out, size_t n) {
    for (size_t i = 0; i < n; ++i) {
        out[i] = a[i] + b[i];
    }
}
