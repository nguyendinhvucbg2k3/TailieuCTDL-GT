#include "../src/utils.h"
#include "../src/sorting_basic.h"
#include "../src/sorting_advanced.h"
#include "../src/searching.h"
#include "../src/linked_list.h"
#include "../src/stack_queue.h"
#include "../src/bst.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void assertArrayEqual(const int actual[], const int expected[], int n) {
    for (int i = 0; i < n; i++) {
        assert(actual[i] == expected[i]);
    }
}

static void testLab1BasicSort(void) {
    const int expected[] = {1, 2, 5, 8, 9};
    int a1[] = {5, 2, 8, 1, 9};
    int a2[] = {5, 2, 8, 1, 9};
    int a3[] = {5, 2, 8, 1, 9};
    int a4[] = {5, 2, 8, 1, 9};

    SortStats st;
    selectionSort(a1, 5, &st);
    assertArrayEqual(a1, expected, 5);
    assert(st.swaps == 4);

    bubbleSortBasic(a2, 5, &st);
    assertArrayEqual(a2, expected, 5);

    bubbleSortOptimized(a3, 5, &st);
    assertArrayEqual(a3, expected, 5);

    /* Kiem tra best-case cua Bubble Sort cai tien: 0 swap, n-1 so sanh */
    int sorted[] = {1, 2, 3, 4, 5};
    bubbleSortOptimized(sorted, 5, &st);
    assert(st.swaps == 0);
    assert(st.comparisons == 4);

    insertionSort(a4, 5, false, &st);
    assertArrayEqual(a4, expected, 5);

    printf("[PASS] Lab 1: Selection, Bubble (co ban & cai tien), Insertion Sort\n");
}

static void testLab2QuickSort(void) {
    const int expected[] = {1, 2, 3, 4, 5, 6, 7, 8};
    int a1[] = {5, 3, 8, 1, 6, 2, 7, 4};
    int a2[] = {5, 3, 8, 1, 6, 2, 7, 4};
    int a3[] = {5, 3, 8, 1, 6, 2, 7, 4};
    long long s1 = 0, s2 = 0, s3 = 0;

    srand(42);
    quickSortLomuto(a1, 0, 7, &s1);
    quickSortHoare(a2, 0, 7, &s2);
    quickSortRandom(a3, 0, 7, &s3);

    assertArrayEqual(a1, expected, 8);
    assertArrayEqual(a2, expected, 8);
    assertArrayEqual(a3, expected, 8);
    assert(s2 < s1); /* Hoare thuong swap it hon Lomuto */

    /* Truong hop bien: mang toan phan tu giong nhau */
    int dup[] = {3, 3, 3, 3, 3};
    quickSortHoare(dup, 0, 4, NULL);
    assert(isSortedAscending(dup, 5));

    printf("[PASS] Lab 2: Quick Sort (Lomuto, Hoare, Random Pivot)\n");
}

static void testLab3MergeHeap(void) {
    const int expected[] = {1, 2, 3, 4, 5, 7};
    int a1[] = {4, 2, 7, 1, 5, 3};
    int a2[] = {4, 2, 7, 1, 5, 3};

    mergeSort(a1, 0, 5, 6, false);
    assertArrayEqual(a1, expected, 6);

    heapSort(a2, 6, false);
    assertArrayEqual(a2, expected, 6);

    printf("[PASS] Lab 3: Merge Sort & Heap Sort\n");
}

static void testLab4CountingSort(void) {
    const int in1[] = {4, 2, 2, 8, 3, 3, 1};
    const int exp1[] = {1, 2, 2, 3, 3, 4, 8};
    int out1[7] = {0};
    int out2[7] = {0};

    assert(countingSortSimple(in1, 7, out1, 8, false));
    assertArrayEqual(out1, exp1, 7);

    assert(countingSortStable(in1, 7, out2, 8));
    assertArrayEqual(out2, exp1, 7);

    /* Mo rong so am [-50, 50] */
    const int inNeg[] = {-12, 5, 0, -50, 23, 5, -12, 50};
    const int expNeg[] = {-50, -12, -12, 0, 5, 5, 23, 50};
    int outNeg[8] = {0};
    assert(countingSortWithOffset(inNeg, 8, outNeg, false));
    assertArrayEqual(outNeg, expNeg, 8);

    printf("[PASS] Lab 4: Counting Sort (Simple, Stable, Offset so am)\n");
}

static void testLab5Search(void) {
    const int a1[] = {34, 28, 27, 7, 19, 24, 29, 16};
    assert(linearSearch(a1, 8, 19) == 4);
    assert(linearSearch(a1, 8, 999) == -1);

    const int a2[] = {5, 3, 7, 3, 9, 3, 1};
    int res[7], count = 0;
    findAll(a2, 7, 3, res, &count);
    assert(count == 3);
    const int expIdx[] = {1, 3, 5};
    assertArrayEqual(res, expIdx, 3);

    const int a3[] = {7, 10, 15, 19, 23, 28, 32, 34, 42, 49, 52};
    assert(binarySearchIterative(a3, 11, 34) == 7);
    assert(binarySearchIterative(a3, 11, 20) == -1);
    assert(binarySearchRecursive(a3, 0, 10, 34) == 7);
    assert(binarySearchRecursive(a3, 0, 10, 20) == -1);

    SinhVien ds[2] = {{20100045, "Pham Minh Dung"}, {20100011, "Nguyen Van An"}};
    SinhVien *sv = timSinhVien(ds, 2, 20100045);
    assert(sv != NULL && strcmp(sv->hoten, "Pham Minh Dung") == 0);
    assert(timSinhVien(ds, 2, 99999999) == NULL);

    printf("[PASS] Lab 5: Linear Search, findAll, Binary Search, SinhVien*\n");
}

