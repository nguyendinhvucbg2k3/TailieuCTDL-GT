# Tìm Kiếm (Search) — Lab Cấu Trúc Dữ Liệu & Giải Thuật

---

## Trước khi bắt đầu: Bạn đang làm gì khi "tìm kiếm"?

Hãy nghĩ đến lúc bạn tìm một người bạn trong danh bạ điện thoại.

Nếu danh bạ **không được sắp xếp** — tên lộn xộn, không theo thứ tự — bạn buộc phải lật từng trang một, từ đầu đến cuối. Mệt, nhưng không có cách nào khác.

Nếu danh bạ **được sắp xếp theo alphabet** — bạn mở ngay vào khoảng giữa, thấy chữ M, cần tìm chữ T thì lật về phía sau, rồi chia đôi tiếp. Vài bước là xong.

Đó chính xác là sự khác biệt giữa hai thuật toán bạn sắp học hôm nay: **tìm kiếm tuần tự** và **tìm kiếm nhị phân**.

---

## Phần 1: Tìm Kiếm Tuần Tự (Linear Search)

### Ý tưởng cốt lõi

Duyệt từng phần tử một từ đầu đến cuối mảng. Gặp đúng giá trị cần tìm thì dừng, trả về vị trí. Duyệt hết mà không thấy thì trả về -1 (quy ước "không tìm thấy").

Đơn giản đến mức không cần giải thích thêm — nhưng đừng coi thường nó. Trong thực tế, khi dữ liệu không có thứ tự, đây là lựa chọn duy nhất bạn có.

### Phân tích trước khi code

Trước khi gõ bất cứ dòng code nào, hãy tự hỏi:

- **Input là gì?** Mảng `arr[]` gồm `n` phần tử, giá trị cần tìm `x`
- **Output là gì?** Vị trí (chỉ số) của `x` trong mảng, hoặc `-1` nếu không tồn tại
- **Điều kiện dừng sớm?** Tìm thấy rồi thì không cần duyệt tiếp
- **Trường hợp đặc biệt?** Mảng rỗng (`n = 0`), `x` xuất hiện nhiều lần (trả về cái đầu tiên hay tất cả?)

### Các bước logic

1. Bắt đầu từ chỉ số `i = 0`
2. So sánh `arr[i]` với `x`
3. Nếu bằng → trả về `i`, dừng
4. Nếu khác → tăng `i` lên 1, quay lại bước 2
5. Nếu `i` vượt quá `n-1` mà chưa tìm thấy → trả về `-1`

### Code C (theo giáo trình)

```c
int search(int arr[], int n, int x) {
    for (int i = 0; i < n; i++)
        if (arr[i] == x)
            return i;
    return -1;
}
```

### Độ phức tạp: O(n)

Tình huống tệ nhất: `x` nằm ở cuối mảng, hoặc không tồn tại trong mảng — bạn phải duyệt qua tất cả `n` phần tử. Mảng có 1 triệu phần tử → tối đa 1 triệu lần so sánh.

---

## Phần 2: Tìm Kiếm Nhị Phân (Binary Search)

### Điều kiện tiên quyết — quan trọng!

Tìm kiếm nhị phân **chỉ hoạt động trên mảng đã được sắp xếp**.

Đây không phải chi tiết nhỏ — đây là điều kiện sống còn. Nếu mảng chưa được sắp xếp mà bạn áp dụng binary search, kết quả sẽ sai hoàn toàn, không có cảnh báo, không có lỗi runtime. Đó là loại bug nguy hiểm nhất: im lặng mà sai.

### Ý tưởng cốt lõi

Thay vì duyệt từng phần tử, mỗi lần bạn **loại bỏ một nửa không gian tìm kiếm**.

Hình dung bạn đang chơi trò đoán số: "Tôi nghĩ một số từ 1 đến 100, bạn đoán thử." Người chơi thông minh sẽ hỏi "50 không?" — nếu nhỏ hơn thì loại nửa dưới, nếu lớn hơn thì loại nửa trên. Chỉ cần tối đa 7 lần hỏi là tìm ra đáp án trong 100 số. Đó chính là binary search.

### Phân tích trước khi code

- **Input:** Mảng đã sắp xếp tăng dần `arr[]`, chỉ số trái `l`, chỉ số phải `r`, giá trị cần tìm `x`
- **Output:** Vị trí của `x`, hoặc `-1`
- **Biến trung gian cần thiết:** `mid = (l + r) / 2` — điểm giữa hiện tại
- **Điều kiện dừng:** Tìm thấy (`arr[mid] == x`), hoặc không gian tìm kiếm cạn kiệt (`l > r`)

### Các bước logic

1. Nếu `l > r` → không gian tìm kiếm rỗng, trả về `-1`
2. Tính `mid = (l + r) / 2`
3. Nếu `arr[mid] == x` → tìm thấy, trả về `mid`
4. Nếu `arr[mid] > x` → `x` nằm ở **nửa trái**, thu hẹp: `r = mid - 1`
5. Nếu `arr[mid] < x` → `x` nằm ở **nửa phải**, thu hẹp: `l = mid + 1`
6. Lặp lại từ bước 1

