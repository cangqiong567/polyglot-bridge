#include "compute/matrix.h"
#include <stdio.h>
#include <assert.h>
#include <math.h>

int main(void)
{
    pl_matrix_t a, b, c;

    /* Test: 2x3 * 3x2 = 2x2 */
    assert(pl_matrix_create(&a, 2, 3) == PL_OK);
    assert(pl_matrix_create(&b, 3, 2) == PL_OK);

    a.data[0] = 1; a.data[1] = 2; a.data[2] = 3;
    a.data[3] = 4; a.data[4] = 5; a.data[5] = 6;

    b.data[0] = 7;  b.data[1] = 8;
    b.data[2] = 9;  b.data[3] = 10;
    b.data[4] = 11; b.data[5] = 12;

    assert(pl_matrix_mul(&a, &b, &c) == PL_OK);
    assert(c.rows == 2);
    assert(c.cols == 2);

    /* Verify: [1*7+2*9+3*11, 1*8+2*10+3*12; 4*7+5*9+6*11, 4*8+5*10+6*12] */
    assert(fabsf(c.data[0] - 58.0f) < 1e-5f);
    assert(fabsf(c.data[1] - 64.0f) < 1e-5f);
    assert(fabsf(c.data[2] - 139.0f) < 1e-5f);
    assert(fabsf(c.data[3] - 154.0f) < 1e-5f);

    pl_matrix_destroy(&a);
    pl_matrix_destroy(&b);
    pl_matrix_destroy(&c);

    /* Test: transpose 2x3 -> 3x2 */
    assert(pl_matrix_create(&a, 2, 3) == PL_OK);
    for (int i = 0; i < 6; i++) a.data[i] = (float)i;
    assert(pl_matrix_transpose(&a, &b) == PL_OK);
    assert(b.rows == 3 && b.cols == 2);
    assert(fabsf(b.data[0] - 0.0f) < 1e-5f);
    assert(fabsf(b.data[3] - 2.0f) < 1e-5f);

    pl_matrix_destroy(&a);
    pl_matrix_destroy(&b);

    /* Null pointer tests */
    assert(pl_matrix_mul(NULL, &a, &c) == PL_ERR_NULL_PTR);
    assert(pl_matrix_create(NULL, 1, 1) == PL_ERR_INVALID_PARAM);
    assert(pl_matrix_create(&a, 0, 1) == PL_ERR_INVALID_PARAM);

    printf("All matrix tests passed!\n");
    return 0;
}
