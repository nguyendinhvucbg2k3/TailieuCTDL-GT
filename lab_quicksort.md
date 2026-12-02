# Buổi thực hành: Quick Sort

---

## Ý tưởng — Chia để trị

Ba thuật toán tuần trước — Selection, Bubble, Insertion — đều có một điểm chung: chúng xử lý mảng **tuần tự**, từng phần tử một, từ đầu đến cuối. Cách đó đơn giản nhưng chậm: O(n²).

Quick Sort nghĩ khác hẳn. Thay vì xử lý từng phần tử, nó hỏi: *"Nếu tôi có thể chia mảng thành hai nửa, một nửa chứa toàn số nhỏ và một nửa chứa toàn số lớn — thì tôi chỉ cần sắp xếp từng nửa đó, không cần quan tâm đến nửa kia nữa."*

Hãy tưởng tượng bạn đang tổ chức một buổi thi điền kinh cho 1000 sinh viên. Thay vì xếp hàng tất cả 1000 người từ thấp đến cao một lần — bạn chia thành hai nhóm trước: ai dưới 1m65 sang trái, ai từ 1m65 trở lên sang phải. Rồi trong từng nhóm, lại chia tiếp. Mỗi lần chia, bài toán nhỏ lại một nửa. Đó chính xác là tư duy của Quick Sort — **chia để trị** (divide and conquer).

Người được chọn làm "mốc" để chia hai nhóm gọi là **pivot**. Cách chọn pivot và cách chia mảng xung quanh pivot chính là điểm khác nhau giữa các biến thể của Quick Sort.

---

## Cấu trúc tổng quát

Quick Sort gồm hai phần tách biệt:

**Phần 1 — `partition`:** Chọn pivot, sắp xếp lại mảng sao cho mọi phần tử bên trái pivot đều nhỏ hơn hoặc bằng pivot, mọi phần tử bên phải đều lớn hơn hoặc bằng pivot. Trả về vị trí cuối cùng của pivot.

**Phần 2 — `quickSort`:** Gọi đệ quy để sắp xếp hai nửa trái và phải.

```
quickSort(Arr, low, high)
  if (low < high)
    pi = partition(Arr, low, high)
    quickSort(Arr, low, pi - 1)
    quickSort(Arr, pi + 1, high)
```

Điều kiện `low < high` là điều kiện dừng đệ quy — khi đoạn còn lại chỉ có 0 hoặc 1 phần tử, không cần làm gì nữa.

Có ba cách viết `partition` phổ biến, mỗi cách có ưu nhược điểm riêng. Chúng ta sẽ đi qua cả ba.

---

## Biến thể 1 — Lomuto Partition

### Ý tưởng

Lomuto là cách đơn giản nhất để hiểu. Chọn **phần tử cuối cùng** làm pivot. Dùng một con trỏ `i` để đánh dấu ranh giới — bên trái `i` là vùng đã xác nhận nhỏ hơn pivot, bên phải là vùng chưa xét.

Duyệt `j` từ trái qua phải: mỗi khi gặp phần tử nhỏ hơn pivot, đẩy nó vào vùng bên trái bằng cách tăng `i` rồi swap. Khi `j` đi hết, pivot đang ở cuối được đặt vào đúng vị trí của nó — ngay sau vùng "nhỏ hơn".

### Pseudocode (theo giáo trình)

```
lomutoPartition(Arr, low, high)
  pivot = Arr[high]
  i = low - 1
  for (j = low; j < high; j++)
    if (Arr[j] < pivot)
      i++
      swap(Arr[i], Arr[j])
  swap(Arr[i + 1], Arr[high])
  return i + 1
```

### Chạy tay từng bước — mảng `{3, 6, 8, 10, 1, 2, 1}`, low=0, high=6

`pivot = Arr[6] = 1`, `i = -1`.

```
j=0: Arr[0]=3 < 1? Không.
j=1: Arr[1]=6 < 1? Không.
j=2: Arr[2]=8 < 1? Không.
j=3: Arr[3]=10 < 1? Không.
j=4: Arr[4]=1 < 1? Không (bằng, không thỏa điều kiện <).
j=5: Arr[5]=2 < 1? Không.
```

Vòng for kết thúc, `i` vẫn là `-1`. Swap `Arr[i+1]=Arr[0]` với `Arr[high]=Arr[6]`:

