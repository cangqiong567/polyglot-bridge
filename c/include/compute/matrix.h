#ifndef POLYLINK_MATRIX_H
#define POLYLINK_MATRIX_H

#include "compute.h"

#ifdef __cplusplus
extern "C" {
#endif

PL_EXPORT pl_error_t pl_matrix_create(pl_matrix_t *out, int rows, int cols);
PL_EXPORT void      pl_matrix_destroy(pl_matrix_t *m);
PL_EXPORT pl_error_t pl_matrix_mul(const pl_matrix_t *a, const pl_matrix_t *b, pl_matrix_t *out);
PL_EXPORT pl_error_t pl_matrix_add(const pl_matrix_t *a, const pl_matrix_t *b, pl_matrix_t *out);
PL_EXPORT pl_error_t pl_matrix_sub(const pl_matrix_t *a, const pl_matrix_t *b, pl_matrix_t *out);
PL_EXPORT pl_error_t pl_matrix_transpose(const pl_matrix_t *in, pl_matrix_t *out);
PL_EXPORT void      pl_matrix_fill(pl_matrix_t *m, float val);
PL_EXPORT pl_error_t pl_matrix_trace(const pl_matrix_t *m, float *out);
PL_EXPORT pl_error_t pl_matrix_determinant(const pl_matrix_t *m, float *out);
PL_EXPORT pl_error_t pl_matrix_inverse(const pl_matrix_t *in, pl_matrix_t *out);
PL_EXPORT pl_error_t pl_matrix_hadamard(const pl_matrix_t *a, const pl_matrix_t *b, pl_matrix_t *out);

#ifdef __cplusplus
}
#endif

#endif /* POLYLINK_MATRIX_H */
