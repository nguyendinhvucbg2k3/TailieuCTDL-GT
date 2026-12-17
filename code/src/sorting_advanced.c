#include "sorting_advanced.h"
#include "utils.h"

#include <stdio.h>
#include <stdlib.h>

/* ==================== LAB 2: QUICK SORT ==================== */

int lomutoPartition(int arr[], int low, int high, long long *swapCount) {
    int pivot = arr[high];
    int i = low - 1;

    for (int j = low; j < high; j++) {
        if (arr[j] < pivot) {
            i++;
            swapInt(&arr[i], &arr[j]);
            if (swapCount != NULL) {
                (*swapCount)++;
            }
        }
    }

    swapInt(&arr[i + 1], &arr[high]);
    if (swapCount != NULL) {
        (*swapCount)++;
    }
    return i + 1;
}

void quickSortLomuto(int arr[], int low, int high, long long *swapCount) {
    if (low < high) {
        int pi = lomutoPartition(arr, low, high, swapCount);
        quickSortLomuto(arr, low, pi - 1, swapCount);
        quickSortLomuto(arr, pi + 1, high, swapCount);
    }
}

int hoarePartition(int arr[], int low, int high, long long *swapCount) {
    int pivot = arr[low];
    int i = low - 1;
    int u = high + 1;

    while (true) {
        do {
            i++;
        } while (arr[i] < pivot);

        do {
            u--;
        } while (arr[u] > pivot);

        if (i >= u) {
            return u;
        }

        swapInt(&arr[i], &arr[u]);
        if (swapCount != NULL) {
            (*swapCount)++;
        }
    }
}

void quickSortHoare(int arr[], int low, int high, long long *swapCount) {
    if (low < high) {
        int pi = hoarePartition(arr, low, high, swapCount);
        /* Luu y quan trong: Hoare goi (low, pi) thay vi (low, pi - 1) */
        quickSortHoare(arr, low, pi, swapCount);
        quickSortHoare(arr, pi + 1, high, swapCount);
    }
}

void quickSortRandom(int arr[], int low, int high, long long *swapCount) {
    if (low >= high) {
        return;
    }

    int randIndex = low + rand() % (high - low + 1);
    int k = arr[randIndex];

    int i = low;
    int j = high;

    do {
        while (arr[i] < k) {
            i++;
        }
        while (arr[j] > k) {
            j--;
        }
        if (i <= j) {
            if (i < j) {
                swapInt(&arr[i], &arr[j]);
                if (swapCount != NULL) {
                    (*swapCount)++;
                }
            }
            i++;
            j--;
        }
    } while (i <= j);

    quickSortRandom(arr, low, j, swapCount);
    quickSortRandom(arr, i, high, swapCount);
}

/* ==================== LAB 3: MERGE SORT & HEAP SORT ==================== */

void merge(int arr[], int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    int *L = (int *)malloc((size_t)n1 * sizeof(int));
    int *R = (int *)malloc((size_t)n2 * sizeof(int));
    if (L == NULL || R == NULL) {
        free(L);
        free(R);
        fprintf(stderr, "Loi cap phat bo nho trong merge()!\n");
        return;
    }

    for (int i = 0; i < n1; i++) {
        L[i] = arr[left + i];
    }
    for (int j = 0; j < n2; j++) {
        R[j] = arr[mid + 1 + j];
    }

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        /* Dung <= de dam bao tinh stable */
        if (L[i] <= R[j]) {
            arr[k++] = L[i++];
        } else {
            arr[k++] = R[j++];
        }
    }

    while (i < n1) {
        arr[k++] = L[i++];
    }
    while (j < n2) {
        arr[k++] = R[j++];
    }

    free(L);
    free(R);
}

void mergeSort(int arr[], int left, int right, int totalN, bool verbose) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSort(arr, left, mid, totalN, verbose);
        mergeSort(arr, mid + 1, right, totalN, verbose);
        merge(arr, left, mid, right);

        if (verbose) {
            printf("  Sau merge [%d..%d] (mid=%d): ", left, right, mid);
            printArray(arr, totalN);
        }
    }
}

void pushDown(int arr[], int root, int maxIdx) {
    int i = root;

    while (2 * i + 1 <= maxIdx) {
        int largest = 2 * i + 1; /* Gia su con trai lon hon */
        if (2 * i + 2 <= maxIdx && arr[largest] < arr[2 * i + 2]) {
            largest = 2 * i + 2; /* Con phai lon hon */
        }

        if (arr[i] < arr[largest]) {
            swapInt(&arr[i], &arr[largest]);
            i = largest;
        } else {
            break;
        }
    }
}