```
Trước: [ 3 | 6 | 8 | 10 | 1 | 2 | 1 ]
Sau:   [ 1 | 6 | 8 | 10 | 1 | 2 | 3 ]
         ↑ pivot đã về đúng vị trí 0
```

Trả về `pi = 0`. Đệ quy: `quickSort(Arr, 0, -1)` — không làm gì; `quickSort(Arr, 1, 6)` — sắp xếp phần còn lại.

Hãy thử một ví dụ rõ hơn: mảng `{5, 3, 8, 1, 6}`, low=0, high=4.

`pivot = Arr[4] = 6`, `i = -1`.

```
j=0: Arr[0]=5 < 6? Có. i=0, swap(Arr[0], Arr[0]) → [5, 3, 8, 1, 6]
j=1: Arr[1]=3 < 6? Có. i=1, swap(Arr[1], Arr[1]) → [5, 3, 8, 1, 6]
j=2: Arr[2]=8 < 6? Không.
j=3: Arr[3]=1 < 6? Có. i=2, swap(Arr[2], Arr[3]) → [5, 3, 1, 8, 6]
```

Sau vòng for: `i=2`. Swap `Arr[3]` với `Arr[4]`:

```
Kết quả: [ 5 | 3 | 1 | 6 | 8 ]
                       ↑ pivot=6 đúng vị trí
```

Trả về `pi=3`. Bên trái `{5,3,1}` đều nhỏ hơn 6, bên phải `{8}` đều lớn hơn 6 — đúng.

### Nhận xét về Lomuto

`i` khởi tạo bằng `low - 1` vì ban đầu vùng "đã xác nhận nhỏ hơn pivot" còn trống — chưa có phần tử nào. Khi gặp phần tử đầu tiên thỏa mãn, `i` tăng lên `low` rồi mới swap.

Điểm yếu của Lomuto: nếu mảng có nhiều phần tử bằng nhau, hoặc pivot lựa chọn không tốt (luôn là phần tử lớn nhất hoặc nhỏ nhất), thì việc chia mảng sẽ rất lệch — một nửa rỗng, một nửa có n-1 phần tử. Khi đó Quick Sort thoái hóa thành O(n²).

### Code C — Quick Sort với Lomuto Partition

```c
#include <stdio.h>

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

int lomutoPartition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;

    for (int j = low; j < high; j++) {
        if (arr[j] < pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }

    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}

void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = lomutoPartition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

int main() {
    int arr[] = {5, 3, 8, 1, 6, 2, 7, 4};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Truoc khi sap xep: ");
    printArray(arr, n);

    quickSort(arr, 0, n - 1);

    printf("Sau khi sap xep:   ");
    printArray(arr, n);

    return 0;
}
```

---

## Biến thể 2 — Hoare Partition

### Ý tưởng

Hoare là cách partition **gốc** do Tony Hoare — người phát minh ra Quick Sort — đề xuất. Thay vì duyệt một chiều từ trái sang phải như Lomuto, Hoare dùng **hai con trỏ đi từ hai đầu vào giữa**.

Con trỏ `i` đi từ trái: tìm phần tử **lớn hơn hoặc bằng** pivot — cái này đang đứng sai chỗ, cần đẩy sang phải.

Con trỏ `u` đi từ phải: tìm phần tử **nhỏ hơn hoặc bằng** pivot — cái này đang đứng sai chỗ, cần đẩy sang trái.

Khi cả hai tìm được phần tử sai chỗ, swap chúng. Lặp lại cho đến khi hai con trỏ gặp nhau hoặc vượt qua nhau.

Pivot được chọn là **phần tử đầu tiên** (`Arr[low]`), và sau khi partition xong, pivot **không nhất thiết nằm đúng vị trí cuối cùng** của nó — đây là điểm khác biệt quan trọng so với Lomuto.

### Pseudocode (theo giáo trình)

```
hoarePartition(Arr, low, high)
  pivot = Arr[low]
  i = low - 1
  u = high + 1
  while (true)
    do
      i++
    while (Arr[i] < pivot)
    do
      u--
    while (Arr[u] > pivot)
    if (i >= u)
      return u
    swap(Arr[i], Arr[u])
```

Lưu ý: khi dùng Hoare, lời gọi đệ quy phải là `quickSort(Arr, low, pi)` và `quickSort(Arr, pi+1, high)` — **không phải** `pi-1` như Lomuto — vì `pi` là vị trí con trỏ dừng, không phải vị trí chính xác của pivot.

