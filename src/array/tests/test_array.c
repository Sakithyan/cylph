/* Capturing array_print's output needs the file-descriptor duplication
 * functions. On POSIX they live in <unistd.h> and require _POSIX_C_SOURCE
 * under -std=c11; on Windows the same functions exist in <io.h> with a
 * leading underscore. */
#ifndef _WIN32
#define _POSIX_C_SOURCE 200809L
#endif

#include <stddef.h>
#include <stdio.h>

#ifdef _WIN32
#include <io.h>
#define cylph_dup    _dup
#define cylph_dup2   _dup2
#define cylph_fileno _fileno
#define cylph_close  _close
#else
#include <unistd.h>
#define cylph_dup    dup
#define cylph_dup2   dup2
#define cylph_fileno fileno
#define cylph_close  close
#endif

#include "cylph.h"
#include "unity.h"

void setUp(void) {}
void tearDown(void) {}

/* Runs array_print while redirecting standard output to a temporary file,
 * then copies what was printed into buf. Standard output is restored so
 * that Unity's own reporting keeps working afterwards. The temporary file
 * is opened in the current directory (not via tmpfile(), which some older
 * MinGW runtimes place at the drive root, where access may be denied) and
 * removed once it has been read. */
static void capture_print(const Array* a, char* buf, size_t buf_size) {
    const char* tmp_path = "test_array_print.tmp";

    fflush(stdout);
    int saved = cylph_dup(cylph_fileno(stdout));
    FILE* tmp = fopen(tmp_path, "w+b");
    TEST_ASSERT_NOT_NULL(tmp);
    cylph_dup2(cylph_fileno(tmp), cylph_fileno(stdout));

    array_print(a);
    fflush(stdout);

    cylph_dup2(saved, cylph_fileno(stdout));
    cylph_close(saved);

    rewind(tmp);
    size_t n = fread(buf, 1, buf_size - 1, tmp);
    buf[n] = '\0';
    fclose(tmp);
    remove(tmp_path);
}

static void test_create_and_free(void) {
    Array* a = array_create(5);
    TEST_ASSERT_NOT_NULL(a);
    array_free(a);
}

static void test_create_empty(void) {
    Array* a = array_create(0);
    TEST_ASSERT_NOT_NULL(a);
    array_free(a);
}

static void test_free_null_is_safe(void) { array_free(NULL); }

static void test_length(void) {
    Array* a = array_create(5);
    TEST_ASSERT_EQUAL_size_t(5, array_length(a));
    array_free(a);

    Array* empty = array_create(0);
    TEST_ASSERT_EQUAL_size_t(0, array_length(empty));
    array_free(empty);
}

static void test_new_elements_are_zero(void) {
    Array* a = array_create(3);
    double value = -1.0;
    for (size_t i = 0; i < 3; i++) {
        TEST_ASSERT_EQUAL_INT(0, array_get(a, i, &value));
        TEST_ASSERT_EQUAL_DOUBLE(0.0, value);
    }
    array_free(a);
}

static void test_set_then_get(void) {
    Array* a = array_create(3);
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
    Array* a = array_create(3);
    double value = 42.0;
    TEST_ASSERT_EQUAL_INT(-1, array_get(a, 3, &value));
    TEST_ASSERT_EQUAL_DOUBLE(42.0, value); /* out is left untouched on error */
    array_free(a);

    Array* empty = array_create(0);
    TEST_ASSERT_EQUAL_INT(-1, array_get(empty, 0, &value));
    array_free(empty);
}

static void test_set_out_of_range(void) {
    Array* a = array_create(3);
    TEST_ASSERT_EQUAL_INT(-1, array_set(a, 3, 7.0));
    TEST_ASSERT_EQUAL_size_t(3, array_length(a)); /* the array is unchanged */
    array_free(a);

    Array* empty = array_create(0);
    TEST_ASSERT_EQUAL_INT(-1, array_set(empty, 0, 7.0));
    array_free(empty);
}

static void test_sum_with_mixed_values(void) {
    Array* a = array_create(3);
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
    Array* a = array_create(0);
    TEST_ASSERT_NOT_NULL(a);

    double sum = 42.0;
    TEST_ASSERT_EQUAL_INT(0, array_sum(a, &sum));
    TEST_ASSERT_EQUAL_DOUBLE(0.0, sum);
    array_free(a);
}

static void test_mean_with_mixed_values(void) {
    Array* a = array_create(3);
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
    Array* a = array_create(0);
    TEST_ASSERT_NOT_NULL(a);

    double mean = 42.0;
    TEST_ASSERT_EQUAL_INT(-1, array_mean(a, &mean));
    TEST_ASSERT_EQUAL_DOUBLE(42.0, mean);
    array_free(a);
}

