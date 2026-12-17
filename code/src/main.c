#include "utils.h"
#include "sorting_basic.h"
#include "sorting_advanced.h"
#include "searching.h"
#include "linked_list.h"
#include "stack_queue.h"
#include "bst.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* ==================== DEMO LAB 1: SAP XEP CO BAN ==================== */
static void runLab1BasicSort(void) {
    printf("\n================ LAB 1: SELECTION, BUBBLE, INSERTION SORT ================\n");
    printf("  1. Bai tap 1: Selection Sort (in mang truoc/sau + thong ke)\n");
    printf("  2. Bai tap 2: Bubble Sort cai tien (dem so lan swap & so sanh ban co ban)\n");
    printf("  3. Bai tap 3: Insertion Sort (in trang thai mang sau moi buoc i)\n");
    printf("  0. Quay lai\n");

    int sub = readInt("Chon bai tap (0-3): ");
    if (sub == 0) return;

    if (sub == 1) {
        const int sample[] = {5, 2, 8, 1, 9};
        int n = 0;
        int *arr = chooseOrInputArray(sample, 5, &n);
        if (!arr) return;

        SortStats stats;
        printf("\nTruoc khi sap xep: ");
        printArray(arr, n);
        selectionSort(arr, n, &stats);
        printf("Sau Selection Sort: ");
        printArray(arr, n);
        printf("Thong ke: %lld so sanh, %lld lan swap.\n", stats.comparisons, stats.swaps);
        free(arr);
    } else if (sub == 2) {
        const int sample[] = {5, 3, 8, 1, 6};
        int n = 0;
        int *arr1 = chooseOrInputArray(sample, 5, &n);
        if (!arr1) return;
        int *arr2 = (int *)malloc((size_t)n * sizeof(int));
        if (!arr2) { free(arr1); return; }
        copyArray(arr1, arr2, n);

        SortStats stOpt, stBasic;
        printf("\nTruoc khi sap xep: ");
        printArray(arr1, n);

        bubbleSortOptimized(arr1, n, &stOpt);
        bubbleSortBasic(arr2, n, &stBasic);

        printf("Sau Bubble Sort:   ");
        printArray(arr1, n);
        printf("  - Phien ban cai tien (swapped): %lld so sanh, %lld lan swap\n",
               stOpt.comparisons, stOpt.swaps);
        printf("  - Phien ban co ban:             %lld so sanh, %lld lan swap\n",
               stBasic.comparisons, stBasic.swaps);

        free(arr1);
        free(arr2);
    } else if (sub == 3) {
        const int sample[] = {6, 5, 3, 1, 8};
        int n = 0;
        int *arr = chooseOrInputArray(sample, 5, &n);
        if (!arr) return;

        SortStats stats;
        printf("\nTruoc khi sap xep: ");
        printArray(arr, n);
        printf("Qua trinh Insertion Sort:\n");
        insertionSort(arr, n, true, &stats);
        printf("Sau Insertion Sort: ");
        printArray(arr, n);
        printf("Thong ke: %lld so sanh, %lld lan dich chuyen.\n", stats.comparisons, stats.swaps);
        free(arr);
    }
}

