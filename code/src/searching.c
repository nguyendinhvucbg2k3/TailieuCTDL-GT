#include "searching.h"

#include <stddef.h>

int linearSearch(const int arr[], int n, int x) {
    for (int i = 0; i < n; i++) {
        if (arr[i] == x) {
            return i;
        }
    }
    return -1;
}

void findAll(const int arr[], int n, int x, int result[], int *count) {
    *count = 0;
    for (int i = 0; i < n; i++) {
        if (arr[i] == x) {
            result[*count] = i;
            (*count)++;
        }
    }
}

int binarySearchIterative(const int arr[], int n, int x) {
    int l = 0;
    int r = n - 1;
    while (l <= r) {
        int mid = l + (r - l) / 2;
        if (arr[mid] == x) {
            return mid;
        } else if (arr[mid] > x) {
            r = mid - 1;
        } else {
            l = mid + 1;
        }
    }
    return -1;
}

int binarySearchRecursive(const int arr[], int l, int r, int x) {
    if (l <= r) {
        int mid = l + (r - l) / 2;
        if (arr[mid] == x) {
            return mid;
        } else if (arr[mid] > x) {
            return binarySearchRecursive(arr, l, mid - 1, x);
        } else {
            return binarySearchRecursive(arr, mid + 1, r, x);
        }
    }
    return -1;
}

SinhVien *timSinhVien(SinhVien arr[], int n, int mssv) {
    for (int i = 0; i < n; i++) {
        if (arr[i].mssv == mssv) {
            return &arr[i];
        }
    }
    return NULL;
}
