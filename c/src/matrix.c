#include "compute/matrix.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>

pl_error_t pl_matrix_create(pl_matrix_t *out, int rows, int cols)
{
    if (!out || rows <= 0 || cols <= 0)
        return PL_ERR_INVALID_PARAM;

    float *data = (float *)calloc((size_t)(rows * cols), sizeof(float));
    if (!data)
        return PL_ERR_MEMORY;

    out->data = data;
    out->rows = rows;
    out->cols = cols;
    return PL_OK;
}

void pl_matrix_destroy(pl_matrix_t *m)
{
    if (m && m->data) {
        free(m->data);
        m->data = NULL;
        m->rows = 0;
        m->cols = 0;
    }
}

pl_error_t pl_matrix_mul(const pl_matrix_t *a, const pl_matrix_t *b, pl_matrix_t *out)
{
    if (!a || !b || !out || !a->data || !b->data)
        return PL_ERR_NULL_PTR;
    if (a->cols != b->rows)
        return PL_ERR_SIZE_MISMATCH;

    pl_error_t err = pl_matrix_create(out, a->rows, b->cols);
    if (err != PL_OK)
        return err;

    for (int i = 0; i < a->rows; i++) {
        for (int j = 0; j < b->cols; j++) {
            float sum = 0.0f;
            for (int k = 0; k < a->cols; k++) {
                sum += a->data[i * a->cols + k] * b->data[k * b->cols + j];
            }
            out->data[i * out->cols + j] = sum;
        }
    }
    return PL_OK;
}

pl_error_t pl_matrix_add(const pl_matrix_t *a, const pl_matrix_t *b, pl_matrix_t *out)
{
    if (!a || !b || !out || !a->data || !b->data)
        return PL_ERR_NULL_PTR;
    if (a->rows != b->rows || a->cols != b->cols)
        return PL_ERR_SIZE_MISMATCH;

    pl_error_t err = pl_matrix_create(out, a->rows, a->cols);
    if (err != PL_OK)
        return err;

    int n = a->rows * a->cols;
    for (int i = 0; i < n; i++)
        out->data[i] = a->data[i] + b->data[i];

    return PL_OK;
}

pl_error_t pl_matrix_sub(const pl_matrix_t *a, const pl_matrix_t *b, pl_matrix_t *out)
{
    if (!a || !b || !out || !a->data || !b->data)
        return PL_ERR_NULL_PTR;
    if (a->rows != b->rows || a->cols != b->cols)
        return PL_ERR_SIZE_MISMATCH;

    pl_error_t err = pl_matrix_create(out, a->rows, a->cols);
    if (err != PL_OK)
        return err;

    int n = a->rows * a->cols;
    for (int i = 0; i < n; i++)
        out->data[i] = a->data[i] - b->data[i];

    return PL_OK;
}

pl_error_t pl_matrix_transpose(const pl_matrix_t *in, pl_matrix_t *out)
{
    if (!in || !out || !in->data)
        return PL_ERR_NULL_PTR;

    pl_error_t err = pl_matrix_create(out, in->cols, in->rows);
    if (err != PL_OK)
        return err;

    for (int i = 0; i < in->rows; i++)
        for (int j = 0; j < in->cols; j++)
            out->data[j * in->rows + i] = in->data[i * in->cols + j];

    return PL_OK;
}

void pl_matrix_fill(pl_matrix_t *m, float val)
{
    if (!m || !m->data)
        return;
    int n = m->rows * m->cols;
    for (int i = 0; i < n; i++)
        m->data[i] = val;
}

pl_error_t pl_matrix_trace(const pl_matrix_t *m, float *out)
{
    if (!m || !m->data || !out)
        return PL_ERR_NULL_PTR;
    if (m->rows != m->cols)
        return PL_ERR_SIZE_MISMATCH;

    float sum = 0.0f;
    for (int i = 0; i < m->rows; i++)
        sum += m->data[i * m->cols + i];
    *out = sum;
    return PL_OK;
}

/*
 * LU decomposition with partial pivoting.
 * Computes det in O(n^3). Returns 0 for singular matrices.
 */