### Chạy tay từng bước — mảng `{5, 3, 8, 1, 6}`, low=0, high=4

`pivot = Arr[0] = 5`, `i = -1`, `u = 5`.

**Vòng lặp 1:**

- Do-while tăng `i`: i=0, Arr[0]=5 < 5? Không → dừng, i=0.
- Do-while giảm `u`: u=4, Arr[4]=6 > 5? Có, u=3. Arr[3]=1 > 5? Không → dừng, u=3.
- i=0 < u=3 → swap(Arr[0], Arr[3]):

```
[ 1 | 3 | 8 | 5 | 6 ]
```

**Vòng lặp 2:**

- Do-while tăng `i`: i=1, Arr[1]=3 < 5? Có, i=2. Arr[2]=8 < 5? Không → dừng, i=2.
- Do-while giảm `u`: u=2, Arr[2]=8 > 5? Có, u=1. Arr[1]=3 > 5? Không → dừng, u=1.
- i=2 >= u=1 → return u=1.

Kết quả sau partition: `[ 1 | 3 | 8 | 5 | 6 ]`, trả về `pi=1`.

Đệ quy: `quickSort(0, 1)` xử lý `{1, 3}`, `quickSort(2, 4)` xử lý `{8, 5, 6}`.

**Nhận xét:** Sau partition, Arr[0]=1 và Arr[1]=3 đều ≤ pivot=5; Arr[2]=8, Arr[3]=5, Arr[4]=6 đều ≥ pivot=5. Tính chất chia đúng, dù pivot=5 hiện đang ở vị trí 3 chứ không phải vị trí 1 (điểm chia).

### Tại sao `i` và `u` khởi tạo lệch ra ngoài mảng?

`i = low - 1` và `u = high + 1` — cả hai đều bắt đầu **ngoài biên mảng**. Lý do: vòng lặp là do-while, tức là tăng/giảm **trước** rồi mới kiểm tra. Nếu khởi tạo `i = low` thì lần đầu tiên sẽ bỏ qua `Arr[low]` mà không kiểm tra. Khởi tạo lệch ra ngoài để đảm bảo phần tử đầu tiên thực sự được xét.

### Code C — Quick Sort với Hoare Partition

```c
#include <stdio.h>

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

int hoarePartition(int arr[], int low, int high) {
    int pivot = arr[low];
    int i = low - 1;
    int u = high + 1;

    while (1) {
        do { i++; } while (arr[i] < pivot);
        do { u--; } while (arr[u] > pivot);

        if (i >= u)
            return u;

        swap(&arr[i], &arr[u]);
    }
}

void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = hoarePartition(arr, low, high);
        quickSort(arr, low, pi);       // Chú ý: pi, không phải pi-1
        quickSort(arr, pi + 1, high);
    }
}

void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

int main() {
    int arr[] = {5, 3, 8, 1, 6, 2, 7, 4};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Truoc khi sap xep: ");
    printArray(arr, n);

    quickSort(arr, 0, n - 1);

    printf("Sau khi sap xep:   ");
    printArray(arr, n);

    return 0;
}
```

---

## Biến thể 3 — Random Pivot (biến thể giáo trình)

### Ý tưởng

Đây là biến thể kết hợp ý tưởng của cả hai cách trên, với một cải tiến quan trọng: **chọn pivot ngẫu nhiên** trong đoạn `[L, H]` thay vì luôn chọn đầu hoặc cuối.

Tại sao? Vì điểm yếu chết người của Quick Sort là khi pivot luôn là phần tử lớn nhất hoặc nhỏ nhất — mảng chia lệch hoàn toàn, hiệu quả tụt xuống O(n²). Nếu chọn pivot ngẫu nhiên, xác suất gặp trường hợp xấu nhất giảm xuống gần như bằng không.

Đây là mindset của một senior dev: khi thuật toán có trường hợp xấu có thể xảy ra theo pattern cụ thể (ví dụ mảng đã gần sắp xếp, hoặc mảng ngược), thêm yếu tố ngẫu nhiên để phá vỡ pattern đó.

### Pseudocode (theo giáo trình)

