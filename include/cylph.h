#ifndef CYLPH_H
#define CYLPH_H

#include <stddef.h>

/*
 * Cylph: a NumPy-like library for C.
 * Public API will grow as features land (see issues #9 and beyond).
 */

/* Returns the library version as integers (major, minor, patch). */
int cylph_version_major(void);
int cylph_version_minor(void);
int cylph_version_patch(void);

/**
 * A dynamic one-dimensional array of doubles.
 *
 * The structure is opaque: its fields are hidden from the user, who only
 * manipulates it through the functions below.
 */
typedef struct Array Array;

/**
 * Creates a new array of the given length, with all elements set to 0.
 *
 * @param length Number of elements.
 * @return A new array, or NULL if the memory allocation fails.
 *         The array must be released with array_free().
 */
Array* array_create(size_t length);

/**
 * Creates an array of evenly spaced values from start to stop, inclusive.
 *
 * If count is 0, the returned array is empty. If count is 1, it contains
 * start. For count >= 2, the first and last values are start and stop.
 *
 * @param start First value in the array.
 * @param stop Last value in the array.
 * @param count Number of values to generate.
 * @return A new array, or NULL if the memory allocation fails. The array
 *         must be released with array_free().
 */
Array* array_linspace(double start, double stop, size_t count);

/**
 * Releases all the memory used by an array.
 *
 * @param a The array to release.
 */
void array_free(Array* a);

/**
 * Returns the number of elements in an array.
 *
 * @param a The array (must not be NULL).
 * @return The number of elements.
 */
size_t array_length(const Array* a);

/**
 * Reads the element at the given index.
 *
 * @param a     The array (must not be NULL).
 * @param index Position of the element, starting at 0.
 * @param out   Receives the element (must not be NULL).
 * @return 0 on success, -1 if the index is out of range.
 */
int array_get(const Array* a, size_t index, double* out);

/**
 * Writes the element at the given index.
 *
 * @param a     The array (must not be NULL).
 * @param index Position of the element, starting at 0.
 * @param value The value to store.
 * @return 0 on success, -1 if the index is out of range.
 */
int array_set(Array* a, size_t index, double value);

/**
 * Computes the sum of all elements (0.0 for an empty array).
 *
 * @param a   The array (must not be NULL).
 * @param out Receives the sum (must not be NULL).
 * @return 0 on success.
 */
int array_sum(const Array* a, double* out);

/**
 * Computes the arithmetic mean of all elements.
 *
 * @param a   The array (must not be NULL).
 * @param out Receives the mean (must not be NULL).
 * @return 0 on success, -1 if the array is empty (out is left unchanged).
 */
int array_mean(const Array* a, double* out);

/**
 * Finds the smallest element of the array.
 *
 * @param a   The array (must not be NULL).
 * @param out Receives the minimum (must not be NULL).
 * @return 0 on success, -1 if the array is empty (out is left unchanged).
 */
int array_min(const Array* a, double* out);

/**
 * Finds the largest element of the array.
 *
 * @param a   The array (must not be NULL).
 * @param out Receives the maximum (must not be NULL).
 * @return 0 on success, -1 if the array is empty (out is left unchanged).
 */
int array_max(const Array* a, double* out);

/**
 * Prints the array to standard output as "[1, 2.5, 3]" followed by a
 * newline. An empty array prints "[]".
 *
 * @param a The array (must not be NULL).
 */
void array_print(const Array* a);

/**
 * Adds corresponding elements of two arrays.
 *
 * @param a The first array (must not be NULL).
 * @param b The second array (must not be NULL).
 * @return A new array to release with array_free(), or NULL if the lengths
 *         differ or allocation fails. Both inputs are left unchanged.
 */
Array* array_add(const Array* a, const Array* b);

/**
 * Subtracts each element of b from the corresponding element of a.
 *
 * @param a The first array (must not be NULL).
 * @param b The second array (must not be NULL).
 * @return A new array to release with array_free(), or NULL if the lengths
 *         differ or allocation fails. Both inputs are left unchanged.
 */
Array* array_subtract(const Array* a, const Array* b);

/**
 * Multiplies corresponding elements of two arrays.
 *
 * @param a The first array (must not be NULL).
 * @param b The second array (must not be NULL).
 * @return A new array to release with array_free(), or NULL if the lengths
 *         differ or allocation fails. Both inputs are left unchanged.
 */
Array* array_multiply(const Array* a, const Array* b);

/**
 * Divides each element of a by the corresponding element of b.
 *
 * Floating-point division by zero yields signed infinity or NaN.
 *
 * @param a The first array (must not be NULL).
 * @param b The second array (must not be NULL).
 * @return A new array to release with array_free(), or NULL if the lengths
 *         differ or allocation fails. Both inputs are left unchanged.
 */
Array* array_divide(const Array* a, const Array* b);

/**
 * Adds a scalar to every element of an array.
 *
 * @param a     The array (must not be NULL).
 * @param value The scalar to add.
 * @return A new array to release with array_free(), or NULL if allocation fails.
 *         The input is left unchanged.
 */
