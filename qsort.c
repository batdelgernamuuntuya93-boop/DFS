
#include "my_qsort.h"
#include <stdlib.h>
#include <time.h>

#ifndef CUTOFF
#define CUTOFF 10
#endif

static int init_seed = 0;

/* Insertion sort */
static void insertion_sort(int a[], int lo, int hi)
{
    for (int i = lo + 1; i <= hi; i++) {
        int key = a[i];
        int j = i - 1;

        while (j >= lo && a[j] > key) {
            a[j + 1] = a[j];
            j--;
        }

        a[j + 1] = key;
    }
}

/* Swap */
static void swap(int *a, int *b)
{
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

/* Random shuffle */
static void random_shuffle(int a[], int lo, int hi)
{
    if (lo >= hi)
        return;

    if (init_seed == 0) {
        srand(time(NULL));
        init_seed = 1;
    }

    int i, j;

    for (i = hi; i > lo; i--) {
        j = lo + rand() % (i - lo + 1);
        swap(&a[i], &a[j]);
    }
}

/* Single-pivot quicksort */
static void _single_pivot_qsort(int a[], int lo, int hi)
{
    if (lo >= hi)
        return;

    if (hi - lo + 1 <= CUTOFF) {
        insertion_sort(a, lo, hi);
        return;
    }

    int pivot = a[lo];
    int i = lo + 1;
    int j = hi;

    while (i <= j) {
        while (i <= hi && a[i] < pivot)
            i++;

        while (j > lo && a[j] > pivot)
            j--;

        if (i >= j)
            break;

        swap(&a[i], &a[j]);
        i++;
        j--;
    }

    swap(&a[lo], &a[j]);

    _single_pivot_qsort(a, lo, j - 1);
    _single_pivot_qsort(a, j + 1, hi);
}

/* Single-pivot wrapper */
void single_pivot_qsort(int a[], int lo, int hi)
{
    random_shuffle(a, lo, hi);
    _single_pivot_qsort(a, lo, hi);
}

/* Dual-pivot quicksort */
static void _dual_pivot_qsort(int a[], int lo, int hi)
{
    if (lo >= hi)
        return;

    if (hi - lo + 1 <= CUTOFF) {
        insertion_sort(a, lo, hi);
        return;
    }

    if (a[lo] > a[hi])
        swap(&a[lo], &a[hi]);

    int p = a[lo];
    int q = a[hi];

    int lt = lo + 1;
    int gt = hi - 1;
    int i = lo + 1;

    while (i <= gt) {
        if (a[i] < p) {
            swap(&a[i], &a[lt]);
            lt++;
            i++;
        }
        else if (a[i] > q) {
            while (a[gt] > q && i < gt)
                gt--;

            swap(&a[i], &a[gt]);
            gt--;

            if (a[i] < p) {
                swap(&a[i], &a[lt]);
                lt++;
            }

            i++;
        }
        else {
            i++;
        }
    }

    lt--;
    gt++;

    swap(&a[lo], &a[lt]);
    swap(&a[hi], &a[gt]);

    if (p == q) {
        _single_pivot_qsort(a, lo, hi);
        return;
    }

    _dual_pivot_qsort(a, lo, lt - 1);
    _dual_pivot_qsort(a, lt + 1, gt - 1);
    _dual_pivot_qsort(a, gt + 1, hi);
}

/* Dual-pivot wrapper */
void dual_pivot_qsort(int a[], int lo, int hi)
{
    random_shuffle(a, lo, hi);
    _dual_pivot_qsort(a, lo, hi);
}


