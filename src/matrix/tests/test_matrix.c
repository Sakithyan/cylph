#include <stddef.h>
#include <stdint.h>

#include "cylph.h"
#include "unity.h"

void setUp(void) {}
void tearDown(void) {}

static void test_create_stores_dimensions(void) {
    Matrix* m = matrix_create(2, 3);
    TEST_ASSERT_NOT_NULL(m);
    TEST_ASSERT_EQUAL_size_t(2, matrix_rows(m));
    TEST_ASSERT_EQUAL_size_t(3, matrix_cols(m));
    matrix_free(m);
}

static void test_new_elements_are_zero(void) {
    Matrix* m = matrix_create(2, 3);
    TEST_ASSERT_NOT_NULL(m);
    for (size_t row = 0; row < 2; row++) {
        for (size_t col = 0; col < 3; col++) {
            double value = -1.0;
            TEST_ASSERT_EQUAL_INT(0, matrix_get(m, row, col, &value));
            TEST_ASSERT_EQUAL_DOUBLE(0.0, value);
        }
    }
    matrix_free(m);
}

/* Every cell gets a different value, so two cells sharing a slot would fail. */
static void test_set_then_get_every_cell(void) {
    Matrix* m = matrix_create(2, 3);
    TEST_ASSERT_NOT_NULL(m);
    for (size_t row = 0; row < 2; row++) {
        for (size_t col = 0; col < 3; col++) {
            TEST_ASSERT_EQUAL_INT(0, matrix_set(m, row, col, (double)(10 * row + col)));
        }
    }
    for (size_t row = 0; row < 2; row++) {
        for (size_t col = 0; col < 3; col++) {
            double value = -1.0;
            TEST_ASSERT_EQUAL_INT(0, matrix_get(m, row, col, &value));
            TEST_ASSERT_EQUAL_DOUBLE((double)(10 * row + col), value);
        }
    }
    matrix_free(m);
}

static void test_get_out_of_range(void) {
    Matrix* m = matrix_create(2, 3);
    TEST_ASSERT_NOT_NULL(m);
    double value = 7.0;
    TEST_ASSERT_EQUAL_INT(-1, matrix_get(m, 2, 0, &value));
    TEST_ASSERT_EQUAL_INT(-1, matrix_get(m, 0, 3, &value));
    TEST_ASSERT_EQUAL_DOUBLE(7.0, value);
    matrix_free(m);
}

static void test_set_out_of_range(void) {
    Matrix* m = matrix_create(2, 3);
    TEST_ASSERT_NOT_NULL(m);
    TEST_ASSERT_EQUAL_INT(-1, matrix_set(m, 2, 0, 1.0));
    TEST_ASSERT_EQUAL_INT(-1, matrix_set(m, 0, 3, 1.0));

    /* (0, 3) must not be written to (1, 0), the next slot in memory */
    double value = -1.0;
    TEST_ASSERT_EQUAL_INT(0, matrix_get(m, 1, 0, &value));
    TEST_ASSERT_EQUAL_DOUBLE(0.0, value);
    matrix_free(m);
}

static void test_empty_matrix(void) {
    Matrix* m = matrix_create(0, 3);
    TEST_ASSERT_NOT_NULL(m);
    TEST_ASSERT_EQUAL_size_t(0, matrix_rows(m));
    TEST_ASSERT_EQUAL_size_t(3, matrix_cols(m));
    double value = 0.0;
    TEST_ASSERT_EQUAL_INT(-1, matrix_get(m, 0, 0, &value));
    matrix_free(m);

    Matrix* no_cols = matrix_create(2, 0);
    TEST_ASSERT_NOT_NULL(no_cols);
    TEST_ASSERT_EQUAL_INT(-1, matrix_set(no_cols, 0, 0, 1.0));
    matrix_free(no_cols);
}

static void test_create_rejects_size_overflow(void) {
    /* rows * cols would wrap around to 0 */
    TEST_ASSERT_NULL(matrix_create(SIZE_MAX / 2 + 1, 2));
}

static void test_free_null_is_safe(void) { matrix_free(NULL); }

