#include "cylph.h"
#include "unity.h"

void setUp(void) {}
void tearDown(void) {}

static Array* make_array(const double* values, size_t length) {
    Array* array = array_create(length);
    TEST_ASSERT_NOT_NULL(array);
    for (size_t i = 0; i < length; i++) {
        TEST_ASSERT_EQUAL_INT(0, array_set(array, i, values[i]));
    }
    return array;
}

static void assert_values(const Array* array, const double* expected, size_t length) {
    TEST_ASSERT_NOT_NULL(array);
    TEST_ASSERT_EQUAL_size_t(length, array_length(array));
    for (size_t i = 0; i < length; i++) {
        double value = 0.0;
        TEST_ASSERT_EQUAL_INT(0, array_get(array, i, &value));
        TEST_ASSERT_EQUAL_DOUBLE(expected[i], value);
    }
}

static void test_operations_return_expected_values_and_preserve_inputs(void) {
    const double left[] = {6.0, -8.0, 3.0};
    const double right[] = {2.0, 4.0, -2.0};
    Array* a = make_array(left, 3);
    Array* b = make_array(right, 3);

    const double expected_sum[] = {8.0, -4.0, 1.0};
    Array* sum = array_add(a, b);
    assert_values(sum, expected_sum, 3);

    const double expected_difference[] = {4.0, -12.0, 5.0};
    Array* difference = array_subtract(a, b);
    assert_values(difference, expected_difference, 3);

    const double expected_product[] = {12.0, -32.0, -6.0};
    Array* product = array_multiply(a, b);
    assert_values(product, expected_product, 3);

    const double expected_quotient[] = {3.0, -2.0, -1.5};
    Array* quotient = array_divide(a, b);
    assert_values(quotient, expected_quotient, 3);

    assert_values(a, left, 3);
    assert_values(b, right, 3);

    array_free(sum);
    array_free(difference);
    array_free(product);
    array_free(quotient);
    array_free(a);
    array_free(b);
}

static void test_operations_reject_different_lengths(void) {
    Array* a = array_create(1);
    Array* b = array_create(2);
    TEST_ASSERT_NOT_NULL(a);
    TEST_ASSERT_NOT_NULL(b);

    TEST_ASSERT_NULL(array_add(a, b));
    TEST_ASSERT_NULL(array_subtract(a, b));
    TEST_ASSERT_NULL(array_multiply(a, b));
    TEST_ASSERT_NULL(array_divide(a, b));

    array_free(a);
    array_free(b);
}

static void test_operations_return_empty_arrays_for_empty_inputs(void) {
    Array* a = array_create(0);
    Array* b = array_create(0);
    TEST_ASSERT_NOT_NULL(a);
    TEST_ASSERT_NOT_NULL(b);

    Array* sum = array_add(a, b);
    assert_values(sum, NULL, 0);
    Array* difference = array_subtract(a, b);
    assert_values(difference, NULL, 0);
    Array* product = array_multiply(a, b);
    assert_values(product, NULL, 0);
    Array* quotient = array_divide(a, b);
    assert_values(quotient, NULL, 0);

    array_free(sum);
    array_free(difference);
    array_free(product);
    array_free(quotient);
    array_free(a);
    array_free(b);
}

static void test_division_by_zero_returns_infinity_or_nan(void) {
    const double numerator[] = {2.0, -2.0, 0.0, 2.0};
    const double denominator[] = {0.0, 0.0, 0.0, -0.0};
    Array* a = make_array(numerator, 4);
    Array* b = make_array(denominator, 4);
    Array* quotient = array_divide(a, b);
    TEST_ASSERT_NOT_NULL(quotient);
    TEST_ASSERT_EQUAL_size_t(4, array_length(quotient));

    double value = 0.0;
    TEST_ASSERT_EQUAL_INT(0, array_get(quotient, 0, &value));
    TEST_ASSERT_DOUBLE_IS_INF(value);
    TEST_ASSERT_EQUAL_INT(0, array_get(quotient, 1, &value));
    TEST_ASSERT_DOUBLE_IS_NEG_INF(value);
    TEST_ASSERT_EQUAL_INT(0, array_get(quotient, 2, &value));
    TEST_ASSERT_DOUBLE_IS_NAN(value);
    TEST_ASSERT_EQUAL_INT(0, array_get(quotient, 3, &value));
    TEST_ASSERT_DOUBLE_IS_NEG_INF(value);

    array_free(quotient);
    array_free(a);
    array_free(b);
}