/* ==================== DEMO LAB 2: QUICK SORT ==================== */
static void runLab2QuickSort(void) {
    printf("\n================ LAB 2: QUICK SORT ================\n");
    printf("  1. Bai tap 1: Quick Sort Lomuto (dem so lan swap)\n");
    printf("  2. Bai tap 2: So sanh so lan swap giua Lomuto va Hoare\n");
    printf("  3. Bai tap 3: Random Pivot (chay 5 lan tren cung mang, in so swap)\n");
    printf("  0. Quay lai\n");

    int sub = readInt("Chon bai tap (0-3): ");
    if (sub == 0) return;

    if (sub == 1) {
        const int sample[] = {4, 2, 7, 1, 5};
        int n = 0;
        int *arr = chooseOrInputArray(sample, 5, &n);
        if (!arr) return;

        long long swaps = 0;
        printf("\nTruoc khi sap xep: ");
        printArray(arr, n);
        quickSortLomuto(arr, 0, n - 1, &swaps);
        printf("Sau Quick Sort (Lomuto): ");
        printArray(arr, n);
        printf("Tong so lan swap: %lld\n", swaps);
        free(arr);
    } else if (sub == 2) {
        const int sample[] = {5, 3, 8, 1, 6, 2, 7, 4};
        int n = 0;
        int *a1 = chooseOrInputArray(sample, 8, &n);
        if (!a1) return;
        int *a2 = (int *)malloc((size_t)n * sizeof(int));
        if (!a2) { free(a1); return; }
        copyArray(a1, a2, n);

        long long swapsLomuto = 0, swapsHoare = 0;
        printf("\nMang ban dau: ");
        printArray(a1, n);

        quickSortLomuto(a1, 0, n - 1, &swapsLomuto);
        quickSortHoare(a2, 0, n - 1, &swapsHoare);

        printf("Ket qua Lomuto: ");
        printArray(a1, n);
        printf("  -> So lan swap (Lomuto): %lld\n", swapsLomuto);
        printf("Ket qua Hoare:  ");
        printArray(a2, n);
        printf("  -> So lan swap (Hoare):  %lld\n", swapsHoare);

        free(a1);
        free(a2);
    } else if (sub == 3) {
        const int sample[] = {5, 3, 8, 1, 6, 2, 7, 4};
        int n = 0;
        int *orig = chooseOrInputArray(sample, 8, &n);
        if (!orig) return;
        int *work = (int *)malloc((size_t)n * sizeof(int));
        if (!work) { free(orig); return; }

        printf("\nChay Random Pivot Quick Sort 5 lan tren mang: ");
        printArray(orig, n);
        for (int run = 1; run <= 5; run++) {
            copyArray(orig, work, n);
            long long swaps = 0;
            quickSortRandom(work, 0, n - 1, &swaps);
            printf("  Lan %d -> swap = %lld | Ket qua: ", run, swaps);
            printArray(work, n);
        }

        free(orig);
        free(work);
    }
}

/* ==================== DEMO LAB 3: MERGE SORT & HEAP SORT ==================== */
static void runLab3MergeHeap(void) {
    printf("\n================ LAB 3: MERGE SORT & HEAP SORT ================\n");
    printf("  1. Bai tap Merge Sort (in trang thai sau moi lan merge)\n");
    printf("  2. Bai tap Heap Sort (in trang thai sau moi buoc pushDown giai doan 2)\n");
    printf("  0. Quay lai\n");

    int sub = readInt("Chon bai tap (0-2): ");
    if (sub == 0) return;

    if (sub == 1) {
        const int sample[] = {4, 2, 7, 1, 5, 3};
        int n = 0;
        int *arr = chooseOrInputArray(sample, 6, &n);
        if (!arr) return;

        printf("\nTruoc khi sap xep: ");
        printArray(arr, n);
        printf("Qua trinh Merge Sort:\n");
        mergeSort(arr, 0, n - 1, n, true);
        printf("Sau Merge Sort:    ");
        printArray(arr, n);
        free(arr);
    } else if (sub == 2) {
        const int sample[] = {4, 10, 3, 5, 1};
        int n = 0;
        int *arr = chooseOrInputArray(sample, 5, &n);
        if (!arr) return;

        printf("\nTruoc khi sap xep: ");
        printArray(arr, n);
        printf("Qua trinh Heap Sort:\n");
        heapSort(arr, n, true);
        printf("Sau Heap Sort:     ");
        printArray(arr, n);
        free(arr);
    }
}

