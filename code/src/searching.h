#ifndef SEARCHING_H
#define SEARCHING_H

#include <stdbool.h>

/* Lab 5 - Bai 5: Cau truc SinhVien */
typedef struct {
    int mssv;
    char hoten[50];
} SinhVien;

/* Bai 1: Tim kiem tuan tu - tra ve chi so dau tien, hoac -1 neu khong thay */
int linearSearch(const int arr[], int n, int x);

/* Bai 2: Tim tat ca vi tri xuat hien cua x, luu vao result[] va ghi so luong vao *count */
void findAll(const int arr[], int n, int x, int result[], int *count);

/* Bai 3: Tim kiem nhi phan - phien ban vong lap (tra ve chi so hoac -1) */
int binarySearchIterative(const int arr[], int n, int x);

/* Tim kiem nhi phan - phien ban de quy theo giao trinh */
int binarySearchRecursive(const int arr[], int l, int r, int x);

/* Bai 5 (Nang cao): Tim sinh vien theo MSSV, tra ve con tro SinhVien* hoac NULL */
SinhVien *timSinhVien(SinhVien arr[], int n, int mssv);

#endif /* SEARCHING_H */