static void test_scalar_operations_return_expected_values_and_preserve_input(void) {
    const double values[] = {6.0, -8.0, 3.0};
    Array* a = make_array(values, 3);

    const double expected_sum[] = {4.0, -10.0, 1.0};
    Array* sum = array_add_scalar(a, -2.0);
    assert_values(sum, expected_sum, 3);
    TEST_ASSERT_TRUE(sum != a);

    const double expected_difference[] = {8.0, -6.0, 5.0};
    Array* difference = array_subtract_scalar(a, -2.0);
    assert_values(difference, expected_difference, 3);
    TEST_ASSERT_TRUE(difference != a);

    const double expected_product[] = {-12.0, 16.0, -6.0};
    Array* product = array_multiply_scalar(a, -2.0);
    assert_values(product, expected_product, 3);
    TEST_ASSERT_TRUE(product != a);

    const double expected_quotient[] = {-3.0, 4.0, -1.5};
    Array* quotient = array_divide_scalar(a, -2.0);
    assert_values(quotient, expected_quotient, 3);
    TEST_ASSERT_TRUE(quotient != a);

    assert_values(a, values, 3);

    array_free(sum);
    array_free(difference);
    array_free(product);
    array_free(quotient);
    array_free(a);
}

static void test_scalar_operations_return_empty_arrays_for_empty_input(void) {
    Array* a = array_create(0);
    TEST_ASSERT_NOT_NULL(a);

    Array* sum = array_add_scalar(a, 2.0);
    assert_values(sum, NULL, 0);
    TEST_ASSERT_TRUE(sum != a);
    Array* difference = array_subtract_scalar(a, 2.0);
    assert_values(difference, NULL, 0);
    TEST_ASSERT_TRUE(difference != a);
    Array* product = array_multiply_scalar(a, 2.0);
    assert_values(product, NULL, 0);
    TEST_ASSERT_TRUE(product != a);
    Array* quotient = array_divide_scalar(a, 0.0);
    assert_values(quotient, NULL, 0);
    TEST_ASSERT_TRUE(quotient != a);

    array_free(sum);
    array_free(difference);
    array_free(product);
    array_free(quotient);
    array_free(a);
}

static void test_scalar_division_by_zero_returns_infinity_or_nan(void) {
    const double values[] = {2.0, -2.0, 0.0};
    Array* a = make_array(values, 3);
    Array* quotient = array_divide_scalar(a, 0.0);
    TEST_ASSERT_NOT_NULL(quotient);
    TEST_ASSERT_EQUAL_size_t(3, array_length(quotient));

    double value = 0.0;
    TEST_ASSERT_EQUAL_INT(0, array_get(quotient, 0, &value));
    TEST_ASSERT_DOUBLE_IS_INF(value);
    TEST_ASSERT_EQUAL_INT(0, array_get(quotient, 1, &value));
    TEST_ASSERT_DOUBLE_IS_NEG_INF(value);
    TEST_ASSERT_EQUAL_INT(0, array_get(quotient, 2, &value));
    TEST_ASSERT_DOUBLE_IS_NAN(value);

    array_free(quotient);
    array_free(a);
}

