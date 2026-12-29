#include "cylph.h"

static Array* apply_operation(const Array* a, const Array* b, double (*operation)(double, double)) {
    size_t length = array_length(a);
    if (length != array_length(b)) {
        return NULL;
    }

    Array* result = array_create(length);
    if (result == NULL) {
        return NULL;
    }

    /* All three arrays have the same length, so every index is valid. */
    for (size_t i = 0; i < length; i++) {
        double left = 0.0;
        double right = 0.0;
        array_get(a, i, &left);
        array_get(b, i, &right);
        array_set(result, i, operation(left, right));
    }
    return result;
}

static double add_values(double left, double right) { return left + right; }

static double subtract_values(double left, double right) { return left - right; }

static double multiply_values(double left, double right) { return left * right; }

static double divide_values(double left, double right) { return left / right; }

Array* array_add(const Array* a, const Array* b) { return apply_operation(a, b, add_values); }

Array* array_subtract(const Array* a, const Array* b) {
    return apply_operation(a, b, subtract_values);
}

Array* array_multiply(const Array* a, const Array* b) {
    return apply_operation(a, b, multiply_values);
}

Array* array_divide(const Array* a, const Array* b) { return apply_operation(a, b, divide_values); }

static Array* apply_scalar_operation(const Array* a, double value,
                                     double (*operation)(double, double)) {
    size_t length = array_length(a);
    Array* result = array_create(length);
    if (result == NULL) {
        return NULL;
    }

    /* The same scalar is used for every element of the input array. */
    for (size_t i = 0; i < length; i++) {
        double element = 0.0;
        array_get(a, i, &element);
        array_set(result, i, operation(element, value));
    }
    return result;
}

Array* array_add_scalar(const Array* a, double value) {
    return apply_scalar_operation(a, value, add_values);
}

Array* array_subtract_scalar(const Array* a, double value) {
    return apply_scalar_operation(a, value, subtract_values);
}

Array* array_multiply_scalar(const Array* a, double value) {
    return apply_scalar_operation(a, value, multiply_values);
}

Array* array_divide_scalar(const Array* a, double value) {
    return apply_scalar_operation(a, value, divide_values);
}

static Matrix* apply_row_operation(const Matrix* m, const Array* row,
                                   double (*operation)(double, double)) {
    size_t rows = matrix_rows(m);
    size_t cols = matrix_cols(m);
    if (array_length(row) != cols) {
        return NULL;
    }

    Matrix* result = matrix_create(rows, cols);
    if (result == NULL || rows == 0 || cols == 0) {
        return result;
    }

    /* Each column uses the same array element in every matrix row. */
    for (size_t i = 0; i < rows; i++) {
        for (size_t j = 0; j < cols; j++) {
            double element = 0.0;
            double row_value = 0.0;
            matrix_get(m, i, j, &element);
            array_get(row, j, &row_value);
            matrix_set(result, i, j, operation(element, row_value));
        }
    }
    return result;
}

Matrix* matrix_add_row(const Matrix* m, const Array* row) {
    return apply_row_operation(m, row, add_values);
}

Matrix* matrix_subtract_row(const Matrix* m, const Array* row) {
    return apply_row_operation(m, row, subtract_values);
}

Matrix* matrix_multiply_row(const Matrix* m, const Array* row) {
    return apply_row_operation(m, row, multiply_values);
}

Matrix* matrix_divide_row(const Matrix* m, const Array* row) {
    return apply_row_operation(m, row, divide_values);
}

static Matrix* apply_matrix_operation(const Matrix* a, const Matrix* b,
                                      double (*operation)(double, double)) {
    size_t rows = matrix_rows(a);
    size_t cols = matrix_cols(a);
    if (rows != matrix_rows(b) || cols != matrix_cols(b)) {
        return NULL;
    }

    Matrix* result = matrix_create(rows, cols);
    if (result == NULL || rows == 0 || cols == 0) {
        return result;
    }

    /* The same position is valid in both inputs and in the result. */
    for (size_t i = 0; i < rows; i++) {
        for (size_t j = 0; j < cols; j++) {
            double left = 0.0;
            double right = 0.0;
            matrix_get(a, i, j, &left);
            matrix_get(b, i, j, &right);
            matrix_set(result, i, j, operation(left, right));
        }
    }
    return result;
}

Matrix* matrix_add(const Matrix* a, const Matrix* b) {
    return apply_matrix_operation(a, b, add_values);
}

Matrix* matrix_subtract(const Matrix* a, const Matrix* b) {
    return apply_matrix_operation(a, b, subtract_values);
}

Matrix* matrix_multiply(const Matrix* a, const Matrix* b) {
    return apply_matrix_operation(a, b, multiply_values);
}

Matrix* matrix_divide(const Matrix* a, const Matrix* b) {
    return apply_matrix_operation(a, b, divide_values);
}