static void test_min_with_mixed_values(void) {
    Array* a = array_create(3);
    TEST_ASSERT_NOT_NULL(a);
    TEST_ASSERT_EQUAL_INT(0, array_set(a, 0, 3.0));
    TEST_ASSERT_EQUAL_INT(0, array_set(a, 1, -1.5));
    TEST_ASSERT_EQUAL_INT(0, array_set(a, 2, 2.0));

    double min = 0.0;
    TEST_ASSERT_EQUAL_INT(0, array_min(a, &min));
    TEST_ASSERT_EQUAL_DOUBLE(-1.5, min);
    array_free(a);
}

static void test_min_with_one_element(void) {
    Array* a = array_create(1);
    TEST_ASSERT_NOT_NULL(a);
    TEST_ASSERT_EQUAL_INT(0, array_set(a, 0, 7.0));

    double min = 0.0;
    TEST_ASSERT_EQUAL_INT(0, array_min(a, &min));
    TEST_ASSERT_EQUAL_DOUBLE(7.0, min);
    array_free(a);
}

static void test_min_of_empty_array_leaves_output_unchanged(void) {
    Array* a = array_create(0);
    TEST_ASSERT_NOT_NULL(a);

    double min = 42.0;
    TEST_ASSERT_EQUAL_INT(-1, array_min(a, &min));
    TEST_ASSERT_EQUAL_DOUBLE(42.0, min);
    array_free(a);
}

static void test_max_with_mixed_values(void) {
    Array* a = array_create(3);
    TEST_ASSERT_NOT_NULL(a);
    TEST_ASSERT_EQUAL_INT(0, array_set(a, 0, 3.0));
    TEST_ASSERT_EQUAL_INT(0, array_set(a, 1, -1.5));
    TEST_ASSERT_EQUAL_INT(0, array_set(a, 2, 2.0));

    double max = 0.0;
    TEST_ASSERT_EQUAL_INT(0, array_max(a, &max));
    TEST_ASSERT_EQUAL_DOUBLE(3.0, max);
    array_free(a);
}

static void test_max_with_one_element(void) {
    Array* a = array_create(1);
    TEST_ASSERT_NOT_NULL(a);
    TEST_ASSERT_EQUAL_INT(0, array_set(a, 0, 7.0));

    double max = 0.0;
    TEST_ASSERT_EQUAL_INT(0, array_max(a, &max));
    TEST_ASSERT_EQUAL_DOUBLE(7.0, max);
    array_free(a);
}

static void test_max_of_empty_array_leaves_output_unchanged(void) {
    Array* a = array_create(0);
    TEST_ASSERT_NOT_NULL(a);

    double max = 42.0;
    TEST_ASSERT_EQUAL_INT(-1, array_max(a, &max));
    TEST_ASSERT_EQUAL_DOUBLE(42.0, max);
    array_free(a);
}

static void test_print_mixed_values(void) {
    Array* a = array_create(3);
    TEST_ASSERT_NOT_NULL(a);
    TEST_ASSERT_EQUAL_INT(0, array_set(a, 0, 1.0));
    TEST_ASSERT_EQUAL_INT(0, array_set(a, 1, 2.5));
    TEST_ASSERT_EQUAL_INT(0, array_set(a, 2, 3.0));

    char buf[64];
    capture_print(a, buf, sizeof(buf));
    TEST_ASSERT_EQUAL_STRING("[1, 2.5, 3]\n", buf);
    array_free(a);
}

static void test_print_one_element(void) {
    Array* a = array_create(1);
    TEST_ASSERT_NOT_NULL(a);
    TEST_ASSERT_EQUAL_INT(0, array_set(a, 0, 42.0));

    char buf[64];
    capture_print(a, buf, sizeof(buf));
    TEST_ASSERT_EQUAL_STRING("[42]\n", buf);
    array_free(a);
}

static void test_print_empty_array(void) {
    Array* a = array_create(0);
    TEST_ASSERT_NOT_NULL(a);

    char buf[64];
    capture_print(a, buf, sizeof(buf));
    TEST_ASSERT_EQUAL_STRING("[]\n", buf);
    array_free(a);
}

static void test_append_to_empty(void) {
    Array* a = array_create(0);
    TEST_ASSERT_EQUAL_INT(0, array_append(a, 3.5));
    TEST_ASSERT_EQUAL_size_t(1, array_length(a));

    double value = 0.0;
    TEST_ASSERT_EQUAL_INT(0, array_get(a, 0, &value));
    TEST_ASSERT_EQUAL_DOUBLE(3.5, value);
    array_free(a);
}