static void test_scalar_division_by_negative_zero_preserves_sign(void) {
    const double values[] = {2.0, -2.0, 0.0};
    Array* a = make_array(values, 3);
    Array* quotient = array_divide_scalar(a, -0.0);
    TEST_ASSERT_NOT_NULL(quotient);
    TEST_ASSERT_EQUAL_size_t(3, array_length(quotient));

    double value = 0.0;
    TEST_ASSERT_EQUAL_INT(0, array_get(quotient, 0, &value));
    TEST_ASSERT_DOUBLE_IS_NEG_INF(value);
    TEST_ASSERT_EQUAL_INT(0, array_get(quotient, 1, &value));
    TEST_ASSERT_DOUBLE_IS_INF(value);
    TEST_ASSERT_EQUAL_INT(0, array_get(quotient, 2, &value));
    TEST_ASSERT_DOUBLE_IS_NAN(value);

    array_free(quotient);
    array_free(a);
}

static Matrix* make_matrix(const double* values, size_t rows, size_t cols) {
    Matrix* m = matrix_create(rows, cols);
    TEST_ASSERT_NOT_NULL(m);
    for (size_t i = 0; i < rows; i++) {
        for (size_t j = 0; j < cols; j++) {
            TEST_ASSERT_EQUAL_INT(0, matrix_set(m, i, j, values[i * cols + j]));
        }
    }
    return m;
}

static void assert_matrix_dimensions(const Matrix* m, size_t rows, size_t cols) {
    TEST_ASSERT_NOT_NULL(m);
    TEST_ASSERT_EQUAL_size_t(rows, matrix_rows(m));
    TEST_ASSERT_EQUAL_size_t(cols, matrix_cols(m));
}

static void assert_matrix_values(const Matrix* m, const double* expected, size_t rows,
                                 size_t cols) {
    assert_matrix_dimensions(m, rows, cols);
    for (size_t i = 0; i < rows; i++) {
        for (size_t j = 0; j < cols; j++) {
            double value = 0.0;
            TEST_ASSERT_EQUAL_INT(0, matrix_get(m, i, j, &value));
            TEST_ASSERT_EQUAL_DOUBLE(expected[i * cols + j], value);
        }
    }
}

static void test_row_operations_return_expected_values_and_preserve_inputs(void) {
    const double matrix_values[] = {6.0, -8.0, 3.0, 10.0, 12.0, -4.0};
    const double row_values[] = {2.0, 4.0, -2.0};
    Matrix* m = make_matrix(matrix_values, 2, 3);
    Array* row = make_array(row_values, 3);

    const double expected_sum[] = {8.0, -4.0, 1.0, 12.0, 16.0, -6.0};
    Matrix* sum = matrix_add_row(m, row);
    assert_matrix_values(sum, expected_sum, 2, 3);
    TEST_ASSERT_TRUE(sum != m);

    const double expected_difference[] = {4.0, -12.0, 5.0, 8.0, 8.0, -2.0};
    Matrix* difference = matrix_subtract_row(m, row);
    assert_matrix_values(difference, expected_difference, 2, 3);
    TEST_ASSERT_TRUE(difference != m);

    const double expected_product[] = {12.0, -32.0, -6.0, 20.0, 48.0, 8.0};
    Matrix* product = matrix_multiply_row(m, row);
    assert_matrix_values(product, expected_product, 2, 3);
    TEST_ASSERT_TRUE(product != m);

    const double expected_quotient[] = {3.0, -2.0, -1.5, 5.0, 3.0, 2.0};
    Matrix* quotient = matrix_divide_row(m, row);
    assert_matrix_values(quotient, expected_quotient, 2, 3);
    TEST_ASSERT_TRUE(quotient != m);

    assert_matrix_values(m, matrix_values, 2, 3);
    assert_values(row, row_values, 3);

    matrix_free(sum);
    matrix_free(difference);
    matrix_free(product);
    matrix_free(quotient);
    matrix_free(m);
    array_free(row);
}

