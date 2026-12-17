#ifndef STACK_QUEUE_H
#define STACK_QUEUE_H

#include <stdbool.h>

#define SQ_MAX 100

/* ==================== LAB 7 - PHAN 1: STACK (LIFO) ==================== */

typedef struct {
    int arr[SQ_MAX];
    int top; /* -1 nghia la Stack rong */
} ArrayStack;

void stackInit(ArrayStack *s);
bool stackIsEmpty(const ArrayStack *s);
bool stackIsFull(const ArrayStack *s);
bool stackPush(ArrayStack *s, int val);
bool stackPop(ArrayStack *s, int *outVal);
bool stackPeek(const ArrayStack *s, int *outVal);
void stackPrint(const ArrayStack *s);

/* Ung dung kinh dien cua Stack: Kiem tra bieu thuc co dau ngoac (), [], {} hop le khong */
bool isBalancedParentheses(const char *expr);

/* ==================== LAB 7 - PHAN 2: CIRCULAR QUEUE (FIFO) ==================== */

typedef struct {
    int arr[SQ_MAX];
    int left;  /* Chi so dau hang - phan tu se duoc phuc vu tiep */
    int right; /* Chi so cuoi hang - phan tu moi nhat vua xep vao */
    int count; /* So phan tu hien co trong hang doi */
} CircularQueue;

void queueInit(CircularQueue *q);
bool queueIsEmpty(const CircularQueue *q);
bool queueIsFull(const CircularQueue *q);
bool enQueue(CircularQueue *q, int val);
bool deQueue(CircularQueue *q, int *outVal);
void queuePrint(const CircularQueue *q);

#endif /* STACK_QUEUE_H */