static void test_append_after_existing_elements(void) {
    Array* a = array_create(2);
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
    Array* a = array_create(0);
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
    Array* a = array_create(0);
    TEST_ASSERT_EQUAL_INT(0, array_append(a, 1.0));
    TEST_ASSERT_EQUAL_INT(0, array_set(a, 0, 9.0));

    double value = 0.0;
    TEST_ASSERT_EQUAL_INT(0, array_get(a, 0, &value));
    TEST_ASSERT_EQUAL_DOUBLE(9.0, value);
    TEST_ASSERT_EQUAL_INT(-1, array_get(a, 1, &value));
    array_free(a);
}

/* Builds an array holding the given values, in order. */
static Array* make_array(const double* values, size_t count) {
    Array* a = array_create(0);
    TEST_ASSERT_NOT_NULL(a);
    for (size_t i = 0; i < count; i++) {
        TEST_ASSERT_EQUAL_INT(0, array_append(a, values[i]));
    }
    return a;
}

/* Checks that an array holds exactly the expected values, in order. */
static void assert_contents(const Array* a, const double* expected, size_t count) {
    TEST_ASSERT_EQUAL_size_t(count, array_length(a));
    double value = 0.0;
    for (size_t i = 0; i < count; i++) {
        TEST_ASSERT_EQUAL_INT(0, array_get(a, i, &value));
        TEST_ASSERT_EQUAL_DOUBLE(expected[i], value);
    }
}

static void test_linspace_increasing(void) {
    const double expected[] = {0.0, 0.25, 0.5, 0.75, 1.0};
    Array* a = array_linspace(0.0, 1.0, 5);
    TEST_ASSERT_NOT_NULL(a);
    assert_contents(a, expected, 5);
    double last_value = 0.0;
    TEST_ASSERT_EQUAL_INT(0, array_get(a, 4, &last_value));
    TEST_ASSERT_TRUE(last_value == 1.0);
    array_free(a);
}

static void test_linspace_decreasing(void) {
    const double expected[] = {1.0, 0.75, 0.5, 0.25, 0.0};
    Array* a = array_linspace(1.0, 0.0, 5);
    TEST_ASSERT_NOT_NULL(a);
    assert_contents(a, expected, 5);
    double last_value = 1.0;
    TEST_ASSERT_EQUAL_INT(0, array_get(a, 4, &last_value));
    TEST_ASSERT_TRUE(last_value == 0.0);
    array_free(a);
}

static void test_linspace_zero_count(void) {
    Array* a = array_linspace(0.0, 1.0, 0);
    TEST_ASSERT_NOT_NULL(a);
    TEST_ASSERT_EQUAL_size_t(0, array_length(a));
    array_free(a);
}

static void test_linspace_one_count(void) {
    const double expected[] = {2.5};
    Array* a = array_linspace(2.5, 10.0, 1);
    TEST_ASSERT_NOT_NULL(a);
    assert_contents(a, expected, 1);
    array_free(a);
}

static void test_remove_first(void) {
    const double values[] = {1.0, 2.0, 3.0, 4.0};
    Array* a = make_array(values, 4);
    TEST_ASSERT_EQUAL_INT(0, array_remove(a, 0));

    const double expected[] = {2.0, 3.0, 4.0};
    assert_contents(a, expected, 3);
    array_free(a);
}

static void test_remove_middle(void) {
    const double values[] = {1.0, 2.0, 3.0, 4.0};
    Array* a = make_array(values, 4);
    TEST_ASSERT_EQUAL_INT(0, array_remove(a, 1));

    const double expected[] = {1.0, 3.0, 4.0};
    assert_contents(a, expected, 3);
    array_free(a);
}

static void test_remove_last(void) {
    const double values[] = {1.0, 2.0, 3.0, 4.0};
    Array* a = make_array(values, 4);
    TEST_ASSERT_EQUAL_INT(0, array_remove(a, 3));

    const double expected[] = {1.0, 2.0, 3.0};
    assert_contents(a, expected, 3);
    array_free(a);
}

static void test_remove_only_element(void) {
    const double values[] = {5.0};
    Array* a = make_array(values, 1);
    TEST_ASSERT_EQUAL_INT(0, array_remove(a, 0));
    TEST_ASSERT_EQUAL_size_t(0, array_length(a));
    array_free(a);
}

static void test_remove_out_of_range(void) {
    const double values[] = {1.0, 2.0, 3.0};
    Array* a = make_array(values, 3);
    TEST_ASSERT_EQUAL_INT(-1, array_remove(a, 3));
    assert_contents(a, values, 3); /* the array is unchanged */
    array_free(a);

    Array* empty = array_create(0);
    TEST_ASSERT_EQUAL_INT(-1, array_remove(empty, 0));
    TEST_ASSERT_EQUAL_size_t(0, array_length(empty));
    array_free(empty);
}

