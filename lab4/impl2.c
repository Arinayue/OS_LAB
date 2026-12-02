#include <stddef.h>
#include <stdlib.h>

#include "contracts.h"

int prime_count(int a, int b)
{
    char *composite;
    long i, j;
    int count = 0;

    if (a < 1 || b < a)
        return -1;

    composite = calloc((size_t)b + 1, 1);
    if (composite == NULL)
        return -1;

    for (i = 2; i * i <= b; i++) {
        if (composite[i])
            continue;
        for (j = i * i; j <= b; j += i)
            composite[j] = 1;
    }

    for (i = (a < 2) ? 2 : a; i <= b; i++) {
        if (!composite[i])
            count++;
    }

    free(composite);
    return count;
}

static void quicksort(int *a, long lo, long hi)
{
    long i, j;
    int pivot, t;

    while (lo < hi) {
        pivot = a[lo + (hi - lo) / 2];
        i = lo - 1;
        j = hi + 1;
        for (;;) {
            do {
                i++;
            } while (a[i] < pivot);
            do {
                j--;
            } while (a[j] > pivot);
            if (i >= j)
                break;
            t = a[i];
            a[i] = a[j];
            a[j] = t;
        }

        if (j - lo < hi - (j + 1)) {
            quicksort(a, lo, j);
            lo = j + 1;
        } else {
            quicksort(a, j + 1, hi);
            hi = j;
        }
    }
}

int *sort(int *array, size_t n)
{
    if (array == NULL)
        return NULL;
    if (n > 1)
        quicksort(array, 0, (long)n - 1);
    return array;
}