Array* array_add_scalar(const Array* a, double value);

/**
 * Subtracts a scalar from every element of an array.
 *
 * @param a     The array (must not be NULL).
 * @param value The scalar to subtract.
 * @return A new array to release with array_free(), or NULL if allocation fails.
 *         The input is left unchanged.
 */
Array* array_subtract_scalar(const Array* a, double value);

/**
 * Multiplies every element of an array by a scalar.
 *
 * @param a     The array (must not be NULL).
 * @param value The scalar multiplier.
 * @return A new array to release with array_free(), or NULL if allocation fails.
 *         The input is left unchanged.
 */
Array* array_multiply_scalar(const Array* a, double value);

/**
 * Divides every element of an array by a scalar.
 *
 * Floating-point division by zero yields signed infinity or NaN.
 *
 * @param a     The array (must not be NULL).
 * @param value The scalar divisor.
 * @return A new array to release with array_free(), or NULL if allocation fails.
 *         The input is left unchanged.
 */
Array* array_divide_scalar(const Array* a, double value);

/**
 * Adds an element at the end of an array.
 *
 * The storage grows automatically when it is full: the user never has to
 * manage memory.
 *
 * @param a     The array (must not be NULL).
 * @param value The value to add.
 * @return 0 on success, -1 if the memory allocation fails
 *         (the array is then left unchanged).
 */
int array_append(Array* a, double value);

/**
 * Removes the element at the given index.
 *
 * The following elements are shifted one position to the left, so the
 * length decreases by one.
 *
 * @param a     The array (must not be NULL).
 * @param index Position of the element to remove, starting at 0.
 * @return 0 on success, -1 if the index is out of range
 *         (the array is then left unchanged).
 */
int array_remove(Array* a, size_t index);

/**
 * Joins two arrays into a new one: the elements of a, then those of b.
 *
 * The inputs are left unchanged. The same array can be given twice.
 *
 * @param a The first array (must not be NULL).
 * @param b The second array (must not be NULL).
 * @return A new array, or NULL if the memory allocation fails.
 *         The array must be released with array_free().
 */
Array* array_concat(const Array* a, const Array* b);

/**
 * Copies a half-open slice of an array.
 *
 * The element at start is included and the element at stop is excluded.
 * For example, a slice from 1 to 4 contains elements 1, 2 and 3.
 *
 * @param a     The source array (must not be NULL).
 * @param start Index of the first element to copy.
 * @param stop  Index one past the last element to copy.
 * @return A new array, or NULL if start is greater than stop, stop is greater
 *         than the source length, or allocation fails. The array must be
 *         released with array_free(). The input is left unchanged.
 */
Array* array_slice(const Array* a, size_t start, size_t stop);

/**
 * A two-dimensional matrix of doubles, stored row after row.
 *
 * The structure is opaque, like Array.
 */
typedef struct Matrix Matrix;

/**
 * Creates a new matrix of the given size, with all elements set to 0.
 *
 * @param rows Number of rows.
 * @param cols Number of columns.
 * @return A new matrix, or NULL if the size is too large or if the memory
 *         allocation fails. The matrix must be released with matrix_free().
 */
Matrix* matrix_create(size_t rows, size_t cols);

/**
 * Releases all the memory used by a matrix.
 *
 * @param m The matrix to release (NULL is accepted).
 */
void matrix_free(Matrix* m);

/**
 * Returns the number of rows in a matrix.
 *
 * @param m The matrix (must not be NULL).
 * @return The number of rows.
 */
size_t matrix_rows(const Matrix* m);

/**
 * Returns the number of columns in a matrix.
 *
 * @param m The matrix (must not be NULL).
 * @return The number of columns.
 */
size_t matrix_cols(const Matrix* m);

/**
 * Reads the element at the given row and column.
 *
 * @param m   The matrix (must not be NULL).
 * @param row Row of the element, starting at 0.
 * @param col Column of the element, starting at 0.
 * @param out Receives the element (must not be NULL).
 * @return 0 on success, -1 if the row or column is out of range
 *         (out is then left unchanged).
 */
int matrix_get(const Matrix* m, size_t row, size_t col, double* out);

/**
 * Writes the element at the given row and column.
 *
 * @param m     The matrix (must not be NULL).
 * @param row   Row of the element, starting at 0.
 * @param col   Column of the element, starting at 0.
 * @param value The value to store.
 * @return 0 on success, -1 if the row or column is out of range
 *         (the matrix is then left unchanged).
 */
int matrix_set(Matrix* m, size_t row, size_t col, double value);

/**
 * Computes the sum of a matrix along an axis.
 *
 * With axis 0, the rows are added together: one value per column.
 * With axis 1, the columns are added together: one value per row.
 * A sum of zero elements is 0.
 *
 * @param m    The matrix (must not be NULL).
 * @param axis The axis to reduce: 0 or 1.
 * @return A new array to release with array_free(), or NULL if the axis is
 *         invalid or if the memory allocation fails.
 */
