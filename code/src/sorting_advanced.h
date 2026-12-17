#ifndef SORTING_ADVANCED_H
#define SORTING_ADVANCED_H

#include <stdbool.h>

/* ==================== LAB 2: QUICK SORT ==================== */

int lomutoPartition(int arr[], int low, int high, long long *swapCount);
void quickSortLomuto(int arr[], int low, int high, long long *swapCount);

int hoarePartition(int arr[], int low, int high, long long *swapCount);
void quickSortHoare(int arr[], int low, int high, long long *swapCount);

void quickSortRandom(int arr[], int low, int high, long long *swapCount);

/* ==================== LAB 3: MERGE SORT & HEAP SORT ==================== */

void merge(int arr[], int left, int mid, int right);
void mergeSort(int arr[], int left, int right, int totalN, bool verbose);

void pushDown(int arr[], int root, int maxIdx);
void heapSort(int arr[], int n, bool verbose);

/* ==================== LAB 4: COUNTING SORT ==================== */

/*
 * Bien the don gian (0 <= arr[i] <= k):
 * Sap xep tu input[] sang output[]. Neu printFreq == true, in thong ke tan suat.
 * Tra ve true neu thanh cong, false neu loi (gia tri am hoac > k hoac thieu bo nho).
 */
bool countingSortSimple(const int input[], int n, int output[], int k, bool printFreq);

/*
 * Bien the nang cao (Stable Counting Sort, 0 <= A[i] <= k):
 * Dung mang tich luy C[] va duyet tu phai sang trai de dam bao tinh stable.
 */
bool countingSortStable(const int A[], int n, int B[], int k);

/*
 * Mo rong Bai tap 2: Counting Sort ho tro ca so am (vi du [-50, 50])
 * Su dung ky thuat dich chuyen offset = -minVal va cap phat dong.
 */
bool countingSortWithOffset(const int input[], int n, int output[], bool printFreq);

#endif /* SORTING_ADVANCED_H */
