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
