#include "cylph.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Internal layout of an Array. Hidden from the users of the library. */
struct Array {
    double* data;    /* elements stored in a heap-allocated block */
    size_t length;   /* number of elements currently in the array */
    size_t capacity; /* number of elements the block can hold */
};

Array* array_create(size_t length) {
    Array* a = malloc(sizeof(Array));
    if (a == NULL) {
        return NULL;
    }

    /* Allocate at least one slot, so that data is never NULL. */
    size_t capacity = (length > 0) ? length : 1;

    /* calloc sets every element to 0. */
    a->data = calloc(capacity, sizeof(double));
    if (a->data == NULL) {
        free(a);
        return NULL;
    }

    a->length = length;
    a->capacity = capacity;
    return a;
}

Array* array_linspace(double start, double stop, size_t count) {
    Array* a = array_create(count);
    if (a == NULL || count < 2) {
        if (a != NULL && count == 1) {
            a->data[0] = start;
        }
        return a;
    }

    double denominator = (double)(count - 1);
    a->data[0] = start;
    for (size_t i = 1; i < count - 1; i++) {
        double fraction = (double)i / denominator;
        a->data[i] = start * (1.0 - fraction) + stop * fraction;
    }
    a->data[count - 1] = stop;
    return a;
}

void array_free(Array* a) {
    if (a == NULL) {
        return;
    }
    free(a->data);
    free(a);
}

size_t array_length(const Array* a) { return a->length; }

int array_get(const Array* a, size_t index, double* out) {
    if (index >= a->length) {
        return -1;
    }
    *out = a->data[index];
    return 0;
}

int array_set(Array* a, size_t index, double value) {
    if (index >= a->length) {
        return -1;
    }
    a->data[index] = value;
    return 0;
}

int array_sum(const Array* a, double* out) {
    double sum = 0.0;
    for (size_t i = 0; i < a->length; i++) {
        sum += a->data[i];
    }
    *out = sum;
    return 0;
}

int array_mean(const Array* a, double* out) {
    if (a->length == 0) {
        return -1;
    }

    double sum;
    array_sum(a, &sum);
    *out = sum / (double)a->length;
    return 0;
}

int array_min(const Array* a, double* out) {
    if (a->length == 0) {
        return -1;
    }

    double min = a->data[0];
    for (size_t i = 1; i < a->length; i++) {
        if (a->data[i] < min) {
            min = a->data[i];
        }
    }
    *out = min;
    return 0;
}

int array_max(const Array* a, double* out) {
    if (a->length == 0) {
        return -1;
    }

    double max = a->data[0];
    for (size_t i = 1; i < a->length; i++) {
        if (a->data[i] > max) {
            max = a->data[i];
        }
    }
    *out = max;
    return 0;
}

void array_print(const Array* a) {
    putchar('[');
    for (size_t i = 0; i < a->length; i++) {
        if (i > 0) {
            printf(", ");
        }
        printf("%g", a->data[i]);
    }
    printf("]\n");
}

int array_append(Array* a, double value) {
    if (a->length == a->capacity) {
        /* Refuse to grow if doubling the block size would overflow. */
        if (a->capacity > SIZE_MAX / 2 / sizeof(double)) {
            return -1;
        }
        size_t new_capacity = a->capacity * 2;

        /* Use a temporary pointer: if realloc fails, a->data is still valid. */
        double* new_data = realloc(a->data, new_capacity * sizeof(double));
        if (new_data == NULL) {
            return -1;
        }
        a->data = new_data;
        a->capacity = new_capacity;
    }

    a->data[a->length] = value;
    a->length++;
    return 0;
}

int array_remove(Array* a, size_t index) {
    if (index >= a->length) {
        return -1;
    }

    /* Shift the elements after index one position to the left.
     * memmove (not memcpy) because source and destination overlap. */
    size_t count_after = a->length - index - 1;
    memmove(&a->data[index], &a->data[index + 1], count_after * sizeof(double));

    a->length--;
    return 0;
}

Array* array_concat(const Array* a, const Array* b) {
    /* The sum cannot overflow: both lengths count doubles held in memory. */
    Array* result = array_create(a->length + b->length);
    if (result == NULL) {
        return NULL;
    }

    memcpy(result->data, a->data, a->length * sizeof(double));
    memcpy(result->data + a->length, b->data, b->length * sizeof(double));
    return result;
}

Array* array_slice(const Array* a, size_t start, size_t stop) {
    if (start > stop || stop > a->length) {
        return NULL;
    }

    size_t count = stop - start;
    Array* result = array_create(count);
    if (result == NULL) {
        return NULL;
    }

    memcpy(result->data, a->data + start, count * sizeof(double));
    return result;
}
