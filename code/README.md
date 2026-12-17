# Bộ Mã Nguồn Hoàn Chỉnh CTDL & Giải Thuật (C11 — Modular)

Dự án C chuẩn **C11** cài đặt đầy đủ từ A–Z toàn bộ **8 chuyên đề** và tất cả bài tập thực hành trong bộ tài liệu `TailieuCTDL-GT`.

## Cấu trúc thư mục

```text
code/
├── Makefile                  # Biên dịch với gcc/clang (Linux, macOS, MinGW/MSYS2)
├── build.ps1                 # Script PowerShell tự nhận diện gcc / clang / MSVC cl
├── src/
│   ├── utils.h / utils.c                 # Tiện ích mảng, hoán đổi, nhập xuất an toàn
│   ├── sorting_basic.h / .c              # Lab 1: Selection, Bubble (cơ bản & cải tiến), Insertion Sort
│   ├── sorting_advanced.h / .c           # Lab 2, 3, 4: QuickSort (Lomuto/Hoare/Random), MergeSort, HeapSort, CountingSort (Simple/Stable/Offset)
│   ├── searching.h / .c                  # Lab 5: Linear Search, findAll, Binary Search (vòng lặp/đệ quy), SinhVien*
│   ├── linked_list.h / .c                # Lab 6: 6 thao tác DSLK đơn + in ngược đệ quy + freeList
│   ├── stack_queue.h / .c                # Lab 7: Stack (LIFO + kiểm tra ngoặc) & Circular Queue (FIFO)
│   ├── bst.h / .c                        # Lab 8: BST (Insert, Pre/In/Post-order, Search, Delete 3 TH, Free)
│   └── main.c                            # Menu tương tác A–Z (dữ liệu mẫu giáo trình HOẶC nhập tay)
└── tests/
    └── test_all.c                        # Bộ Unit Test tự động kiểm chứng cả 8 chuyên đề
```

## Cách biên dịch & chạy

### Trên Windows (PowerShell)
```powershell
cd code
.\build.ps1            # Biên dịch cả app & test, đồng thời chạy toàn bộ unit test
.\build.ps1 -Target run # Chạy chương trình menu tương tác A-Z
.\build.ps1 -Target clean
```

### Với GCC / Make (MinGW, MSYS2, Linux, macOS)
```bash
cd code
make test   # Biên dịch và chạy toàn bộ unit test
make run    # Biên dịch và mở menu tương tác A-Z
make clean
```