### Code C — phiên bản đệ quy (theo giáo trình)

```c
int binarySearchRecursive(int arr[], int l, int r, int x) {
    if (l <= r) {
        int mid = (l + r) / 2;
        if (arr[mid] == x)
            return mid;
        else if (arr[mid] > x)
            return binarySearchRecursive(arr, l, mid - 1, x);
        else
            return binarySearchRecursive(arr, mid + 1, r, x);
    }
    return -1;
}
```

### Code C — phiên bản vòng lặp (theo giáo trình)

```c
int binarySearchIterative(int arr[], int l, int r, int x) {
    while (l <= r) {
        int mid = (l + r) / 2;
        if (arr[mid] == x)
            return mid;
        else if (arr[mid] > x)
            r = mid - 1;
        else
            l = mid + 1;
    }
    return -1;
}
```

> **Ghi chú thực tế:** Hai phiên bản cho kết quả như nhau. Phiên bản vòng lặp thường được ưu tiên hơn trong thực tế vì không tốn stack memory cho các lời gọi đệ quy. Với mảng rất lớn, đệ quy có thể gây stack overflow — điều mà vòng lặp không bao giờ làm.

### Độ phức tạp: O(log n)

Mỗi bước loại đi một nửa. Mảng 1 triệu phần tử → tối đa **20 lần** so sánh. Không phải 1 triệu, không phải 1000 — chỉ 20.

log₂(1.000.000) ≈ 20

Đây là lý do tại sao binary search là một trong những thuật toán đáng học nhất trong cả sự nghiệp lập trình của bạn.

---

## Phần 3: So Sánh Hai Thuật Toán

| | Tìm kiếm tuần tự | Tìm kiếm nhị phân |
|---|---|---|
| **Yêu cầu dữ liệu** | Không cần sắp xếp | **Phải sắp xếp trước** |
| **Độ phức tạp** | O(n) | O(log n) |
| **m lần tìm kiếm** | O(m × n) | O(n log n + m × log n) |
| **Khi nào dùng** | Dữ liệu không có thứ tự, tìm ít lần | Dữ liệu có thứ tự, tìm nhiều lần |

**Tại sao binary search lại có O(n log n) khi tìm nhiều lần?**

Vì trước khi tìm kiếm nhị phân, bạn phải **sắp xếp mảng** — và chi phí sắp xếp là O(n log n). Chi phí này bạn chỉ trả một lần. Sau đó mỗi lần tìm chỉ tốn O(log n). Nếu bạn tìm đúng 1 lần thì không nhất thiết phải dùng binary search — chi phí sắp xếp còn đắt hơn linear search. Nhưng nếu tìm 1000 lần trên cùng một mảng, binary search thắng tuyệt đối.

---

## Phần 4: Bài Tập Thực Hành

> **Quy tắc bắt buộc:** Với mỗi bài, trước khi gõ code, hãy viết ra giấy hoặc comment trong file:
> 1. Input là gì, Output là gì
> 2. Các bước logic bạn sẽ làm
>
> Đây không phải thủ tục hình thức — đây là thói quen phân biệt người viết code và người giải quyết vấn đề.

---

### Bài 1: Tìm kiếm tuần tự cơ bản

**Đề bài:** Viết hàm `linearSearch(int arr[], int n, int x)` tìm và trả về **chỉ số đầu tiên** của `x` trong mảng. Nếu không tìm thấy trả về `-1`. Viết chương trình `main` để test với mảng `{34, 28, 27, 7, 19, 24, 29, 16}`, tìm giá trị `19`.

**Phân tích đề:**
- Input: mảng số nguyên chưa sắp xếp, kích thước n, giá trị x cần tìm
- Output: chỉ số (int), -1 nếu không có
- Lưu ý: "đầu tiên" — dừng ngay khi gặp lần xuất hiện đầu tiên

**Gợi ý các bước:**
1. Duyệt từ `i = 0` đến `i = n-1`
2. So sánh từng phần tử với `x`
3. Trả về `i` ngay khi tìm thấy
4. Nếu thoát vòng lặp mà chưa tìm thấy → trả về `-1`

---

### Bài 2: Tìm tất cả vị trí xuất hiện

**Đề bài:** Viết hàm `findAll(int arr[], int n, int x, int result[], int *count)` tìm **tất cả** vị trí mà `x` xuất hiện trong mảng. Lưu các vị trí tìm được vào mảng `result[]` và số lượng vào `*count`.

Test với mảng `{5, 3, 7, 3, 9, 3, 1}`, tìm giá trị `3`. Kết quả mong đợi: vị trí `{1, 3, 5}`, count = 3.