/* ==================== DEMO LAB 4: COUNTING SORT ==================== */
static void runLab4CountingSort(void) {
    printf("\n================ LAB 4: COUNTING SORT ================\n");
    printf("  1. Bai tap 1: Diem thi [0..100] (bien the don gian + thong ke tan suat)\n");
    printf("  2. Bien the nang cao: Stable Counting Sort\n");
    printf("  3. Bai tap 2 & Mo rong: Ho tro ca so am [-50..50] bang ky thuat offset\n");
    printf("  0. Quay lai\n");

    int sub = readInt("Chon bai tap (0-3): ");
    if (sub == 0) return;

    if (sub == 1) {
        const int sample[] = {85, 70, 85, 90, 70, 100, 85};
        int n = 0;
        int *arr = chooseOrInputArray(sample, 7, &n);
        if (!arr) return;
        int *out = (int *)malloc((size_t)n * sizeof(int));
        if (!out) { free(arr); return; }

        int maxVal = 100;
        for (int i = 0; i < n; i++) {
            if (arr[i] > maxVal) maxVal = arr[i];
        }

        printf("\nTruoc khi sap xep: ");
        printArray(arr, n);
        if (countingSortSimple(arr, n, out, maxVal, true)) {
            printf("Sau Counting Sort: ");
            printArray(out, n);
        } else {
            printf("  [!] Mang chua so am. Hay chon muc 3 (Counting Sort co offset)!\n");
        }
        free(arr);
        free(out);
    } else if (sub == 2) {
        const int sample[] = {4, 2, 2, 8, 3, 3, 1};
        int n = 0;
        int *arr = chooseOrInputArray(sample, 7, &n);
        if (!arr) return;
        int *out = (int *)malloc((size_t)n * sizeof(int));
        if (!out) { free(arr); return; }

        int maxVal = 0;
        for (int i = 0; i < n; i++) {
            if (arr[i] > maxVal) maxVal = arr[i];
        }

        printf("\nTruoc khi sap xep: ");
        printArray(arr, n);
        if (countingSortStable(arr, n, out, maxVal)) {
            printf("Sau Stable Counting Sort: ");
            printArray(out, n);
        } else {
            printf("  [!] Stable Counting Sort co ban chi ho tro so nguyen khong am.\n");
        }
        free(arr);
        free(out);
    } else if (sub == 3) {
        const int sample[] = {-12, 5, 0, -50, 23, 5, -12, 50, -3};
        int n = 0;
        int *arr = chooseOrInputArray(sample, 9, &n);
        if (!arr) return;
        int *out = (int *)malloc((size_t)n * sizeof(int));
        if (!out) { free(arr); return; }

        printf("\nTruoc khi sap xep: ");
        printArray(arr, n);
        if (countingSortWithOffset(arr, n, out, true)) {
            printf("Sau Counting Sort (offset): ");
            printArray(out, n);
        } else {
            printf("  [!] Khoang gia tri qua lon cho Counting Sort!\n");
        }
        free(arr);
        free(out);
    }
}