static void test_row_operations_reject_wrong_lengths(void) {
    Matrix* m = matrix_create(2, 3);
    Array* shorter = array_create(2);
    Array* longer = array_create(4);
    Matrix* empty = matrix_create(0, 3);
    TEST_ASSERT_NOT_NULL(m);
    TEST_ASSERT_NOT_NULL(shorter);
    TEST_ASSERT_NOT_NULL(longer);
    TEST_ASSERT_NOT_NULL(empty);

    TEST_ASSERT_NULL(matrix_add_row(m, shorter));
    TEST_ASSERT_NULL(matrix_subtract_row(m, shorter));
    TEST_ASSERT_NULL(matrix_multiply_row(m, shorter));
    TEST_ASSERT_NULL(matrix_divide_row(m, shorter));
    TEST_ASSERT_NULL(matrix_add_row(m, longer));
    TEST_ASSERT_NULL(matrix_subtract_row(m, longer));
    TEST_ASSERT_NULL(matrix_multiply_row(m, longer));
    TEST_ASSERT_NULL(matrix_divide_row(m, longer));
    TEST_ASSERT_NULL(matrix_add_row(empty, shorter));
    TEST_ASSERT_NULL(matrix_subtract_row(empty, shorter));
    TEST_ASSERT_NULL(matrix_multiply_row(empty, shorter));
    TEST_ASSERT_NULL(matrix_divide_row(empty, shorter));

    matrix_free(m);
    matrix_free(empty);
    array_free(shorter);
    array_free(longer);
}

static void test_row_operations_preserve_empty_matrix_dimensions(void) {
    const size_t shapes[][2] = {{0, 3}, {2, 0}, {0, 0}};
    for (size_t i = 0; i < sizeof(shapes) / sizeof(shapes[0]); i++) {
        size_t rows = shapes[i][0];
        size_t cols = shapes[i][1];
        Matrix* m = matrix_create(rows, cols);
        Array* row = array_create(cols);
        TEST_ASSERT_NOT_NULL(m);
        TEST_ASSERT_NOT_NULL(row);

        Matrix* sum = matrix_add_row(m, row);
        assert_matrix_dimensions(sum, rows, cols);
        TEST_ASSERT_TRUE(sum != m);
        Matrix* difference = matrix_subtract_row(m, row);
        assert_matrix_dimensions(difference, rows, cols);
        TEST_ASSERT_TRUE(difference != m);
        Matrix* product = matrix_multiply_row(m, row);
        assert_matrix_dimensions(product, rows, cols);
        TEST_ASSERT_TRUE(product != m);
        Matrix* quotient = matrix_divide_row(m, row);
        assert_matrix_dimensions(quotient, rows, cols);
        TEST_ASSERT_TRUE(quotient != m);

        matrix_free(sum);
        matrix_free(difference);
        matrix_free(product);
        matrix_free(quotient);
        matrix_free(m);
        array_free(row);
    }
}

static void test_row_division_by_zero_returns_infinity_or_nan(void) {
    const double matrix_values[] = {2.0, -2.0, 6.0, 0.0, 2.0, -3.0};
    const double row_values[] = {0.0, -0.0, 2.0};
    Matrix* m = make_matrix(matrix_values, 2, 3);
    Array* row = make_array(row_values, 3);
    Matrix* quotient = matrix_divide_row(m, row);
    assert_matrix_dimensions(quotient, 2, 3);

    double value = 0.0;
    TEST_ASSERT_EQUAL_INT(0, matrix_get(quotient, 0, 0, &value));
    TEST_ASSERT_DOUBLE_IS_INF(value);
    TEST_ASSERT_EQUAL_INT(0, matrix_get(quotient, 0, 1, &value));
    TEST_ASSERT_DOUBLE_IS_INF(value);
    TEST_ASSERT_EQUAL_INT(0, matrix_get(quotient, 0, 2, &value));
    TEST_ASSERT_EQUAL_DOUBLE(3.0, value);
    TEST_ASSERT_EQUAL_INT(0, matrix_get(quotient, 1, 0, &value));
    TEST_ASSERT_DOUBLE_IS_NAN(value);
    TEST_ASSERT_EQUAL_INT(0, matrix_get(quotient, 1, 1, &value));
    TEST_ASSERT_DOUBLE_IS_NEG_INF(value);
    TEST_ASSERT_EQUAL_INT(0, matrix_get(quotient, 1, 2, &value));
    TEST_ASSERT_EQUAL_DOUBLE(-1.5, value);

    matrix_free(quotient);
    matrix_free(m);
    array_free(row);
}

