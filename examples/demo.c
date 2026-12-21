/*
 * A tour of Cylph: exam grades of three students in four subjects.
 * Each row of the matrix is a student, each column is a subject.
 */
#include <stdio.h>
#include <stdlib.h>

#include "cylph.h"

#define STUDENTS 3
#define SUBJECTS 4

/* Stops the program if a Cylph function returned NULL. */
static void require(const void* object) {
    if (object == NULL) {
        fprintf(stderr, "Cylph error: not enough memory or invalid sizes\n");
        exit(EXIT_FAILURE);
    }
}

static void print_matrix(const Matrix* m) {
    for (size_t row = 0; row < matrix_rows(m); row++) {
        for (size_t col = 0; col < matrix_cols(m); col++) {
            double value = 0.0;
            matrix_get(m, row, col, &value);
            printf("%8.2f", value);
        }
        printf("\n");
    }
}

static void demo_arrays(void) {
    printf("--- Arrays ---\n");

    /* The array grows by itself: no size to choose, no realloc. */
    Array* a = array_create(0);
    require(a);
    for (int i = 1; i <= 5; i++) {
        if (array_append(a, i) != 0) {
            require(NULL);
        }
    }
    printf("a          = ");
    array_print(a);

    Array* plus_ten = array_add_scalar(a, 10.0);
    require(plus_ten);
    printf("a + 10     = ");
    array_print(plus_ten);

    Array* product = array_multiply(a, plus_ten);
    require(product);
    printf("a * (a+10) = ");
    array_print(product);

    double mean = 0.0;
    double max = 0.0;
    array_mean(a, &mean);
    array_max(a, &max);
    printf("mean = %g, max = %g\n\n", mean, max);

    array_free(product);
    array_free(plus_ten);
    array_free(a);
}

static void demo_matrices(void) {
    const double values[STUDENTS][SUBJECTS] = {
        {12.0, 15.0, 9.0, 16.0},
        {8.0, 11.0, 14.0, 7.0},
        {17.0, 13.0, 10.0, 16.0},
    };

    printf("--- Matrices ---\n");
    Matrix* grades = matrix_create(STUDENTS, SUBJECTS);
    require(grades);
    for (size_t row = 0; row < STUDENTS; row++) {
        for (size_t col = 0; col < SUBJECTS; col++) {
            matrix_set(grades, row, col, values[row][col]);
        }
    }
    printf("grades:\n");
    print_matrix(grades);

    Array* per_student = matrix_mean_axis(grades, 1);
    require(per_student);
    printf("mean per student (axis 1): ");
    array_print(per_student);

    Array* per_subject = matrix_mean_axis(grades, 0);
    require(per_subject);
    printf("mean per subject (axis 0): ");
    array_print(per_subject);

    /* Broadcasting: the array is subtracted from every row. */
    Matrix* centered = matrix_subtract_row(grades, per_subject);
    require(centered);
    printf("difference from the subject mean:\n");
    print_matrix(centered);

    matrix_free(centered);
    array_free(per_subject);
    array_free(per_student);
    matrix_free(grades);
}

int main(void) {
    demo_arrays();
    demo_matrices();
    return EXIT_SUCCESS;
}