/* ==================== DEMO LAB 5: TIM KIEM ==================== */
static void runLab5Search(void) {
    printf("\n================ LAB 5: THUAT TOAN TIM KIEM ================\n");
    printf("  1. Bai 1: Tim kiem tuan tu (Linear Search)\n");
    printf("  2. Bai 2: Tim tat ca vi tri xuat hien (findAll)\n");
    printf("  3. Bai 3: Tim kiem nhi phan (Vong lap & De quy)\n");
    printf("  4. Bai 4: Ket hop Sap xep (Merge Sort) roi Tim kiem nhi phan\n");
    printf("  5. Bai 5 (Nang cao): Tim SinhVien theo MSSV (tra ve con tro)\n");
    printf("  0. Quay lai\n");

    int sub = readInt("Chon bai tap (0-5): ");
    if (sub == 0) return;

    if (sub == 1) {
        const int sample[] = {34, 28, 27, 7, 19, 24, 29, 16};
        int n = 0;
        int *arr = chooseOrInputArray(sample, 8, &n);
        if (!arr) return;

        int x = readInt("Nhap gia tri x can tim (goi y: 19): ");
        int idx = linearSearch(arr, n, x);
        if (idx != -1) {
            printf("Tim thay %d tai chi so dau tien: %d\n", x, idx);
        } else {
            printf("Khong tim thay %d trong mang.\n", x);
        }
        free(arr);
    } else if (sub == 2) {
        const int sample[] = {5, 3, 7, 3, 9, 3, 1};
        int n = 0;
        int *arr = chooseOrInputArray(sample, 7, &n);
        if (!arr) return;
        int *result = (int *)malloc((size_t)n * sizeof(int));
        if (!result) { free(arr); return; }

        int x = readInt("Nhap gia tri x can tim tat ca vi tri (goi y: 3): ");
        int count = 0;
        findAll(arr, n, x, result, &count);
        if (count > 0) {
            printf("Tim thay %d tai %d vi tri: ", x, count);
            printArray(result, count);
        } else {
            printf("Khong tim thay %d trong mang.\n", x);
        }
        free(arr);
        free(result);
    } else if (sub == 3) {
        const int sample[] = {7, 10, 15, 19, 23, 28, 32, 34, 42, 49, 52};
        int n = 0;
        int *arr = chooseOrInputArray(sample, 11, &n);
        if (!arr) return;

        if (!isSortedAscending(arr, n)) {
            printf("  [!] Canh bao: Mang chua sap xep tang dan! Tu dong sap xep truoc khi Binary Search.\n");
            mergeSort(arr, 0, n - 1, n, false);
            printf("  Mang sau khi sap xep: ");
            printArray(arr, n);
        }

        int x = readInt("Nhap gia tri x can tim (goi y: 34 hoac 20): ");
        int idxIter = binarySearchIterative(arr, n, x);
        int idxRec = binarySearchRecursive(arr, 0, n - 1, x);
        printf("  - Binary Search (vong lap): %d\n", idxIter);
        printf("  - Binary Search (de quy):   %d\n", idxRec);
        free(arr);
    } else if (sub == 4) {
        const int sample[] = {42, 15, 7, 34, 10, 52, 23};
        int n = 0;
        int *arr = chooseOrInputArray(sample, 7, &n);
        if (!arr) return;

        printf("Mang ban dau:      ");
        printArray(arr, n);
        mergeSort(arr, 0, n - 1, n, false);
        printf("Mang sau sap xep:  ");
        printArray(arr, n);

        int x = readInt("Nhap gia tri x can tim: ");
        int idx = binarySearchIterative(arr, n, x);
        if (idx != -1) {
            printf("Tim thay %d tai chi so %d trong mang DA SAP XEP.\n", x, idx);
        } else {
            printf("Khong tim thay %d.\n", x);
        }
        free(arr);
    } else if (sub == 5) {
        SinhVien ds[5] = {
            {20100011, "Nguyen Van An"},
            {20100022, "Tran Thi Binh"},
            {20100033, "Le Hoang Cuong"},
            {20100045, "Pham Minh Dung"},
            {20100059, "Vo Ngoc Em"}
        };
        printf("\nDanh sach 5 sinh vien mau:\n");
        for (int i = 0; i < 5; i++) {
            printf("  [%d] MSSV: %d - Ho ten: %s\n", i, ds[i].mssv, ds[i].hoten);
        }
        int mssv = readInt("Nhap MSSV can tim (goi y: 20100045): ");
        SinhVien *found = timSinhVien(ds, 5, mssv);
        if (found != NULL) {
            printf("Tim thay sinh vien: MSSV = %d, Ho ten = %s\n", found->mssv, found->hoten);
        } else {
            printf("Khong tim thay sinh vien co MSSV = %d (NULL).\n", mssv);
        }
    }
}

