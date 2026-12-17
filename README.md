# Tài Liệu & Mã Nguồn Thực Hành CTDL & Giải Thuật (A–Z)

Kho lưu trữ tổng hợp toàn bộ **8 bài thực hành Cấu Trúc Dữ Liệu & Giải Thuật** kèm **bộ mã nguồn C11 hoàn chỉnh (Modular)**, bộ kiểm thử tự động và trang web đọc/tìm kiếm trực tuyến (`index.html`, hỗ trợ GitHub Pages).

## Nội dung chính

1. **8 tài liệu thực hành (`.md`)**:
   - Tìm kiếm: `lab_search_algorithms.md`
   - Sắp xếp: `lab_selection_insert_bubble.md`, `lab_quicksort.md`, `lab_mergesort_heapsort.md`, `lab_countingsort.md`
   - Cấu trúc dữ liệu: `linked_list.md`, `stack_queue.md`, `tree_bst.md`
2. **Bộ mã nguồn C11 đầy đủ (`code/`)**:
   - Module tách biệt `.h/.c` cho cả 8 chuyên đề trong `code/src/`
   - Menu tương tác A–Z (`code/src/main.c`) hỗ trợ dữ liệu mẫu giáo trình và nhập tay
   - Bộ kiểm thử tự động (`code/tests/test_all.c`) — pass 100%
   - Script build: `code/build.ps1` (Windows) và `code/Makefile` (Linux/macOS/MinGW)
3. **Trang web tổng hợp (`index.html`)**:
   - Nhúng nguyên bản 8 file `.md` và toàn bộ 11 mục mã nguồn C11 kèm nút Copy & Tải file.
   - Đồng bộ lại tự động sau khi chỉnh sửa bằng: `python scripts/sync_html.py`