Array* matrix_sum_axis(const Matrix* m, int axis);

/**
 * Computes the arithmetic mean of a matrix along an axis.
 *
 * The axis has the same meaning as in matrix_sum_axis().
 *
 * @param m    The matrix (must not be NULL).
 * @param axis The axis to reduce: 0 or 1.
 * @return A new array to release with array_free(), or NULL if the axis is
 *         invalid, if it has no element (the mean is then undefined), or if
 *         the memory allocation fails.
 */
Array* matrix_mean_axis(const Matrix* m, int axis);

/**
 * Transposes a matrix: its rows become columns.
 *
 * @param m The matrix (must not be NULL).
 * @return A new matrix to release with matrix_free(), or NULL if the memory
 *         allocation fails. The input is left unchanged.
 */
Matrix* matrix_transpose(const Matrix* m);

/**
 * Computes the matrix product of a and b, like a @ b in NumPy.
 *
 * The result has as many rows as a and as many columns as b. The same matrix
 * can be given twice.
 *
 * @param a The left matrix (must not be NULL).
 * @param b The right matrix (must not be NULL).
 * @return A new matrix to release with matrix_free(), or NULL if the number
 *         of columns of a differs from the number of rows of b, if the result
 *         is too large, or if the memory allocation fails. Both inputs are
 *         left unchanged.
 */
Matrix* matrix_matmul(const Matrix* a, const Matrix* b);

/**
 * Adds the array to every row of a matrix.
 *
 * @param m   The matrix (must not be NULL).
 * @param row The array to broadcast (must not be NULL).
 * @return A new matrix of the same dimensions, to release with matrix_free(),
 *         or NULL if the array length differs from the number of columns or
 *         allocation fails. Both inputs are left unchanged.
 */
Matrix* matrix_add_row(const Matrix* m, const Array* row);

/**
 * Subtracts the array from every row of a matrix.
 *
 * @param m   The matrix (must not be NULL).
 * @param row The array to broadcast (must not be NULL).
 * @return A new matrix of the same dimensions, to release with matrix_free(),
 *         or NULL if the array length differs from the number of columns or
 *         allocation fails. Both inputs are left unchanged.
 */
Matrix* matrix_subtract_row(const Matrix* m, const Array* row);

/**
 * Multiplies every row of a matrix element by element with the array.
 *
 * @param m   The matrix (must not be NULL).
 * @param row The array to broadcast (must not be NULL).
 * @return A new matrix of the same dimensions, to release with matrix_free(),
 *         or NULL if the array length differs from the number of columns or
 *         allocation fails. Both inputs are left unchanged.
 */
Matrix* matrix_multiply_row(const Matrix* m, const Array* row);

/**
 * Divides every row of a matrix element by element by the array.
 *
 * Floating-point division by zero yields signed infinity or NaN.
 *
 * @param m   The matrix (must not be NULL).
 * @param row The array to broadcast (must not be NULL).
 * @return A new matrix of the same dimensions, to release with matrix_free(),
 *         or NULL if the array length differs from the number of columns or
 *         allocation fails. Both inputs are left unchanged.
 */
Matrix* matrix_divide_row(const Matrix* m, const Array* row);

/**
 * Adds corresponding elements of two matrices.
 *
 * @param a The first matrix (must not be NULL).
 * @param b The second matrix (must not be NULL).
 * @return A new matrix of the same dimensions, to release with matrix_free(),
 *         or NULL if the dimensions differ or allocation fails.
 *         Both inputs are left unchanged.
 */
Matrix* matrix_add(const Matrix* a, const Matrix* b);

/**
 * Subtracts each element of b from the corresponding element of a.
 *
 * @param a The first matrix (must not be NULL).
 * @param b The second matrix (must not be NULL).
 * @return A new matrix of the same dimensions, to release with matrix_free(),
 *         or NULL if the dimensions differ or allocation fails.
 *         Both inputs are left unchanged.
 */
Matrix* matrix_subtract(const Matrix* a, const Matrix* b);

/**
 * Multiplies two matrices element by element.
 *
 * @param a The first matrix (must not be NULL).
 * @param b The second matrix (must not be NULL).
 * @return A new matrix of the same dimensions, to release with matrix_free(),
 *         or NULL if the dimensions differ or allocation fails.
 *         Both inputs are left unchanged.
 */
Matrix* matrix_multiply(const Matrix* a, const Matrix* b);

/**
 * Divides each element of a by the corresponding element of b.
 *
 * Floating-point division by zero yields signed infinity or NaN.
 *
 * @param a The first matrix (must not be NULL).
 * @param b The second matrix (must not be NULL).
 * @return A new matrix of the same dimensions, to release with matrix_free(),
 *         or NULL if the dimensions differ or allocation fails.
 *         Both inputs are left unchanged.
 */
Matrix* matrix_divide(const Matrix* a, const Matrix* b);

#endif /* CYLPH_H */