static void testLab6LinkedList(void) {
    ListNode *head = NULL;

    /* Bai 1 & 3: insertFront(2, 6, 7, 9) -> 9 7 6 2 -> deleteEnd x2 -> 9 7 */
    insertFront(&head, 2);
    insertFront(&head, 6);
    insertFront(&head, 7);
    insertFront(&head, 9);
    deleteEnd(&head);
    deleteEnd(&head);
    assert(head != NULL && head->data == 9);
    assert(head->next != NULL && head->next->data == 7);
    assert(head->next->next == NULL);

    /* Bai 4: deleteFront */
    deleteFront(&head);
    assert(head != NULL && head->data == 7 && head->next == NULL);
    freeList(&head);
    assert(head == NULL);

    /* Bai 5: deleteAfter */
    insertFront(&head, 8);
    insertFront(&head, 4);
    insertFront(&head, 1);
    insertFront(&head, 9); /* 9 -> 1 -> 4 -> 8 */
    deleteAfter(head, 8);  /* node cuoi -> khong doi */
    deleteAfter(head, 1);  /* xoa 4 -> 9 -> 1 -> 8 */
    assert(head->data == 9 && head->next->data == 1 && head->next->next->data == 8);
    assert(head->next->next->next == NULL);
    freeList(&head);

    /* Bai 6: insertAfter */
    insertEnd(&head, 2);
    insertEnd(&head, 6);
    insertAfter(&head, 7, 3); /* khong co 3 -> chen dau: 7 -> 2 -> 6 */
    insertAfter(&head, 9, 7); /* chen sau 7: 7 -> 9 -> 2 -> 6 */
    assert(head->data == 7 && head->next->data == 9 &&
           head->next->next->data == 2 && head->next->next->next->data == 6);
    freeList(&head);

    printf("[PASS] Lab 6: Singly Linked List (6 thao tac + freeList)\n");
}

static void testLab7StackQueue(void) {
    ArrayStack s;
    stackInit(&s);
    assert(stackIsEmpty(&s));
    assert(stackPush(&s, 10));
    assert(stackPush(&s, 20));
    int val = 0;
    assert(stackPop(&s, &val) && val == 20);
    assert(stackPop(&s, &val) && val == 10);
    assert(!stackPop(&s, &val));

    assert(isBalancedParentheses("{[(a+b)*c]+d}"));
    assert(isBalancedParentheses("([{}])"));
    assert(!isBalancedParentheses("((a+b]*c)"));
    assert(!isBalancedParentheses("((()"));
    assert(!isBalancedParentheses(")"));

    CircularQueue q;
    queueInit(&q);
    for (int i = 0; i < SQ_MAX; i++) {
        assert(enQueue(&q, i));
    }
    assert(queueIsFull(&q));
    assert(!enQueue(&q, 999));

    /* Kiem tra quay vong circular queue */
    assert(deQueue(&q, &val) && val == 0);
    assert(deQueue(&q, &val) && val == 1);
    assert(enQueue(&q, 1000));
    assert(enQueue(&q, 1001));
    assert(queueIsFull(&q));

    printf("[PASS] Lab 7: Stack (LIFO + kiem tra ngoac) & Circular Queue (FIFO)\n");
}

static void testLab8BST(void) {
    BSTNode *root = NULL;
    const int seq[] = {34, 47, 50, 11, 87, 85, 91, 71, 32};
    for (int i = 0; i < 9; i++) {
        root = bstInsert(root, seq[i]);
    }

    int inArr[16], cnt = 0;
    bstCollectInOrder(root, inArr, &cnt);
    const int expIn[] = {11, 32, 34, 47, 50, 71, 85, 87, 91};
    assert(cnt == 9);
    assertArrayEqual(inArr, expIn, 9);

    assert(bstSearch(root, 85) != NULL);
    assert(bstSearch(root, 34) != NULL);
    assert(bstSearch(root, 100) == NULL);

    /* Xoa nut la (32), nut 1 con (87), nut 2 con (47) */
    root = bstDelete(root, 32);
    root = bstDelete(root, 87);
    root = bstDelete(root, 47);

    cnt = 0;
    bstCollectInOrder(root, inArr, &cnt);
    const int expAfterDel[] = {11, 34, 50, 71, 85, 91};
    assert(cnt == 6);
    assertArrayEqual(inArr, expAfterDel, 6);

    bstFree(root);
    printf("[PASS] Lab 8: Binary Search Tree (Insert, InOrder, Search, Delete, Free)\n");
}

int main(void) {
    printf("=== CHAY BO KIEM THU TU DONG CTDL & GIAI THUAT (8 CHUYEN DE) ===\n");
    testLab1BasicSort();
    testLab2QuickSort();
    testLab3MergeHeap();
    testLab4CountingSort();
    testLab5Search();
    testLab6LinkedList();
    testLab7StackQueue();
    testLab8BST();
    printf("=== TAT CA CAC TEST DEU PASS 100%%! ===\n");
    return 0;
}