static void test_matrix_operations_return_expected_values_and_preserve_inputs(void) {
    const double left[] = {6.0, -8.0, 3.0, 10.0, 12.0, -4.0};
    const double right[] = {2.0, 4.0, -2.0, -5.0, 3.0, 8.0};
    Matrix* a = make_matrix(left, 2, 3);
    Matrix* b = make_matrix(right, 2, 3);

    const double expected_sum[] = {8.0, -4.0, 1.0, 5.0, 15.0, 4.0};
    Matrix* sum = matrix_add(a, b);
    assert_matrix_values(sum, expected_sum, 2, 3);
    TEST_ASSERT_TRUE(sum != a && sum != b);

    const double expected_difference[] = {4.0, -12.0, 5.0, 15.0, 9.0, -12.0};
    Matrix* difference = matrix_subtract(a, b);
    assert_matrix_values(difference, expected_difference, 2, 3);
    TEST_ASSERT_TRUE(difference != a && difference != b);

    const double expected_product[] = {12.0, -32.0, -6.0, -50.0, 36.0, -32.0};
    Matrix* product = matrix_multiply(a, b);
    assert_matrix_values(product, expected_product, 2, 3);
    TEST_ASSERT_TRUE(product != a && product != b);

    const double expected_quotient[] = {3.0, -2.0, -1.5, -2.0, 4.0, -0.5};
    Matrix* quotient = matrix_divide(a, b);
    assert_matrix_values(quotient, expected_quotient, 2, 3);
    TEST_ASSERT_TRUE(quotient != a && quotient != b);

    assert_matrix_values(a, left, 2, 3);
    assert_matrix_values(b, right, 2, 3);

    matrix_free(sum);
    matrix_free(difference);
    matrix_free(product);
    matrix_free(quotient);
    matrix_free(a);
    matrix_free(b);
}

static void assert_matrix_operations_reject_pair(const Matrix* a, const Matrix* b) {
    TEST_ASSERT_NOT_NULL(a);
    TEST_ASSERT_NOT_NULL(b);
    TEST_ASSERT_NULL(matrix_add(a, b));
    TEST_ASSERT_NULL(matrix_subtract(a, b));
    TEST_ASSERT_NULL(matrix_multiply(a, b));
    TEST_ASSERT_NULL(matrix_divide(a, b));
}

static void test_matrix_operations_reject_different_dimensions(void) {
    Matrix* a = matrix_create(2, 3);
    Matrix* fewer_rows = matrix_create(1, 3);
    Matrix* fewer_cols = matrix_create(2, 2);
    Matrix* swapped = matrix_create(3, 2);
    Matrix* empty = matrix_create(0, 3);
    Matrix* empty_other = matrix_create(0, 2);

    assert_matrix_operations_reject_pair(a, fewer_rows);
    assert_matrix_operations_reject_pair(a, fewer_cols);
    /* Both matrices have six elements, but their shapes differ. */
    assert_matrix_operations_reject_pair(a, swapped);
    assert_matrix_operations_reject_pair(empty, empty_other);

    matrix_free(a);
    matrix_free(fewer_rows);
    matrix_free(fewer_cols);
    matrix_free(swapped);
    matrix_free(empty);
    matrix_free(empty_other);
}

