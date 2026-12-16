#include <stddef.h>

#include "unity.h"
#include "cylph.h"

void setUp(void) {}
void tearDown(void) {}

static void test_create_and_free(void) {
    Array *a = array_create(5);
    TEST_ASSERT_NOT_NULL(a);
    array_free(a);
}

static void test_create_empty(void) {
    Array *a = array_create(0);
    TEST_ASSERT_NOT_NULL(a);
    array_free(a);
}

static void test_free_null_is_safe(void) {
    array_free(NULL);
}

static void test_length(void) {
    Array *a = array_create(5);
    TEST_ASSERT_EQUAL_size_t(5, array_length(a));
    array_free(a);

    Array *empty = array_create(0);
    TEST_ASSERT_EQUAL_size_t(0, array_length(empty));
    array_free(empty);
}

static void test_new_elements_are_zero(void) {
    Array *a = array_create(3);
    double value = -1.0;
    for (size_t i = 0; i < 3; i++) {
        TEST_ASSERT_EQUAL_INT(0, array_get(a, i, &value));
        TEST_ASSERT_EQUAL_DOUBLE(0.0, value);
    }
    array_free(a);
}

static void test_set_then_get(void) {
    Array *a = array_create(3);
    TEST_ASSERT_EQUAL_INT(0, array_set(a, 0, 1.5));
    TEST_ASSERT_EQUAL_INT(0, array_set(a, 2, -4.0));

    double value = 0.0;
    TEST_ASSERT_EQUAL_INT(0, array_get(a, 0, &value));
    TEST_ASSERT_EQUAL_DOUBLE(1.5, value);
    TEST_ASSERT_EQUAL_INT(0, array_get(a, 1, &value));
    TEST_ASSERT_EQUAL_DOUBLE(0.0, value);
    TEST_ASSERT_EQUAL_INT(0, array_get(a, 2, &value));
    TEST_ASSERT_EQUAL_DOUBLE(-4.0, value);
    array_free(a);
}

static void test_get_out_of_range(void) {
    Array *a = array_create(3);
    double value = 42.0;
    TEST_ASSERT_EQUAL_INT(-1, array_get(a, 3, &value));
    TEST_ASSERT_EQUAL_DOUBLE(42.0, value); /* out is left untouched on error */
    array_free(a);

    Array *empty = array_create(0);
    TEST_ASSERT_EQUAL_INT(-1, array_get(empty, 0, &value));
    array_free(empty);
}

static void test_set_out_of_range(void) {
    Array *a = array_create(3);
    TEST_ASSERT_EQUAL_INT(-1, array_set(a, 3, 7.0));
    TEST_ASSERT_EQUAL_size_t(3, array_length(a)); /* the array is unchanged */
    array_free(a);

    Array *empty = array_create(0);
    TEST_ASSERT_EQUAL_INT(-1, array_set(empty, 0, 7.0));
    array_free(empty);
}

static void test_sum_with_mixed_values(void) {
    Array *a = array_create(3);
    TEST_ASSERT_NOT_NULL(a);
    TEST_ASSERT_EQUAL_INT(0, array_set(a, 0, 1.5));
    TEST_ASSERT_EQUAL_INT(0, array_set(a, 1, -2.0));
    TEST_ASSERT_EQUAL_INT(0, array_set(a, 2, 5.0));

    double sum = 0.0;
    TEST_ASSERT_EQUAL_INT(0, array_sum(a, &sum));
    TEST_ASSERT_EQUAL_DOUBLE(4.5, sum);
    array_free(a);
}

static void test_sum_of_empty_array_is_zero(void) {
    Array *a = array_create(0);
    TEST_ASSERT_NOT_NULL(a);

    double sum = 42.0;
    TEST_ASSERT_EQUAL_INT(0, array_sum(a, &sum));
    TEST_ASSERT_EQUAL_DOUBLE(0.0, sum);
    array_free(a);
}

static void test_mean_with_mixed_values(void) {
    Array *a = array_create(3);
    TEST_ASSERT_NOT_NULL(a);
    TEST_ASSERT_EQUAL_INT(0, array_set(a, 0, 2.0));
    TEST_ASSERT_EQUAL_INT(0, array_set(a, 1, -1.5));
    TEST_ASSERT_EQUAL_INT(0, array_set(a, 2, 4.0));

    double mean = 0.0;
    TEST_ASSERT_EQUAL_INT(0, array_mean(a, &mean));
    TEST_ASSERT_EQUAL_DOUBLE(1.5, mean);
    array_free(a);
}

static void test_mean_of_empty_array_leaves_output_unchanged(void) {
    Array *a = array_create(0);
    TEST_ASSERT_NOT_NULL(a);

    double mean = 42.0;
    TEST_ASSERT_EQUAL_INT(-1, array_mean(a, &mean));
    TEST_ASSERT_EQUAL_DOUBLE(42.0, mean);
    array_free(a);
}