static void test_append_after_remove(void) {
    const double values[] = {1.0, 2.0, 3.0};
    Array* a = make_array(values, 3);
    TEST_ASSERT_EQUAL_INT(0, array_remove(a, 1));
    TEST_ASSERT_EQUAL_INT(0, array_append(a, 9.0));

    const double expected[] = {1.0, 3.0, 9.0};
    assert_contents(a, expected, 3);
    array_free(a);
}

static void test_concat_two_arrays(void) {
    const double first[] = {1.0, 2.0};
    const double second[] = {3.0, 4.0, 5.0};
    Array* a = make_array(first, 2);
    Array* b = make_array(second, 3);

    Array* result = array_concat(a, b);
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
    Array* a = make_array(values, 2);
    Array* empty = array_create(0);

    Array* empty_last = array_concat(a, empty);
    TEST_ASSERT_NOT_NULL(empty_last);
    assert_contents(empty_last, values, 2);

    Array* empty_first = array_concat(empty, a);
    TEST_ASSERT_NOT_NULL(empty_first);
    assert_contents(empty_first, values, 2);

    Array* both_empty = array_concat(empty, empty);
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
    Array* a = make_array(values, 2);

    Array* result = array_concat(a, a);
    TEST_ASSERT_NOT_NULL(result);
    const double expected[] = {1.0, 2.0, 1.0, 2.0};
    assert_contents(result, expected, 4);
    array_free(result);
    array_free(a);
}

static void test_concat_result_is_independent(void) {
    const double first[] = {1.0};
    const double second[] = {2.0};
    Array* a = make_array(first, 1);
    Array* b = make_array(second, 1);
    Array* result = array_concat(a, b);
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

static void test_slice_middle(void) {
    const double values[] = {10.0, 20.0, 30.0, 40.0, 50.0};
    Array* a = make_array(values, 5);

    Array* result = array_slice(a, 1, 4);
    TEST_ASSERT_NOT_NULL(result);
    const double expected[] = {20.0, 30.0, 40.0};
    assert_contents(result, expected, 3);

    array_free(result);
    array_free(a);
}

static void test_slice_whole_array(void) {
    const double values[] = {1.0, 2.0, 3.0};
    Array* a = make_array(values, 3);

    Array* result = array_slice(a, 0, 3);
    TEST_ASSERT_NOT_NULL(result);
    assert_contents(result, values, 3);

    array_free(result);
    array_free(a);
}

static void test_slice_empty(void) {
    const double values[] = {1.0, 2.0, 3.0};
    Array* a = make_array(values, 3);

    Array* result = array_slice(a, 2, 2);
    TEST_ASSERT_NOT_NULL(result);
    TEST_ASSERT_EQUAL_size_t(0, array_length(result));

    array_free(result);
    array_free(a);
}

static void test_slice_invalid_bounds(void) {
    const double values[] = {1.0, 2.0, 3.0};
    Array* a = make_array(values, 3);

    TEST_ASSERT_NULL(array_slice(a, 3, 2));
    TEST_ASSERT_NULL(array_slice(a, 2, 4));
    assert_contents(a, values, 3);

    array_free(a);
}

static void test_slice_input_unchanged_and_result_independent(void) {
    const double values[] = {10.0, 20.0, 30.0};
    Array* a = make_array(values, 3);

    Array* result = array_slice(a, 1, 3);
    TEST_ASSERT_NOT_NULL(result);
    TEST_ASSERT_EQUAL_INT(0, array_set(result, 0, 99.0));
    TEST_ASSERT_EQUAL_INT(0, array_append(result, 40.0));

    const double expected[] = {99.0, 30.0, 40.0};
    assert_contents(result, expected, 3);
    assert_contents(a, values, 3);

    array_free(result);
    array_free(a);
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_create_and_free);
    RUN_TEST(test_create_empty);
    RUN_TEST(test_linspace_increasing);
    RUN_TEST(test_linspace_decreasing);
    RUN_TEST(test_linspace_zero_count);
    RUN_TEST(test_linspace_one_count);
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
    RUN_TEST(test_min_with_mixed_values);
    RUN_TEST(test_min_with_one_element);
    RUN_TEST(test_min_of_empty_array_leaves_output_unchanged);
    RUN_TEST(test_max_with_mixed_values);
    RUN_TEST(test_max_with_one_element);
    RUN_TEST(test_max_of_empty_array_leaves_output_unchanged);
    RUN_TEST(test_print_mixed_values);
    RUN_TEST(test_print_one_element);
    RUN_TEST(test_print_empty_array);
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
    RUN_TEST(test_slice_middle);
    RUN_TEST(test_slice_whole_array);
    RUN_TEST(test_slice_empty);
    RUN_TEST(test_slice_invalid_bounds);
    RUN_TEST(test_slice_input_unchanged_and_result_independent);
    return UNITY_END();
}
