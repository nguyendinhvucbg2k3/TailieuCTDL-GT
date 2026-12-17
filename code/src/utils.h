#ifndef UTILS_H
#define UTILS_H

#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif

#include <stdbool.h>
#include <stddef.h>

/* Hoan doi gia tri 2 so nguyen */
void swapInt(int *a, int *b);

/* In mang so nguyen ra man hinh */
void printArray(const int arr[], int n);

/* Sao chep mang src sang dest */
void copyArray(const int src[], int dest[], int n);

/* Kiem tra mang da duoc sap xep tang dan hay chua */
bool isSortedAscending(const int arr[], int n);

/* Xoa bo dem nhap (tranh troi lenh khi dung scanf/fgets) */
void clearInputBuffer(void);

/* Doc mot so nguyen an toan tu ban phim voi prompt */
int readInt(const char *prompt);

/*
 * Cho nguoi dung chon dung du lieu mau (theo giao trinh) hoac nhap tay.
 * Cap phat dong mang ket qua va tra ve con tro mang, ghi kich thuoc vao *outN.
 * Nguoi goi phai free() mang tra ve sau khi dung.
 */
int *chooseOrInputArray(const int sample[], int sampleN, int *outN);

#endif /* UTILS_H */