/* Builds the 2x3 matrix {{1, 2, 3}, {4, 5, 9}}. */
static Matrix* make_matrix(void) {
    const double values[2][3] = {{1.0, 2.0, 3.0}, {4.0, 5.0, 9.0}};
    Matrix* m = matrix_create(2, 3);
    TEST_ASSERT_NOT_NULL(m);
    for (size_t row = 0; row < 2; row++) {
        for (size_t col = 0; col < 3; col++) {
            TEST_ASSERT_EQUAL_INT(0, matrix_set(m, row, col, values[row][col]));
        }
    }
    return m;
}

/* Checks the contents of a result, then releases it. */
static void check_and_free(Array* result, const double* expected, size_t length) {
    TEST_ASSERT_NOT_NULL(result);
    TEST_ASSERT_EQUAL_size_t(length, array_length(result));
    for (size_t i = 0; i < length; i++) {
        double value = -1.0;
        TEST_ASSERT_EQUAL_INT(0, array_get(result, i, &value));
        TEST_ASSERT_EQUAL_DOUBLE(expected[i], value);
    }
    array_free(result);
}

static void test_sum_axis(void) {
    Matrix* m = make_matrix();
    const double per_column[] = {5.0, 7.0, 12.0};
    const double per_row[] = {6.0, 18.0};
    check_and_free(matrix_sum_axis(m, 0), per_column, 3);
    check_and_free(matrix_sum_axis(m, 1), per_row, 2);
    matrix_free(m);
}

static void test_mean_axis(void) {
    Matrix* m = make_matrix();
    const double per_column[] = {2.5, 3.5, 6.0};
    const double per_row[] = {2.0, 6.0};
    check_and_free(matrix_mean_axis(m, 0), per_column, 3);
    check_and_free(matrix_mean_axis(m, 1), per_row, 2);
    matrix_free(m);
}

static void test_axis_reductions_leave_input_unchanged(void) {
    Matrix* m = make_matrix();
    array_free(matrix_sum_axis(m, 0));
    array_free(matrix_mean_axis(m, 1));

    double value = 0.0;
    TEST_ASSERT_EQUAL_INT(0, matrix_get(m, 0, 0, &value));
    TEST_ASSERT_EQUAL_DOUBLE(1.0, value);
    TEST_ASSERT_EQUAL_INT(0, matrix_get(m, 1, 2, &value));
    TEST_ASSERT_EQUAL_DOUBLE(9.0, value);
    matrix_free(m);
}

static void test_axis_reductions_reject_invalid_axis(void) {
    Matrix* m = make_matrix();
    TEST_ASSERT_NULL(matrix_sum_axis(m, 2));
    TEST_ASSERT_NULL(matrix_sum_axis(m, -1));
    TEST_ASSERT_NULL(matrix_mean_axis(m, 2));
    TEST_ASSERT_NULL(matrix_mean_axis(m, -1));
    matrix_free(m);
}

static void test_axis_reductions_of_empty_matrix(void) {
    Matrix* m = matrix_create(0, 3);
    TEST_ASSERT_NOT_NULL(m);

    /* axis 0: three columns without any element */
    const double zeros[] = {0.0, 0.0, 0.0};
    check_and_free(matrix_sum_axis(m, 0), zeros, 3);
    TEST_ASSERT_NULL(matrix_mean_axis(m, 0));

    /* axis 1: no row, so the results are empty */
    check_and_free(matrix_sum_axis(m, 1), NULL, 0);
    check_and_free(matrix_mean_axis(m, 1), NULL, 0);
    matrix_free(m);
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_create_stores_dimensions);
    RUN_TEST(test_new_elements_are_zero);
    RUN_TEST(test_set_then_get_every_cell);
    RUN_TEST(test_get_out_of_range);
    RUN_TEST(test_set_out_of_range);
    RUN_TEST(test_empty_matrix);
    RUN_TEST(test_create_rejects_size_overflow);
    RUN_TEST(test_free_null_is_safe);
    RUN_TEST(test_sum_axis);
    RUN_TEST(test_mean_axis);
    RUN_TEST(test_axis_reductions_leave_input_unchanged);
    RUN_TEST(test_axis_reductions_reject_invalid_axis);
    RUN_TEST(test_axis_reductions_of_empty_matrix);
    return UNITY_END();
}
