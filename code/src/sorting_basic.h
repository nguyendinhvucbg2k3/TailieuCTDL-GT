#ifndef SORTING_BASIC_H
#define SORTING_BASIC_H

#include <stdbool.h>

/* Thong ke so lan so sanh va hoan doi / dich chuyen */
typedef struct {
    long long comparisons;
    long long swaps;
} SortStats;

/*
 * Lab 1 - Phan 1: Selection Sort
 * Neu stats != NULL thi ghi nhan so lan so sanh va so lan swap.
 */
void selectionSort(int arr[], int n, SortStats *stats);

/*
 * Lab 1 - Phan 2: Bubble Sort co ban (khong co co swapped)
 */
void bubbleSortBasic(int arr[], int n, SortStats *stats);

/*
 * Lab 1 - Phan 2 (Bai tap 2): Bubble Sort cai tien (co co swapped)
 */
void bubbleSortOptimized(int arr[], int n, SortStats *stats);

/*
 * Lab 1 - Phan 3 (Bai tap 3): Insertion Sort
 * Neu verbose == true, in ra trang thai mang sau moi luot chen i.
 */
void insertionSort(int arr[], int n, bool verbose, SortStats *stats);

#endif /* SORTING_BASIC_H */
