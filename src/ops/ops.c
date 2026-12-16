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