static void test_append_to_empty(void) {
    Array *a = array_create(0);
    TEST_ASSERT_EQUAL_INT(0, array_append(a, 3.5));
    TEST_ASSERT_EQUAL_size_t(1, array_length(a));

    double value = 0.0;
    TEST_ASSERT_EQUAL_INT(0, array_get(a, 0, &value));
    TEST_ASSERT_EQUAL_DOUBLE(3.5, value);
    array_free(a);
}

static void test_append_after_existing_elements(void) {
    Array *a = array_create(2);
    TEST_ASSERT_EQUAL_INT(0, array_set(a, 0, 1.0));
    TEST_ASSERT_EQUAL_INT(0, array_set(a, 1, 2.0));
    TEST_ASSERT_EQUAL_INT(0, array_append(a, 3.0));
    TEST_ASSERT_EQUAL_size_t(3, array_length(a));

    double value = 0.0;
    TEST_ASSERT_EQUAL_INT(0, array_get(a, 0, &value));
    TEST_ASSERT_EQUAL_DOUBLE(1.0, value);
    TEST_ASSERT_EQUAL_INT(0, array_get(a, 1, &value));
    TEST_ASSERT_EQUAL_DOUBLE(2.0, value);
    TEST_ASSERT_EQUAL_INT(0, array_get(a, 2, &value));
    TEST_ASSERT_EQUAL_DOUBLE(3.0, value);
    array_free(a);
}

static void test_append_many_keeps_values(void) {
    /* Many appends force several resizes: values must survive each one. */
    Array *a = array_create(0);
    for (size_t i = 0; i < 100; i++) {
        TEST_ASSERT_EQUAL_INT(0, array_append(a, (double)i));
    }
    TEST_ASSERT_EQUAL_size_t(100, array_length(a));

    double value = -1.0;
    for (size_t i = 0; i < 100; i++) {
        TEST_ASSERT_EQUAL_INT(0, array_get(a, i, &value));
        TEST_ASSERT_EQUAL_DOUBLE((double)i, value);
    }
    array_free(a);
}

static void test_appended_element_can_be_set(void) {
    Array *a = array_create(0);
    TEST_ASSERT_EQUAL_INT(0, array_append(a, 1.0));
    TEST_ASSERT_EQUAL_INT(0, array_set(a, 0, 9.0));

    double value = 0.0;
    TEST_ASSERT_EQUAL_INT(0, array_get(a, 0, &value));
    TEST_ASSERT_EQUAL_DOUBLE(9.0, value);
    TEST_ASSERT_EQUAL_INT(-1, array_get(a, 1, &value));
    array_free(a);
}

/* Builds an array holding the given values, in order. */
static Array *make_array(const double *values, size_t count) {
    Array *a = array_create(0);
    TEST_ASSERT_NOT_NULL(a);
    for (size_t i = 0; i < count; i++) {
        TEST_ASSERT_EQUAL_INT(0, array_append(a, values[i]));
    }
    return a;
}

/* Checks that an array holds exactly the expected values, in order. */
static void assert_contents(const Array *a, const double *expected, size_t count) {
    TEST_ASSERT_EQUAL_size_t(count, array_length(a));
    double value = 0.0;
    for (size_t i = 0; i < count; i++) {
        TEST_ASSERT_EQUAL_INT(0, array_get(a, i, &value));
        TEST_ASSERT_EQUAL_DOUBLE(expected[i], value);
    }
}

static void test_remove_first(void) {
    const double values[] = {1.0, 2.0, 3.0, 4.0};
    Array *a = make_array(values, 4);
    TEST_ASSERT_EQUAL_INT(0, array_remove(a, 0));

    const double expected[] = {2.0, 3.0, 4.0};
    assert_contents(a, expected, 3);
    array_free(a);
}

static void test_remove_middle(void) {
    const double values[] = {1.0, 2.0, 3.0, 4.0};
    Array *a = make_array(values, 4);
    TEST_ASSERT_EQUAL_INT(0, array_remove(a, 1));

    const double expected[] = {1.0, 3.0, 4.0};
    assert_contents(a, expected, 3);
    array_free(a);
}

static void test_remove_last(void) {
    const double values[] = {1.0, 2.0, 3.0, 4.0};
    Array *a = make_array(values, 4);
    TEST_ASSERT_EQUAL_INT(0, array_remove(a, 3));

    const double expected[] = {1.0, 2.0, 3.0};
    assert_contents(a, expected, 3);
    array_free(a);
}

static void test_remove_only_element(void) {
    const double values[] = {5.0};
    Array *a = make_array(values, 1);
    TEST_ASSERT_EQUAL_INT(0, array_remove(a, 0));
    TEST_ASSERT_EQUAL_size_t(0, array_length(a));
    array_free(a);
}

