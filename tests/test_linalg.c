#include <assert.h>
#include <math.h>
#include <stdio.h>

#include "linalg.h"

static void test_vec_add_basic(void) {
    const double a[3] = {1.0, 2.0, 3.0};
    const double b[3] = {0.5, -1.0, 4.0};
    double out[3] = {0.0, 0.0, 0.0};
    vec_add(a, b, out, 3);
    assert(fabs(out[0] - 1.5) < 1e-12);
    assert(fabs(out[1] - 1.0) < 1e-12);
    assert(fabs(out[2] - 7.0) < 1e-12);
}

int main(void) {
    test_vec_add_basic();
    printf("test_linalg: all passed\n");
    return 0;
}
