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
    return UNITY_END();
}
