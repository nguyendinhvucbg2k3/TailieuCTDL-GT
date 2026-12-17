#include "stack_queue.h"

#include <stdio.h>

/* ==================== STACK (LIFO) ==================== */

void stackInit(ArrayStack *s) {
    s->top = -1;
}

bool stackIsEmpty(const ArrayStack *s) {
    return s->top == -1;
}

bool stackIsFull(const ArrayStack *s) {
    return s->top == SQ_MAX - 1;
}

bool stackPush(ArrayStack *s, int val) {
    if (stackIsFull(s)) {
        return false;
    }
    s->top++;
    s->arr[s->top] = val;
    return true;
}

bool stackPop(ArrayStack *s, int *outVal) {
    if (stackIsEmpty(s)) {
        return false;
    }
    if (outVal != NULL) {
        *outVal = s->arr[s->top];
    }
    s->top--;
    return true;
}

bool stackPeek(const ArrayStack *s, int *outVal) {
    if (stackIsEmpty(s)) {
        return false;
    }
    if (outVal != NULL) {
        *outVal = s->arr[s->top];
    }
    return true;
}

void stackPrint(const ArrayStack *s) {
    if (stackIsEmpty(s)) {
        printf("Stack: (rong)\n");
        return;
    }
    printf("Stack (day -> dinh): [");
    for (int i = 0; i <= s->top; i++) {
        printf("%d", s->arr[i]);
        if (i < s->top) {
            printf(" ");
        }
    }
    printf("] <- top\n");
}

static bool isMatchingPair(char open, char close) {
    return (open == '(' && close == ')') ||
           (open == '[' && close == ']') ||
           (open == '{' && close == '}');
}

bool isBalancedParentheses(const char *expr) {
    if (expr == NULL) {
        return false;
    }
    ArrayStack s;
    stackInit(&s);

    for (int i = 0; expr[i] != '\0'; i++) {
        char ch = expr[i];
        if (ch == '(' || ch == '[' || ch == '{') {
            if (!stackPush(&s, (int)ch)) {
                return false; /* Tran stack */
            }
        } else if (ch == ')' || ch == ']' || ch == '}') {
            int topChar = 0;
            if (!stackPop(&s, &topChar)) {
                return false; /* Gap ngoac dong khi stack rong */
            }
            if (!isMatchingPair((char)topChar, ch)) {
                return false; /* Khong khop loai ngoac */
            }
        }
    }

    return stackIsEmpty(&s);
}

/* ==================== CIRCULAR QUEUE (FIFO) ==================== */

void queueInit(CircularQueue *q) {
    q->left = 0;
    q->right = -1;
    q->count = 0;
}

bool queueIsEmpty(const CircularQueue *q) {
    return q->count == 0;
}

bool queueIsFull(const CircularQueue *q) {
    return q->count == SQ_MAX;
}

bool enQueue(CircularQueue *q, int val) {
    if (queueIsFull(q)) {
        return false;
    }
    if (q->right == SQ_MAX - 1) {
        q->right = 0; /* Quay vong ve dau mang */
    } else {
        q->right++;
    }
    q->arr[q->right] = val;
    q->count++;
    return true;
}

bool deQueue(CircularQueue *q, int *outVal) {
    if (queueIsEmpty(q)) {
        return false;
    }
    if (outVal != NULL) {
        *outVal = q->arr[q->left];
    }
    if (q->left == SQ_MAX - 1) {
        q->left = 0; /* Quay vong ve dau mang */
    } else {
        q->left++;
    }
    q->count--;
    return true;
}

void queuePrint(const CircularQueue *q) {
    if (queueIsEmpty(q)) {
        printf("Queue: (rong)\n");
        return;
    }
    printf("Queue (dau -> cuoi, count=%d): [", q->count);
    for (int i = 0; i < q->count; i++) {
        int idx = (q->left + i) % SQ_MAX;
        printf("%d", q->arr[idx]);
        if (i < q->count - 1) {
            printf(" ");
        }
    }
    printf("]\n");
}
