#include "cylph.h"

int main(void) {
    Array* a = array_create(3);
    Array* b = array_add_scalar(a, 4.0);
    if (b == NULL) {
        array_free(a);
        return 1;
    }

    array_print(b); /* [4, 4, 4] */
    double sum = 0.0;
    int ok = array_sum(b, &sum) == 0 && sum == 12.0;

    array_free(b);
    array_free(a);
    return ok ? 0 : 1;
}