/* ==================== DEMO LAB 6: LINKED LIST ==================== */
static void runLab6LinkedList(void) {
    ListNode *head = NULL;
    int choice = -1;

    while (choice != 0) {
        printf("\n================ LAB 6: DANH SACH LIEN KET DON ================\n");
        printf("Danh sach hien tai: ");
        printList(head);
        printf("  1. Chay nhanh kich ban mau (du 6 bai trong giao trinh)\n");
        printf("  2. Them vao dau (insertFront)\n");
        printf("  3. Them vao cuoi (insertEnd)\n");
        printf("  4. Them a vao sau node co gia tri b (insertAfter)\n");
        printf("  5. Xoa o dau (deleteFront)\n");
        printf("  6. Xoa o cuoi (deleteEnd)\n");
        printf("  7. Xoa node lien sau node co gia tri b (deleteAfter)\n");
        printf("  8. In danh sach nguoc bang de quy (printListReverse)\n");
        printf("  9. Xoa sach danh sach (freeList)\n");
        printf("  0. Quay lai\n");

        choice = readInt("Chon thao tac (0-9): ");
        switch (choice) {
            case 1: {
                freeList(&head);
                printf("\n-- Kich ban 1 (Bai 1 & 3): Them dau 2, 6, 7, 9 -> Xoa cuoi 2 lan --\n");
                int vals[] = {2, 6, 7, 9};
                for (int i = 0; i < 4; i++) insertFront(&head, vals[i]);
                printf("  Sau them dau:     "); printList(head);
                deleteEnd(&head);
                deleteEnd(&head);
                printf("  Sau xoa cuoi x2:  "); printList(head);

                printf("\n-- Kich ban 2 (Bai 5): Them dau 8, 4, 1, 9 -> Xoa sau 8 (bo qua) & sau 1 --\n");
                freeList(&head);
                int v5[] = {8, 4, 1, 9};
                for (int i = 0; i < 4; i++) insertFront(&head, v5[i]);
                printf("  Ban dau:          "); printList(head);
                deleteAfter(head, 8);
                deleteAfter(head, 1);
                printf("  Sau deleteAfter:  "); printList(head);

                printf("\n-- Kich ban 3 (Bai 6): List [2->6], chen 7 sau 3 (khong thay->dau), chen 9 sau 7 --\n");
                freeList(&head);
                insertEnd(&head, 2);
                insertEnd(&head, 6);
                insertAfter(&head, 7, 3);
                insertAfter(&head, 9, 7);
                printf("  Ket qua:          "); printList(head);
                printf("  In nguoc de quy:  "); printListReverse(head);
                break;
            }
            case 2:
                insertFront(&head, readInt("Nhap gia tri can them dau: "));
                break;
            case 3:
                insertEnd(&head, readInt("Nhap gia tri can them cuoi: "));
                break;
            case 4: {
                int a = readInt("Nhap gia tri moi a: ");
                int b = readInt("Nhap gia tri node dung truoc b: ");
                insertAfter(&head, a, b);
                break;
            }
            case 5:
                deleteFront(&head);
                break;
            case 6:
                deleteEnd(&head);
                break;
            case 7:
                deleteAfter(head, readInt("Nhap gia tri node b (se xoa node lien sau b): "));
                break;
            case 8:
                printf("Danh sach in nguoc: ");
                printListReverse(head);
                break;
            case 9:
                freeList(&head);
                printf("Da giai phong toan bo danh sach.\n");
                break;
            default:
                break;
        }
    }

    freeList(&head);
}

