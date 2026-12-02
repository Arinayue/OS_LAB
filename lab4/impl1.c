#include <stddef.h>

#include "contracts.h"

int prime_count(int a, int b)
{
    int count = 0;
    long n, d;

    if (a < 1 || b < a)
        return -1;

    for (n = (a < 2) ? 2 : a; n <= b; n++) {
        for (d = 2; d < n; d++) {
            if (n % d == 0)
                break;
        }
        if (d == n)
            count++;
    }
    return count;
}

int *sort(int *array, size_t n)
{
    size_t i, j;
    int swapped, t;

    if (array == NULL)
        return NULL;

    for (i = 0; i + 1 < n; i++) {
        swapped = 0;
        for (j = 0; j + 1 < n - i; j++) {
            if (array[j] > array[j + 1]) {
                t = array[j];
                array[j] = array[j + 1];
                array[j + 1] = t;
                swapped = 1;
            }
        }
        if (!swapped)
            break;
    }
    return array;
}
