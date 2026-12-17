#include "sorting_basic.h"
#include "utils.h"

#include <stdio.h>

void selectionSort(int arr[], int n, SortStats *stats) {
    if (stats != NULL) {
        stats->comparisons = 0;
        stats->swaps = 0;
    }

    for (int i = 0; i < n - 1; i++) {
        int indexMin = i;
        for (int j = i + 1; j < n; j++) {
            if (stats != NULL) {
                stats->comparisons++;
            }
            if (arr[j] < arr[indexMin]) {
                indexMin = j;
            }
        }
        /* Theo giao trinh: swap sau khi tim xong min trong phan con lai */
        swapInt(&arr[i], &arr[indexMin]);
        if (stats != NULL) {
            stats->swaps++;
        }
    }
}

void bubbleSortBasic(int arr[], int n, SortStats *stats) {
    if (stats != NULL) {
        stats->comparisons = 0;
        stats->swaps = 0;
    }

    for (int i = n - 1; i > 0; i--) {
        for (int j = 0; j < i; j++) {
            if (stats != NULL) {
                stats->comparisons++;
            }
            if (arr[j] > arr[j + 1]) {
                swapInt(&arr[j], &arr[j + 1]);
                if (stats != NULL) {
                    stats->swaps++;
                }
            }
        }
    }
}

void bubbleSortOptimized(int arr[], int n, SortStats *stats) {
    if (stats != NULL) {
        stats->comparisons = 0;
        stats->swaps = 0;
    }

    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < n - i - 1; j++) {
            if (stats != NULL) {
                stats->comparisons++;
            }
            if (arr[j] > arr[j + 1]) {
                swapInt(&arr[j], &arr[j + 1]);
                swapped = true;
                if (stats != NULL) {
                    stats->swaps++;
                }
            }
        }
        if (!swapped) {
            break;
        }
    }
}

void insertionSort(int arr[], int n, bool verbose, SortStats *stats) {
    if (stats != NULL) {
        stats->comparisons = 0;
        stats->swaps = 0; /* Dem so lan dich chuyen (shifts) */
    }

    for (int i = 1; i < n; i++) {
        int tmp = arr[i];
        int j = i - 1;

        while (j >= 0) {
            if (stats != NULL) {
                stats->comparisons++;
            }
            if (arr[j] > tmp) {
                arr[j + 1] = arr[j];
                j--;
                if (stats != NULL) {
                    stats->swaps++;
                }
            } else {
                break;
            }
        }
        arr[j + 1] = tmp;

        if (verbose) {
            printf("  Sau buoc i = %d (chen %d): ", i, tmp);
            printArray(arr, n);
        }
    }
}