void heapSort(int arr[], int n, bool verbose) {
    if (n <= 1) {
        return;
    }

    /* Giai doan 1: Xay dung Max-Heap */
    int par = (n - 2) / 2;
    for (int i = par; i >= 0; i--) {
        pushDown(arr, i, n - 1);
    }

    if (verbose) {
        printf("  Sau Giai doan 1 (Max-Heap): ");
        printArray(arr, n);
    }

    /* Giai doan 2: Sap xep */
    for (int i = n - 1; i > 0; i--) {
        swapInt(&arr[0], &arr[i]);
        pushDown(arr, 0, i - 1);

        if (verbose) {
            printf("  Sau buoc i = %d (dua %d ve cuoi): ", i, arr[i]);
            printArray(arr, n);
        }
    }
}

/* ==================== LAB 4: COUNTING SORT ==================== */

bool countingSortSimple(const int input[], int n, int output[], int k, bool printFreq) {
    if (n < 0 || k < 0) {
        return false;
    }
    if (n == 0) {
        return true;
    }

    int *count = (int *)calloc((size_t)(k + 1), sizeof(int));
    if (count == NULL) {
        return false;
    }

    /* Buoc 1: Dem tan suat */
    for (int i = 0; i < n; i++) {
        if (input[i] < 0 || input[i] > k) {
            free(count);
            return false;
        }
        count[input[i]]++;
    }

    if (printFreq) {
        printf("  Thong ke tan suat xuat hien:\n");
        for (int i = 0; i <= k; i++) {
            if (count[i] > 0) {
                printf("    Gia tri %d xuat hien %d lan\n", i, count[i]);
            }
        }
    }

    /* Buoc 2: Tai tao mang output */
    int index = 0;
    for (int i = 0; i <= k; i++) {
        for (int j = 0; j < count[i]; j++) {
            output[index++] = i;
        }
    }

    free(count);
    return true;
}

bool countingSortStable(const int A[], int n, int B[], int k) {
    if (n < 0 || k < 0) {
        return false;
    }
    if (n == 0) {
        return true;
    }

    int *C = (int *)calloc((size_t)(k + 1), sizeof(int));
    if (C == NULL) {
        return false;
    }

    /* Buoc 1: Dem */
    for (int i = 0; i < n; i++) {
        if (A[i] < 0 || A[i] > k) {
            free(C);
            return false;
        }
        C[A[i]]++;
    }

    /* Buoc 2: Tich luy */
    for (int i = 1; i <= k; i++) {
        C[i] += C[i - 1];
    }

    /* Buoc 3: Dat vao dung vi tri, duyet tu phai sang trai de giu stable */
    for (int i = n - 1; i >= 0; i--) {
        int val = A[i];
        B[C[val] - 1] = val;
        C[val]--;
    }

    free(C);
    return true;
}

bool countingSortWithOffset(const int input[], int n, int output[], bool printFreq) {
    if (n < 0) {
        return false;
    }
    if (n == 0) {
        return true;
    }

    int minVal = input[0];
    int maxVal = input[0];
    for (int i = 1; i < n; i++) {
        if (input[i] < minVal) minVal = input[i];
        if (input[i] > maxVal) maxVal = input[i];
    }

    long long range = (long long)maxVal - (long long)minVal + 1;
    if (range <= 0 || range > 10000000LL) {
        /* Gioi han an toan bo nho cho Counting Sort */
        return false;
    }

    int *count = (int *)calloc((size_t)range, sizeof(int));
    if (count == NULL) {
        return false;
    }

    /* Buoc 1: Dem voi dich chuyen offset = -minVal */
    for (int i = 0; i < n; i++) {
        count[input[i] - minVal]++;
    }

    if (printFreq) {
        printf("  Thong ke tan suat (khoang [%d, %d]):\n", minVal, maxVal);
        for (long long i = 0; i < range; i++) {
            if (count[i] > 0) {
                printf("    Gia tri %lld xuat hien %d lan\n", i + minVal, count[i]);
            }
        }
    }

    /* Buoc 2: Tai tao */
    int index = 0;
    for (long long i = 0; i < range; i++) {
        for (int j = 0; j < count[i]; j++) {
            output[index++] = (int)(i + minVal);
        }
    }

    free(count);
    return true;
}