pl_error_t pl_matrix_determinant(const pl_matrix_t *m, float *out)
{
    if (!m || !m->data || !out)
        return PL_ERR_NULL_PTR;
    if (m->rows != m->cols)
        return PL_ERR_SIZE_MISMATCH;

    int n = m->rows;
    // Copy matrix into temporary workspace
    float *lu = (float *)malloc((size_t)(n * n) * sizeof(float));
    if (!lu) return PL_ERR_MEMORY;

    for (int i = 0; i < n * n; i++)
        lu[i] = m->data[i];

    float det = 1.0f;
    int sign = 1;

    for (int k = 0; k < n - 1; k++) {
        // Partial pivoting: find max in column k
        int max_row = k;
        float max_val = fabsf(lu[k * n + k]);
        for (int i = k + 1; i < n; i++) {
            if (fabsf(lu[i * n + k]) > max_val) {
                max_val = fabsf(lu[i * n + k]);
                max_row = i;
            }
        }
        if (max_val < 1e-15f) {
            det = 0.0f;
            free(lu);
            *out = det;
            return PL_OK;
        }
        if (max_row != k) {
            // Swap rows k and max_row
            for (int j = k; j < n; j++) {
                float tmp = lu[k * n + j];
                lu[k * n + j] = lu[max_row * n + j];
                lu[max_row * n + j] = tmp;
            }
            sign = -sign;
        }

        // Eliminate below
        for (int i = k + 1; i < n; i++) {
            lu[i * n + k] /= lu[k * n + k];
            for (int j = k + 1; j < n; j++)
                lu[i * n + j] -= lu[i * n + k] * lu[k * n + j];
        }
    }

    det = (float)sign;
    for (int i = 0; i < n; i++)
        det *= lu[i * n + i];

    free(lu);
    *out = det;
    return PL_OK;
}

/*
 * Matrix inverse via Gauss-Jordan elimination on augmented matrix [A | I].
 */
pl_error_t pl_matrix_inverse(const pl_matrix_t *in, pl_matrix_t *out)
{
    if (!in || !in->data || !out)
        return PL_ERR_NULL_PTR;
    if (in->rows != in->cols)
        return PL_ERR_SIZE_MISMATCH;

    int n = in->rows;
    // Augmented matrix: left = copy of in, right = identity
    size_t size = (size_t)(n * n) * sizeof(float);
    float *left = (float *)malloc(size);
    float *right = (float *)malloc(size);
    if (!left || !right) {
        free(left); free(right);
        return PL_ERR_MEMORY;
    }

    memcpy(left, in->data, size);
    memset(right, 0, size);
    for (int i = 0; i < n; i++)
        right[i * n + i] = 1.0f;

    for (int col = 0; col < n; col++) {
        // Find pivot
        int pivot = col;
        float max_val = fabsf(left[col * n + col]);
        for (int row = col + 1; row < n; row++) {
            if (fabsf(left[row * n + col]) > max_val) {
                max_val = fabsf(left[row * n + col]);
                pivot = row;
            }
        }
        if (max_val < 1e-15f) {
            free(left); free(right);
            return PL_ERR_SIZE_MISMATCH; // singular
        }

        // Swap rows in both halves
        if (pivot != col) {
            for (int j = 0; j < n; j++) {
                float tmp = left[col * n + j];
                left[col * n + j] = left[pivot * n + j];
                left[pivot * n + j] = tmp;
                tmp = right[col * n + j];
                right[col * n + j] = right[pivot * n + j];
                right[pivot * n + j] = tmp;
            }
        }

        // Scale pivot row
        float piv_val = left[col * n + col];
        for (int j = 0; j < n; j++) {
            left[col * n + j] /= piv_val;
            right[col * n + j] /= piv_val;
        }

        // Eliminate other rows
        for (int row = 0; row < n; row++) {
            if (row == col) continue;
            float factor = left[row * n + col];
            for (int j = 0; j < n; j++) {
                left[row * n + j] -= factor * left[col * n + j];
                right[row * n + j] -= factor * right[col * n + j];
            }
        }
    }

    free(left);

    pl_error_t err = pl_matrix_create(out, n, n);
    if (err != PL_OK) {
        free(right);
        return err;
    }
    memcpy(out->data, right, size);
    free(right);
    return PL_OK;
}

pl_error_t pl_matrix_hadamard(const pl_matrix_t *a, const pl_matrix_t *b, pl_matrix_t *out)
{
    if (!a || !b || !out || !a->data || !b->data)
        return PL_ERR_NULL_PTR;
    if (a->rows != b->rows || a->cols != b->cols)
        return PL_ERR_SIZE_MISMATCH;

    pl_error_t err = pl_matrix_create(out, a->rows, a->cols);
    if (err != PL_OK)
        return err;

    int n = a->rows * a->cols;
    for (int i = 0; i < n; i++)
        out->data[i] = a->data[i] * b->data[i];

    return PL_OK;
}
