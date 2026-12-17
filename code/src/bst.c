#include "bst.h"

#include <stdio.h>
#include <stdlib.h>

BSTNode *createBSTNode(int value) {
    BSTNode *newNode = (BSTNode *)malloc(sizeof(BSTNode));
    if (newNode == NULL) {
        fprintf(stderr, "Loi cap phat bo nho cho BSTNode!\n");
        return NULL;
    }
    newNode->data = value;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

BSTNode *bstInsert(BSTNode *root, int value) {
    if (root == NULL) {
        return createBSTNode(value);
    }

    if (value < root->data) {
        root->left = bstInsert(root->left, value);
    } else {
        root->right = bstInsert(root->right, value);
    }
    return root;
}

void bstPreOrder(const BSTNode *root) {
    if (root == NULL) {
        return;
    }
    printf("%d ", root->data);
    bstPreOrder(root->left);
    bstPreOrder(root->right);
}

void bstInOrder(const BSTNode *root) {
    if (root == NULL) {
        return;
    }
    bstInOrder(root->left);
    printf("%d ", root->data);
    bstInOrder(root->right);
}

void bstPostOrder(const BSTNode *root) {
    if (root == NULL) {
        return;
    }
    bstPostOrder(root->left);
    bstPostOrder(root->right);
    printf("%d ", root->data);
}

void bstCollectInOrder(const BSTNode *root, int outArr[], int *outCount) {
    if (root == NULL) {
        return;
    }
    bstCollectInOrder(root->left, outArr, outCount);
    outArr[*outCount] = root->data;
    (*outCount)++;
    bstCollectInOrder(root->right, outArr, outCount);
}

BSTNode *bstSearch(BSTNode *root, int key) {
    if (root == NULL || root->data == key) {
        return root;
    }
    if (key < root->data) {
        return bstSearch(root->left, key);
    }
    return bstSearch(root->right, key);
}

BSTNode *bstFindMin(BSTNode *root) {
    if (root == NULL) {
        return NULL;
    }
    while (root->left != NULL) {
        root = root->left;
    }
    return root;
}

BSTNode *bstDelete(BSTNode *root, int key) {
    if (root == NULL) {
        return NULL;
    }

    if (key < root->data) {
        root->left = bstDelete(root->left, key);
    } else if (key > root->data) {
        root->right = bstDelete(root->right, key);
    } else {
        /* Truong hop 1 & 2: nut la hoac chi co 1 con */
        if (root->left == NULL) {
            BSTNode *temp = root->right;
            free(root);
            return temp;
        } else if (root->right == NULL) {
            BSTNode *temp = root->left;
            free(root);
            return temp;
        }

        /* Truong hop 3: co ca 2 con -> thay bang in-order successor */
        BSTNode *successor = bstFindMin(root->right);
        root->data = successor->data;
        root->right = bstDelete(root->right, successor->data);
    }
    return root;
}

void bstFree(BSTNode *root) {
    if (root == NULL) {
        return;
    }
    /* Giai phong theo hau thu tu (post-order): trai -> phai -> goc */
    bstFree(root->left);
    bstFree(root->right);
    free(root);
}
