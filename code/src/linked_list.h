#ifndef LINKED_LIST_H
#define LINKED_LIST_H

/* Lab 6: Danh sach lien ket don (Singly Linked List) */
typedef struct ListNode {
    int data;
    struct ListNode *next;
} ListNode;

ListNode *createListNode(int value);

/* Bai 1: Them vao dau danh sach - O(1) */
void insertFront(ListNode **head, int value);

/* Bai 2: Them vao cuoi danh sach - O(n) */
void insertEnd(ListNode **head, int value);

/* Bai 3: Xoa phan tu o cuoi danh sach - O(n) */
void deleteEnd(ListNode **head);

/* Bai 4: Xoa phan tu o dau danh sach - O(1) */
void deleteFront(ListNode **head);

/* Bai 5: Xoa phan tu lien sau node co gia tri b - O(n) */
void deleteAfter(ListNode *head, int b);

/* Bai 6: Them a vao sau node co gia tri b (khong tim thay b thi chen dau) - O(n) */
void insertAfter(ListNode **head, int a, int b);

/* In danh sach tu dau den cuoi */
void printList(const ListNode *head);

/* Cau hoi mo rong: In danh sach nguoc bang de quy khong dung mang phu */
void printListReverse(const ListNode *head);

/* Giai phong toan bo bo nho danh sach */
void freeList(ListNode **head);

#endif /* LINKED_LIST_H */
