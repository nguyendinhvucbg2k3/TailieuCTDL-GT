#include "utils.h"

#include <stdio.h>
#include <stdlib.h>

void swapInt(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void printArray(const int arr[], int n) {
    printf("[");
    for (int i = 0; i < n; i++) {
        printf("%d", arr[i]);
        if (i < n - 1) {
            printf(" ");
        }
    }
    printf("]\n");
}

void copyArray(const int src[], int dest[], int n) {
    for (int i = 0; i < n; i++) {
        dest[i] = src[i];
    }
}

bool isSortedAscending(const int arr[], int n) {
    for (int i = 1; i < n; i++) {
        if (arr[i - 1] > arr[i]) {
            return false;
        }
    }
    return true;
}

void clearInputBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        /* bo qua ky tu thua */
    }
}

int readInt(const char *prompt) {
    int value = 0;
    while (true) {
        if (prompt != NULL) {
            printf("%s", prompt);
        }
        int res = scanf("%d", &value);
        if (res == 1) {
            clearInputBuffer();
            return value;
        }
        if (res == EOF) {
            return 0;
        }
        printf("  [!] Gia tri khong hop le. Vui long nhap mot so nguyen.\n");
        clearInputBuffer();
    }
}

int *chooseOrInputArray(const int sample[], int sampleN, int *outN) {
    printf("\nChon nguon du lieu:\n");
    printf("  1. Dung du lieu mau theo giao trinh: ");
    printArray(sample, sampleN);
    printf("  2. Nhap mang tu ban phim\n");

    int choice = readInt("Lua chon cua ban (1-2): ");
    if (choice == 2) {
        int n = 0;
        do {
            n = readInt("Nhap so luong phan tu n (n > 0): ");
            if (n <= 0) {
                printf("  [!] n phai lon hon 0.\n");
            }
        } while (n <= 0);

        int *arr = (int *)malloc((size_t)n * sizeof(int));
        if (arr == NULL) {
            fprintf(stderr, "Loi cap phat bo nho!\n");
            *outN = 0;
            return NULL;
        }
        printf("Nhap %d so nguyen:\n", n);
        for (int i = 0; i < n; i++) {
            char buf[32];
            snprintf(buf, sizeof(buf), "  arr[%d] = ", i);
            arr[i] = readInt(buf);
        }
        *outN = n;
        return arr;
    }

    int *arr = (int *)malloc((size_t)sampleN * sizeof(int));
    if (arr == NULL) {
        fprintf(stderr, "Loi cap phat bo nho!\n");
        *outN = 0;
        return NULL;
    }
    copyArray(sample, arr, sampleN);
    *outN = sampleN;
    return arr;
}