static void test_remove_out_of_range(void) {
    const double values[] = {1.0, 2.0, 3.0};
    Array *a = make_array(values, 3);
    TEST_ASSERT_EQUAL_INT(-1, array_remove(a, 3));
    assert_contents(a, values, 3); /* the array is unchanged */
    array_free(a);

    Array *empty = array_create(0);
    TEST_ASSERT_EQUAL_INT(-1, array_remove(empty, 0));
    TEST_ASSERT_EQUAL_size_t(0, array_length(empty));
    array_free(empty);
}

static void test_append_after_remove(void) {
    const double values[] = {1.0, 2.0, 3.0};
    Array *a = make_array(values, 3);
    TEST_ASSERT_EQUAL_INT(0, array_remove(a, 1));
    TEST_ASSERT_EQUAL_INT(0, array_append(a, 9.0));

    const double expected[] = {1.0, 3.0, 9.0};
    assert_contents(a, expected, 3);
    array_free(a);
}

static void test_concat_two_arrays(void) {
    const double first[] = {1.0, 2.0};
    const double second[] = {3.0, 4.0, 5.0};
    Array *a = make_array(first, 2);
    Array *b = make_array(second, 3);

    Array *result = array_concat(a, b);
    TEST_ASSERT_NOT_NULL(result);
    const double expected[] = {1.0, 2.0, 3.0, 4.0, 5.0};
    assert_contents(result, expected, 5);

    /* the inputs are unchanged */
    assert_contents(a, first, 2);
    assert_contents(b, second, 3);
    array_free(result);
    array_free(b);
    array_free(a);
}

static void test_concat_with_empty_array(void) {
    const double values[] = {1.0, 2.0};
    Array *a = make_array(values, 2);
    Array *empty = array_create(0);

    Array *empty_last = array_concat(a, empty);
    TEST_ASSERT_NOT_NULL(empty_last);
    assert_contents(empty_last, values, 2);

    Array *empty_first = array_concat(empty, a);
    TEST_ASSERT_NOT_NULL(empty_first);
    assert_contents(empty_first, values, 2);

    Array *both_empty = array_concat(empty, empty);
    TEST_ASSERT_NOT_NULL(both_empty);
    TEST_ASSERT_EQUAL_size_t(0, array_length(both_empty));

    array_free(both_empty);
    array_free(empty_first);
    array_free(empty_last);
    array_free(empty);
    array_free(a);
}

static void test_concat_array_with_itself(void) {
    const double values[] = {1.0, 2.0};
    Array *a = make_array(values, 2);

    Array *result = array_concat(a, a);
    TEST_ASSERT_NOT_NULL(result);
    const double expected[] = {1.0, 2.0, 1.0, 2.0};
    assert_contents(result, expected, 4);
    array_free(result);
    array_free(a);
}

static void test_concat_result_is_independent(void) {
    const double first[] = {1.0};
    const double second[] = {2.0};
    Array *a = make_array(first, 1);
    Array *b = make_array(second, 1);
    Array *result = array_concat(a, b);
    TEST_ASSERT_NOT_NULL(result);

    /* changing the result must not change the inputs */
    TEST_ASSERT_EQUAL_INT(0, array_set(result, 0, 9.0));
    TEST_ASSERT_EQUAL_INT(0, array_append(result, 3.0));
    const double expected[] = {9.0, 2.0, 3.0};
    assert_contents(result, expected, 3);
    assert_contents(a, first, 1);
    assert_contents(b, second, 1);

    array_free(result);
    array_free(b);
    array_free(a);
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_create_and_free);
    RUN_TEST(test_create_empty);
    RUN_TEST(test_free_null_is_safe);
    RUN_TEST(test_length);
    RUN_TEST(test_new_elements_are_zero);
    RUN_TEST(test_set_then_get);
    RUN_TEST(test_get_out_of_range);
    RUN_TEST(test_set_out_of_range);
    RUN_TEST(test_sum_with_mixed_values);
    RUN_TEST(test_sum_of_empty_array_is_zero);
    RUN_TEST(test_mean_with_mixed_values);
    RUN_TEST(test_mean_of_empty_array_leaves_output_unchanged);
    RUN_TEST(test_append_to_empty);
    RUN_TEST(test_append_after_existing_elements);
    RUN_TEST(test_append_many_keeps_values);
    RUN_TEST(test_appended_element_can_be_set);
    RUN_TEST(test_remove_first);
    RUN_TEST(test_remove_middle);
    RUN_TEST(test_remove_last);
    RUN_TEST(test_remove_only_element);
    RUN_TEST(test_remove_out_of_range);
    RUN_TEST(test_append_after_remove);
    RUN_TEST(test_concat_two_arrays);
    RUN_TEST(test_concat_with_empty_array);
    RUN_TEST(test_concat_array_with_itself);
    RUN_TEST(test_concat_result_is_independent);
    return UNITY_END();
}