/* ==================== DEMO LAB 7: STACK & QUEUE ==================== */
static void runLab7StackQueue(void) {
    ArrayStack s;
    CircularQueue q;
    stackInit(&s);
    queueInit(&q);

    int choice = -1;
    while (choice != 0) {
        printf("\n================ LAB 7: STACK & CIRCULAR QUEUE ================\n");
        stackPrint(&s);
        queuePrint(&q);
        printf("  1. Stack: Push\n");
        printf("  2. Stack: Pop\n");
        printf("  3. Ung dung Stack: Kiem tra bieu thuc dau ngoac (), [], {}\n");
        printf("  4. Queue: Enqueue\n");
        printf("  5. Queue: Dequeue\n");
        printf("  6. Chay demo mau Stack & Queue + Kiem tra ngoac\n");
        printf("  0. Quay lai\n");

        choice = readInt("Chon thao tac (0-6): ");
        switch (choice) {
            case 1: {
                int val = readInt("Nhap gia tri Push vao Stack: ");
                if (!stackPush(&s, val)) printf("  [!] Stack full!\n");
                break;
            }
            case 2: {
                int out = 0;
                if (stackPop(&s, &out)) printf("  Pop duoc: %d\n", out);
                else printf("  [!] Stack empty!\n");
                break;
            }
            case 3: {
                char expr[256];
                printf("Nhap bieu thuc can kiem tra (VD: {[(a+b)*c]+d}): ");
                if (fgets(expr, sizeof(expr), stdin) != NULL) {
                    expr[strcspn(expr, "\r\n")] = '\0';
                    printf("  Bieu thuc \"%s\" -> %s\n",
                           expr, isBalancedParentheses(expr) ? "HOP LE" : "KHONG HOP LE");
                }
                break;
            }
            case 4: {
                int val = readInt("Nhap gia tri Enqueue vao Queue: ");
                if (!enQueue(&q, val)) printf("  [!] Queue full!\n");
                break;
            }
            case 5: {
                int out = 0;
                if (deQueue(&q, &out)) printf("  Dequeue duoc: %d\n", out);
                else printf("  [!] Queue empty!\n");
                break;
            }
            case 6: {
                printf("\n-- Demo Kiem tra ngoac --\n");
                const char *tests[] = {
                    "{[(a+b)*c]+d}",
                    "((a+b]*c)",
                    "([{}])",
                    "((()"
                };
                for (int i = 0; i < 4; i++) {
                    printf("  %-18s -> %s\n", tests[i],
                           isBalancedParentheses(tests[i]) ? "HOP LE" : "KHONG HOP LE");
                }
                printf("\n-- Demo Circular Queue (Enqueue 10, 20, 30 -> Dequeue 1 -> Enqueue 40) --\n");
                queueInit(&q);
                enQueue(&q, 10); enQueue(&q, 20); enQueue(&q, 30);
                int served = 0;
                deQueue(&q, &served);
                printf("  Da phuc vu (Dequeue): %d\n", served);
                enQueue(&q, 40);
                queuePrint(&q);
                break;
            }
            default:
                break;
        }
    }
}