**Phân tích đề:**
- Bài này khác bài 1 ở điểm nào? → Không dừng sớm khi tìm thấy, phải duyệt **toàn bộ** mảng
- Output là mảng và một con số đếm → hàm cần truyền bằng con trỏ
- Tại sao dùng `int *count` thay vì `return`? → Vì `return` đã dùng để trả về mảng kết quả (hoặc ở đây ta truyền mảng sẵn vào)

**Gợi ý các bước:**
1. Khởi tạo `*count = 0`
2. Duyệt toàn bộ mảng từ đầu đến cuối (không `return` sớm)
3. Mỗi khi `arr[i] == x`: lưu `i` vào `result[*count]`, tăng `*count` lên 1
4. Kết thúc vòng lặp, hàm thoát — caller đọc kết quả từ `result[]` và `*count`

---

### Bài 3: Tìm kiếm nhị phân — phiên bản vòng lặp

**Đề bài:** Cho mảng đã sắp xếp `{7, 10, 15, 19, 23, 28, 32, 34, 42, 49, 52}`. Viết hàm `binarySearch(int arr[], int n, int x)` dùng vòng lặp để tìm vị trí của `x`. Test với `x = 34` và `x = 20`.

**Phân tích đề:**
- Mảng đã sắp xếp → binary search được phép dùng
- Input: mảng, kích thước n (thay vì l, r như giáo trình — lần này l=0, r=n-1 ban đầu)
- Output: vị trí hoặc -1
- Cần 3 biến: `l`, `r`, `mid`

**Gợi ý các bước:**
1. Khởi tạo `l = 0`, `r = n - 1`
2. Vòng lặp khi `l <= r`:
   - Tính `mid = (l + r) / 2`
   - Nếu `arr[mid] == x` → trả về `mid`
   - Nếu `arr[mid] > x` → `r = mid - 1`
   - Nếu `arr[mid] < x` → `l = mid + 1`
3. Thoát vòng lặp → trả về `-1`

**Câu hỏi tự kiểm tra:** Khi tìm `x = 34`, thuật toán đi qua những `mid` nào? (Trace tay trước khi chạy code.)

---

### Bài 4: Kết hợp — sắp xếp rồi tìm kiếm

**Đề bài:** Viết chương trình:
1. Nhập mảng n phần tử từ bàn phím
2. Sắp xếp mảng tăng dần bằng **bất kỳ thuật toán sắp xếp nào bạn đã học**
3. Nhập giá trị x cần tìm
4. Dùng binary search để tìm x
5. In ra kết quả và **giải thích** mảng sau khi sắp xếp trông như thế nào

**Phân tích đề:**
- Bài này mô phỏng đúng thực tế: dữ liệu đến lộn xộn, bạn phải xử lý trước khi tìm kiếm
- Cần viết ít nhất 3 hàm: `sort()`, `binarySearch()`, `main()`
- Lưu ý: sau khi sắp xếp, **chỉ số trong mảng đã thay đổi** — kết quả binary search trả về vị trí trong mảng đã sắp xếp, không phải vị trí gốc ban đầu. Đây có phải vấn đề không? Tùy bài toán.

---

### Bài 5 (Nâng cao): Tìm kiếm trên mảng cấu trúc

**Đề bài:** Khai báo struct `SinhVien` gồm `mssv` (int) và `hoten` (char[50]). Tạo mảng 5 sinh viên. Viết hàm tìm kiếm tuần tự tìm sinh viên theo `mssv`. Hàm trả về **con trỏ** đến sinh viên tìm được, hoặc `NULL` nếu không có.

```c
typedef struct {
    int mssv;
    char hoten[50];
} SinhVien;

SinhVien* timSinhVien(SinhVien arr[], int n, int mssv);
```

**Phân tích đề:**
- Không còn tìm số nguyên đơn thuần nữa — tìm trên dữ liệu thực tế
- Tại sao trả về `SinhVien*` thay vì `int`? → Trả về con trỏ để caller có thể **đọc và sửa** đối tượng tìm được, không chỉ biết vị trí
- Điều kiện so sánh lúc này là `arr[i].mssv == mssv`, không phải `arr[i] == x`
- `NULL` là giá trị con trỏ đặc biệt, nghĩa là "không trỏ vào đâu cả" — đây là cách C báo hiệu "không tìm thấy" khi trả về con trỏ

---

## Tóm lại — Những điều cần nhớ

**Về tìm kiếm tuần tự:**
Không cần điều kiện gì, dùng được trên mọi mảng. Chậm với mảng lớn, nhưng đơn giản và đáng tin.

**Về tìm kiếm nhị phân:**
Nhanh hơn không thể tưởng tượng với mảng lớn — nhưng đổi lại bạn phải trả chi phí sắp xếp trước. Nếu bạn tìm nhiều lần trên cùng một tập dữ liệu, chi phí sắp xếp một lần đó hoàn toàn xứng đáng.

**Về tư duy:**
Trước khi code, hãy biết rõ mình đang giải bài toán gì. Input là gì, output là gì, điều kiện đặc biệt nào cần xử lý. Người viết code nhanh không phải người giỏi — người **ít phải debug** mới là người giỏi.
