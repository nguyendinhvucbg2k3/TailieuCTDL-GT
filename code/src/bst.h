#ifndef BST_H
#define BST_H

/* Lab 8: Cay nhi phan tim kiem (Binary Search Tree - BST) */
typedef struct BSTNode {
    int data;
    struct BSTNode *left;
    struct BSTNode *right;
} BSTNode;

BSTNode *createBSTNode(int value);

/* Chen gia tri vao BST (trai nho hon, phai lon hon hoac bang) */
BSTNode *bstInsert(BSTNode *root, int value);

/* Cac phep duyet cay */
void bstPreOrder(const BSTNode *root);
void bstInOrder(const BSTNode *root);
void bstPostOrder(const BSTNode *root);

/* Luu ket qua duyet in-order vao mang (dung cho kiem chung tinh chat BST) */
void bstCollectInOrder(const BSTNode *root, int outArr[], int *outCount);

/* Tim kiem gia tri trong BST - O(log n) trung binh */
BSTNode *bstSearch(BSTNode *root, int key);

/* Tim nut nho nhat trong cay (di het sang trai) */
BSTNode *bstFindMin(BSTNode *root);

/* Xoa nut khoi BST (xu ly du 3 truong hop: la, 1 con, 2 con dung in-order successor) */
BSTNode *bstDelete(BSTNode *root, int key);

/* Giai phong toan bo bo nho cay theo thu tu hau thu tu (post-order) */
void bstFree(BSTNode *root);

#endif /* BST_H */