```
QuickSort(Arr, L, H)
  if (L < H)
    k = Arr[random(L, H)]     // chọn pivot ngẫu nhiên
    i = L; j = H
    lặp lại
      while (A[i] < k) i++
      while (A[j] > k) j--
      if (i <= j)
        if (i < j) Swap(A[i], A[j])
        i++; j--
    khi (i < j)               // tức là: khi i >= j thì thoát vòng lặp ngoài
    QuickSort(L, j)
    QuickSort(i, H)
```

### Chạy tay từng bước — mảng `{5, 3, 8, 1, 6}`, L=0, H=4

Giả sử `random(0, 4)` trả về index 2, nên `k = Arr[2] = 8`.

`i = 0`, `j = 4`.

**Vòng lặp trong:**

- while A[i] < 8: A[0]=5 < 8 → i=1; A[1]=3 < 8 → i=2; A[2]=8 < 8? Không → dừng, i=2.
- while A[j] > 8: A[4]=6 > 8? Không → dừng ngay, j=4.
- i=2 <= j=4: i < j nên swap(A[2], A[4]) → `[5, 3, 6, 1, 8]`. Rồi i=3, j=3.

**Vòng lặp trong tiếp:**

- while A[i] < 8: A[3]=1 < 8 → i=4; A[4]=8 < 8? Không → dừng, i=4.
- while A[j] > 8: A[3]=1 > 8? Không → dừng, j=3.
- i=4 > j=3: không swap. i=5, j=2.

Kiểm tra điều kiện vòng ngoài: i=5 >= j=2 → thoát.

```
Mảng sau partition: [ 5 | 3 | 6 | 1 | 8 ]
```

Đệ quy: `QuickSort(0, 3)` xử lý `{5,3,6,1}`, `QuickSort(5, 4)` — L > H, không làm gì (8 đã đúng chỗ).

### Code C — Quick Sort với Random Pivot

```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void quickSort(int arr[], int L, int H) {
    if (L >= H) return;

    // Chọn pivot ngẫu nhiên trong đoạn [L, H]
    int randIndex = L + rand() % (H - L + 1);
    int k = arr[randIndex];

    int i = L, j = H;

    do {
        while (arr[i] < k) i++;
        while (arr[j] > k) j--;

        if (i <= j) {
            if (i < j) swap(&arr[i], &arr[j]);
            i++;
            j--;
        }
    } while (i <= j);

    quickSort(arr, L, j);
    quickSort(arr, i, H);
}

void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

int main() {
    srand(time(NULL)); // Khởi tạo seed ngẫu nhiên

    int arr[] = {5, 3, 8, 1, 6, 2, 7, 4};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Truoc khi sap xep: ");
    printArray(arr, n);

    quickSort(arr, 0, n - 1);

    printf("Sau khi sap xep:   ");
    printArray(arr, n);

    return 0;
}
```

---

## So sánh ba biến thể

| | Lomuto | Hoare | Random Pivot |
|---|---|---|---|
| Chọn pivot | Phần tử cuối | Phần tử đầu | Ngẫu nhiên |
| Số lần swap | Nhiều hơn | Ít hơn (~3 lần) | Phụ thuộc pivot |
| Pivot sau partition | Đúng vị trí cuối cùng | Không đảm bảo | Không đảm bảo |
| Lời gọi đệ quy | `(low, pi-1)` và `(pi+1, high)` | `(low, pi)` và `(pi+1, high)` | `(L, j)` và `(i, H)` |
| Trường hợp xấu | Mảng đã sắp xếp | Mảng đã sắp xếp | Rất hiếm xảy ra |

---

## Độ phức tạp và nhận xét thực tế

**Trường hợp tốt nhất và trung bình: O(n log n).** Mỗi lần partition chia mảng thành hai nửa gần bằng nhau, tạo ra log n tầng đệ quy, mỗi tầng tốn O(n) để duyệt.

**Trường hợp xấu nhất: O(n²).** Xảy ra khi pivot luôn là phần tử lớn nhất hoặc nhỏ nhất — mảng chia hoàn toàn lệch. Đây là lý do biến thể Random Pivot ra đời.

**Tại sao Quick Sort lại "quick"?** Về lý thuyết, Merge Sort cũng O(n log n) mọi trường hợp — nghe có vẻ tốt hơn. Nhưng trong thực tế, Quick Sort thường nhanh hơn vì nó sắp xếp **in-place** (không cần mảng phụ) và tận dụng tốt cache của CPU. Merge Sort cần thêm O(n) bộ nhớ phụ. Đây là lý do hầu hết thư viện chuẩn (`qsort` trong C, `Arrays.sort` trong Java với kiểu nguyên thủy) dùng Quick Sort hoặc biến thể của nó.