/* ==================== DEMO LAB 8: CAY NHI PHAN TIM KIEM (BST) ==================== */
static void runLab8BST(void) {
    BSTNode *root = NULL;
    int choice = -1;

    while (choice != 0) {
        printf("\n================ LAB 8: CAY NHI PHAN TIM KIEM (BST) ================\n");
        printf("Duyet In-order hien tai: ");
        if (root == NULL) printf("(cay rong)");
        else bstInOrder(root);
        printf("\n");
        printf("  1. Chay tron bo 5 bai tap giao trinh (34, 47, 50, 11, 87, 85, 91, 71, 32)\n");
        printf("  2. Chen nut moi (bstInsert)\n");
        printf("  3. Duyet cay (Pre-order, In-order, Post-order)\n");
        printf("  4. Tim kiem nut (bstSearch)\n");
        printf("  5. Xoa nut (bstDelete)\n");
        printf("  6. Giai phong toan bo cay (bstFree)\n");
        printf("  0. Quay lai\n");

        choice = readInt("Chon thao tac (0-6): ");
        switch (choice) {
            case 1: {
                bstFree(root);
                root = NULL;
                const int seq[] = {34, 47, 50, 11, 87, 85, 91, 71, 32};
                int n = (int)(sizeof(seq) / sizeof(seq[0]));
                for (int i = 0; i < n; i++) {
                    root = bstInsert(root, seq[i]);
                }
                printf("\n[Bai 1-3] Da xay dung BST tu day mau:\n");
                printf("  Pre-order:  "); bstPreOrder(root);  printf("\n");
                printf("  In-order:   "); bstInOrder(root);   printf("\n");
                printf("  Post-order: "); bstPostOrder(root); printf("\n");

                printf("\n[Bai 4] Tim kiem 85, 100, 34:\n");
                int queries[] = {85, 100, 34};
                for (int i = 0; i < 3; i++) {
                    BSTNode *res = bstSearch(root, queries[i]);
                    printf("  Tim %d -> %s\n", queries[i], res ? "TIM THAY" : "KHONG THAY");
                }

                printf("\n[Bai 5] Xoa lan luot 32 (la), 87 (1 con), 47 (2 con):\n");
                int dels[] = {32, 87, 47};
                for (int i = 0; i < 3; i++) {
                    root = bstDelete(root, dels[i]);
                    printf("  Sau xoa %d -> In-order: ", dels[i]);
                    bstInOrder(root);
                    printf("\n");
                }
                break;
            }
            case 2:
                root = bstInsert(root, readInt("Nhap gia tri can chen vao BST: "));
                break;
            case 3:
                printf("  Pre-order:  "); bstPreOrder(root);  printf("\n");
                printf("  In-order:   "); bstInOrder(root);   printf("\n");
                printf("  Post-order: "); bstPostOrder(root); printf("\n");
                break;
            case 4: {
                int key = readInt("Nhap gia tri can tim: ");
                BSTNode *res = bstSearch(root, key);
                if (res) printf("  Tim thay nut co gia tri %d!\n", res->data);
                else printf("  Khong tim thay %d trong BST.\n", key);
                break;
            }
            case 5: {
                int key = readInt("Nhap gia tri nut can xoa: ");
                root = bstDelete(root, key);
                printf("  Da thuc hien xoa %d.\n", key);
                break;
            }
            case 6:
                bstFree(root);
                root = NULL;
                printf("  Da giai phong toan bo cay BST.\n");
                break;
            default:
                break;
        }
    }

    bstFree(root);
}

/* ==================== CHUONG TRINH CHINH ==================== */
int main(void) {
    srand((unsigned int)time(NULL));

    int choice = -1;
    while (choice != 0) {
        printf("\n================================================================\n");
        printf("     CHUONG TRINH TONG HOP CTDL & GIAI THUAT (TU A DEN Z)       \n");
        printf("================================================================\n");
        printf("  1. Lab 1: Sap xep co ban (Selection, Bubble, Insertion Sort)\n");
        printf("  2. Lab 2: Quick Sort (Lomuto, Hoare, Random Pivot)\n");
        printf("  3. Lab 3: Merge Sort & Heap Sort\n");
        printf("  4. Lab 4: Counting Sort (Don gian, Stable, Mo rong so am)\n");
        printf("  5. Lab 5: Tim kiem (Linear, findAll, Binary, SinhVien*)\n");
        printf("  6. Lab 6: Danh sach lien ket don (6 thao tac + in nguoc)\n");
        printf("  7. Lab 7: Stack (LIFO + ngoac) & Circular Queue (FIFO)\n");
        printf("  8. Lab 8: Cay nhi phan tim kiem (BST: Insert, Duyet, Search, Delete)\n");
        printf("  0. Thoat chuong trinh\n");
        printf("----------------------------------------------------------------\n");

        choice = readInt("Chon chuyen de (0-8): ");
        switch (choice) {
            case 1: runLab1BasicSort();   break;
            case 2: runLab2QuickSort();   break;
            case 3: runLab3MergeHeap();   break;
            case 4: runLab4CountingSort(); break;
            case 5: runLab5Search();      break;
            case 6: runLab6LinkedList();  break;
            case 7: runLab7StackQueue();  break;
            case 8: runLab8BST();         break;
            case 0: printf("Tam biet!\n"); break;
            default: printf("  [!] Lua chon khong hop le.\n"); break;
        }
    }

    return 0;
}