static void test_matrix_operations_preserve_empty_matrix_dimensions(void) {
    const size_t shapes[][2] = {{0, 3}, {2, 0}, {0, 0}};
    for (size_t i = 0; i < sizeof(shapes) / sizeof(shapes[0]); i++) {
        size_t rows = shapes[i][0];
        size_t cols = shapes[i][1];
        Matrix* a = matrix_create(rows, cols);
        Matrix* b = matrix_create(rows, cols);
        TEST_ASSERT_NOT_NULL(a);
        TEST_ASSERT_NOT_NULL(b);

        Matrix* sum = matrix_add(a, b);
        assert_matrix_dimensions(sum, rows, cols);
        TEST_ASSERT_TRUE(sum != a && sum != b);
        Matrix* difference = matrix_subtract(a, b);
        assert_matrix_dimensions(difference, rows, cols);
        TEST_ASSERT_TRUE(difference != a && difference != b);
        Matrix* product = matrix_multiply(a, b);
        assert_matrix_dimensions(product, rows, cols);
        TEST_ASSERT_TRUE(product != a && product != b);
        Matrix* quotient = matrix_divide(a, b);
        assert_matrix_dimensions(quotient, rows, cols);
        TEST_ASSERT_TRUE(quotient != a && quotient != b);

        matrix_free(sum);
        matrix_free(difference);
        matrix_free(product);
        matrix_free(quotient);
        matrix_free(a);
        matrix_free(b);
    }
}

static void test_matrix_division_by_zero_returns_infinity_or_nan(void) {
    const double numerator[] = {2.0, -2.0, 0.0, 3.0};
    const double denominator[] = {0.0, 0.0, 0.0, -0.0};
    Matrix* a = make_matrix(numerator, 2, 2);
    Matrix* b = make_matrix(denominator, 2, 2);
    Matrix* quotient = matrix_divide(a, b);
    assert_matrix_dimensions(quotient, 2, 2);

    double value = 0.0;
    TEST_ASSERT_EQUAL_INT(0, matrix_get(quotient, 0, 0, &value));
    TEST_ASSERT_DOUBLE_IS_INF(value);
    TEST_ASSERT_EQUAL_INT(0, matrix_get(quotient, 0, 1, &value));
    TEST_ASSERT_DOUBLE_IS_NEG_INF(value);
    TEST_ASSERT_EQUAL_INT(0, matrix_get(quotient, 1, 0, &value));
    TEST_ASSERT_DOUBLE_IS_NAN(value);
    TEST_ASSERT_EQUAL_INT(0, matrix_get(quotient, 1, 1, &value));
    TEST_ASSERT_DOUBLE_IS_NEG_INF(value);

    matrix_free(quotient);
    matrix_free(a);
    matrix_free(b);
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_operations_return_expected_values_and_preserve_inputs);
    RUN_TEST(test_operations_reject_different_lengths);
    RUN_TEST(test_operations_return_empty_arrays_for_empty_inputs);
    RUN_TEST(test_division_by_zero_returns_infinity_or_nan);
    RUN_TEST(test_scalar_operations_return_expected_values_and_preserve_input);
    RUN_TEST(test_scalar_operations_return_empty_arrays_for_empty_input);
    RUN_TEST(test_scalar_division_by_zero_returns_infinity_or_nan);
    RUN_TEST(test_scalar_division_by_negative_zero_preserves_sign);
    RUN_TEST(test_row_operations_return_expected_values_and_preserve_inputs);
    RUN_TEST(test_row_operations_reject_wrong_lengths);
    RUN_TEST(test_row_operations_preserve_empty_matrix_dimensions);
    RUN_TEST(test_row_division_by_zero_returns_infinity_or_nan);
    RUN_TEST(test_matrix_operations_return_expected_values_and_preserve_inputs);
    RUN_TEST(test_matrix_operations_reject_different_dimensions);
    RUN_TEST(test_matrix_operations_preserve_empty_matrix_dimensions);
    RUN_TEST(test_matrix_division_by_zero_returns_infinity_or_nan);
    return UNITY_END();
}
