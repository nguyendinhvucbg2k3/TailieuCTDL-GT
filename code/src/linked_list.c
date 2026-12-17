#include "linked_list.h"

#include <stdio.h>
#include <stdlib.h>

ListNode *createListNode(int value) {
    ListNode *newNode = (ListNode *)malloc(sizeof(ListNode));
    if (newNode == NULL) {
        fprintf(stderr, "Loi cap phat bo nho cho ListNode!\n");
        return NULL;
    }
    newNode->data = value;
    newNode->next = NULL;
    return newNode;
}

void insertFront(ListNode **head, int value) {
    ListNode *newNode = createListNode(value);
    if (newNode == NULL) {
        return;
    }
    newNode->next = *head;
    *head = newNode;
}

void insertEnd(ListNode **head, int value) {
    ListNode *newNode = createListNode(value);
    if (newNode == NULL) {
        return;
    }
    if (*head == NULL) {
        *head = newNode;
        return;
    }

    ListNode *cur = *head;
    while (cur->next != NULL) {
        cur = cur->next;
    }
    cur->next = newNode;
}

void deleteEnd(ListNode **head) {
    if (*head == NULL) {
        return;
    }
    if ((*head)->next == NULL) {
        free(*head);
        *head = NULL;
        return;
    }

    ListNode *cur = *head;
    while (cur->next->next != NULL) {
        cur = cur->next;
    }
    free(cur->next);
    cur->next = NULL;
}

void deleteFront(ListNode **head) {
    if (*head == NULL) {
        return;
    }
    ListNode *temp = *head;
    *head = (*head)->next;
    free(temp);
}

void deleteAfter(ListNode *head, int b) {
    ListNode *cur = head;
    while (cur != NULL) {
        if (cur->data == b) {
            if (cur->next == NULL) {
                return; /* Khong co node sau de xoa */
            }
            ListNode *temp = cur->next;
            cur->next = temp->next;
            free(temp);
            return;
        }
        cur = cur->next;
    }
}

void insertAfter(ListNode **head, int a, int b) {
    ListNode *cur = *head;
    while (cur != NULL) {
        if (cur->data == b) {
            ListNode *newNode = createListNode(a);
            if (newNode == NULL) {
                return;
            }
            newNode->next = cur->next;
            cur->next = newNode;
            return;
        }
        cur = cur->next;
    }
    /* Khong tim thay b -> chen vao dau theo yeu cau de bai */
    insertFront(head, a);
}

void printList(const ListNode *head) {
    if (head == NULL) {
        printf("(rong)\n");
        return;
    }
    const ListNode *cur = head;
    while (cur != NULL) {
        printf("%d", cur->data);
        if (cur->next != NULL) {
            printf(" -> ");
        }
        cur = cur->next;
    }
    printf(" -> NULL\n");
}

static void printListReverseHelper(const ListNode *node) {
    if (node == NULL) {
        return;
    }
    printListReverseHelper(node->next);
    printf("%d ", node->data);
}

void printListReverse(const ListNode *head) {
    if (head == NULL) {
        printf("(rong)\n");
        return;
    }
    printListReverseHelper(head);
    printf("\n");
}

void freeList(ListNode **head) {
    ListNode *cur = *head;
    while (cur != NULL) {
        ListNode *next = cur->next;
        free(cur);
        cur = next;
    }
    *head = NULL;
}