Quick Sort **không stable** — hai phần tử bằng nhau có thể bị đổi thứ tự trong quá trình partition.

---

## Bài tập — Quick Sort

### Bài tập 1: Lomuto Partition

**Đề bài:** Viết chương trình C sắp xếp mảng bằng Quick Sort Lomuto. Thêm biến đếm số lần swap, in ra sau khi sắp xếp xong.

**Bước 1 — Phân tích trước khi code**

Chạy tay partition trên mảng `{4, 2, 7, 1, 5}` với pivot = Arr[4] = 5:
- Theo dõi `i` và `j` từng bước. Có bao nhiêu lần swap xảy ra?
- Pivot cuối cùng nằm ở vị trí nào?

**Bước 2 — Liệt kê các bước cần làm**

1. Khai báo biến đếm swap toàn cục hoặc truyền qua tham số.
2. Mỗi lần gọi `swap()` trong `lomutoPartition`, tăng biến đếm.
3. In số lần swap sau khi `quickSort` hoàn tất.

**Bước 3 — Code và kiểm tra**

Test với: mảng ngẫu nhiên, mảng đã sắp xếp `{1,2,3,4,5}`, mảng ngược `{5,4,3,2,1}`. So sánh số lần swap giữa ba trường hợp — kết quả có bất ngờ không?

**Câu hỏi suy ngẫm:** Với mảng `{1,2,3,4,5}` đã sắp xếp sẵn, Lomuto chọn pivot là Arr[high] = 5 mỗi lượt. Mảng được chia như thế nào? Đây có phải trường hợp xấu không?

---

### Bài tập 2: So sánh Lomuto và Hoare

**Đề bài:** Viết hai hàm `lomutoPartition` và `hoarePartition` trong cùng một file. Chạy cả hai trên cùng một mảng đầu vào, đếm số lần swap của từng hàm và in ra để so sánh.

**Bước 1 — Phân tích trước khi code**

Với mảng `{5, 3, 8, 1, 6}`:
- Lomuto (pivot = Arr[4] = 6): chạy tay, đếm số lần swap.
- Hoare (pivot = Arr[0] = 5): chạy tay, đếm số lần swap.
- Dự đoán xem cái nào swap ít hơn trước khi chạy code.

**Bước 2 — Liệt kê các bước cần làm**

1. Copy mảng gốc thành hai bản để hai hàm chạy trên dữ liệu giống nhau.
2. Chạy quickSort Lomuto trên bản 1, đếm swap.
3. Chạy quickSort Hoare trên bản 2, đếm swap.
4. In kết quả và so sánh.

**Câu hỏi suy ngẫm:** Hoare thường swap ít hơn Lomuto khoảng 3 lần — bạn có thể giải thích tại sao nhìn vào cơ chế hoạt động của hai hàm không?

---

### Bài tập 3: Random Pivot

**Đề bài:** Viết Quick Sort với random pivot. Chạy 5 lần trên cùng một mảng `{5, 3, 8, 1, 6, 2, 7, 4}` và in ra số lần swap mỗi lần. Quan sát sự khác biệt.

**Câu hỏi mở rộng:** Trong thực tế, khi nào thì random pivot thực sự quan trọng? Nếu bạn biết chắc dữ liệu đầu vào luôn ngẫu nhiên, có cần dùng random pivot không?

---

## Câu hỏi ôn tập

1. Quick Sort có stable không? Đưa ra ví dụ cụ thể để chứng minh câu trả lời của bạn.

2. Tại sao với Hoare partition, lời gọi đệ quy là `quickSort(low, pi)` chứ không phải `quickSort(low, pi-1)` như Lomuto?

3. Nếu mảng đầu vào luôn đã được sắp xếp và bạn dùng Lomuto (pivot = phần tử cuối), độ phức tạp là bao nhiêu? Tại sao?

4. Đoạn code sau có lỗi không? Nếu có, lỗi ở đâu?

```c
void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = hoarePartition(arr, low, high);
        quickSort(arr, low, pi - 1);   // Dùng Hoare nhưng gọi đệ quy kiểu Lomuto
        quickSort(arr, pi + 1, high);
    }
}
```
