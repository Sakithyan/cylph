#include "cylph.h"

#include <stdint.h>
#include <stdlib.h>

/* Internal layout of a Matrix. Hidden from the users of the library. */
struct Matrix {
    double* data; /* elements stored row after row in a single block */
    size_t rows;  /* number of rows */
    size_t cols;  /* number of columns */
};

Matrix* matrix_create(size_t rows, size_t cols) {
    /* rows * cols must fit in a size_t. */
    if (cols > 0 && rows > SIZE_MAX / cols) {
        return NULL;
    }

    Matrix* m = malloc(sizeof(Matrix));
    if (m == NULL) {
        return NULL;
    }

    /* Allocate at least one slot, so that data is never NULL. */
    size_t count = rows * cols;
    size_t capacity = (count > 0) ? count : 1;

    /* calloc sets every element to 0 and checks the size in bytes. */
    m->data = calloc(capacity, sizeof(double));
    if (m->data == NULL) {
        free(m);
        return NULL;
    }

    m->rows = rows;
    m->cols = cols;
    return m;
}

void matrix_free(Matrix* m) {
    if (m == NULL) {
        return;
    }
    free(m->data);
    free(m);
}

size_t matrix_rows(const Matrix* m) { return m->rows; }

size_t matrix_cols(const Matrix* m) { return m->cols; }

int matrix_get(const Matrix* m, size_t row, size_t col, double* out) {
    if (row >= m->rows || col >= m->cols) {
        return -1;
    }
    *out = m->data[row * m->cols + col];
    return 0;
}

int matrix_set(Matrix* m, size_t row, size_t col, double value) {
    if (row >= m->rows || col >= m->cols) {
        return -1;
    }
    m->data[row * m->cols + col] = value;
    return 0;
}

/*
 * Adds the elements along an axis, then divides each sum by divisor.
 * The axis must be 0 or 1.
 */
static Array* reduce_axis(const Matrix* m, int axis, double divisor) {
    size_t length = (axis == 0) ? m->cols : m->rows; /* number of results */
    size_t count = (axis == 0) ? m->rows : m->cols;  /* elements per result */

    Array* result = array_create(length);
    if (result == NULL) {
        return NULL;
    }

    for (size_t i = 0; i < length; i++) {
        double sum = 0.0;
        for (size_t j = 0; j < count; j++) {
            size_t row = (axis == 0) ? j : i;
            size_t col = (axis == 0) ? i : j;
            sum += m->data[row * m->cols + col];
        }
        /* i is always valid: result holds length elements. */
        array_set(result, i, sum / divisor);
    }
    return result;
}

Array* matrix_sum_axis(const Matrix* m, int axis) {
    if (axis != 0 && axis != 1) {
        return NULL;
    }
    return reduce_axis(m, axis, 1.0);
}

Array* matrix_mean_axis(const Matrix* m, int axis) {
    if (axis != 0 && axis != 1) {
        return NULL;
    }

    size_t count = (axis == 0) ? m->rows : m->cols;
    if (count == 0) {
        return NULL;
    }
    return reduce_axis(m, axis, (double)count);
}

Matrix* matrix_transpose(const Matrix* m) {
    Matrix* result = matrix_create(m->cols, m->rows);
    if (result == NULL) {
        return NULL;
    }

    for (size_t row = 0; row < m->rows; row++) {
        for (size_t col = 0; col < m->cols; col++) {
            result->data[col * result->cols + row] = m->data[row * m->cols + col];
        }
    }
    return result;
}

Matrix* matrix_matmul(const Matrix* a, const Matrix* b) {
    if (a->cols != b->rows) {
        return NULL;
    }

    Matrix* result = matrix_create(a->rows, b->cols);
    if (result == NULL) {
        return NULL;
    }

    /* Each result is a row of a multiplied by a column of b. */
    for (size_t row = 0; row < a->rows; row++) {
        for (size_t col = 0; col < b->cols; col++) {
            double sum = 0.0;
            for (size_t k = 0; k < a->cols; k++) {
                sum += a->data[row * a->cols + k] * b->data[k * b->cols + col];
            }
            result->data[row * result->cols + col] = sum;
        }
    }
    return result;
}
