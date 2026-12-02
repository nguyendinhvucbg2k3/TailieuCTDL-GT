# Buổi thực hành: Merge Sort & Heap Sort

---

## Phần 1 — Merge Sort

### Ý tưởng

Merge Sort cũng dùng tư duy chia để trị như Quick Sort, nhưng theo hướng ngược lại.

Quick Sort chia trước — tìm pivot, đặt mọi thứ vào đúng phía, rồi đệ quy vào từng nửa. Phần khó là bước chia.

Merge Sort đơn giản hơn ở bước chia — cứ cắt đôi mảng ở giữa, không cần pivot, không cần điều kiện. Phần khó nằm ở bước **gộp lại**: làm sao gộp hai mảng đã sắp xếp thành một mảng sắp xếp.

Hình ảnh dễ nhớ nhất: bạn đang trộn hai xấp bài đã được sắp xếp thành một xấp. Không cần xáo bài rồi sắp lại từ đầu — chỉ cần so sánh lá bài trên cùng của mỗi xấp, lấy lá nhỏ hơn đặt xuống, lặp lại. Đó chính là thao tác `Merge`.

### Cấu trúc tổng quát

Merge Sort gồm hai phần:

**Phần 1 — `MergeSort`:** Chia đôi mảng, gọi đệ quy cho hai nửa, rồi gộp lại.

```
MergeSort(Arr, left, right)
  if (left < right)
    mid = (left + right) / 2
    MergeSort(Arr, left, mid)
    MergeSort(Arr, mid + 1, right)
    Merge(Arr, left, mid, right)
```

**Phần 2 — `Merge`:** Gộp hai đoạn `[left..mid]` và `[mid+1..right]` — cả hai đã được sắp xếp — thành một đoạn sắp xếp.

```
Merge(Arr, left, mid, right)
  i = left
  j = mid + 1
  v = left
  while (i <= mid && j <= right)
    if (Arr[i] <= Arr[j])
      C[v] = Arr[i]; i++
    else
      C[v] = Arr[j]; j++
    v++
  while (i <= mid)
    C[v] = Arr[i]; i++; v++
  while (j <= right)
    C[v] = Arr[j]; j++; v++
  // Sao chép C về Arr
```

### Chạy tay từng bước — mảng `{5, 3, 8, 1, 6}`

Đây là thuật toán đệ quy — cách dễ nhất để hiểu là vẽ cây đệ quy.

**Bước chia (đi xuống):**

```
[5, 3, 8, 1, 6]
        ↓ chia đôi
[5, 3]          [8, 1, 6]
   ↓ chia đôi       ↓ chia đôi
[5]   [3]       [8]   [1, 6]
                          ↓ chia đôi
                       [1]   [6]
```

Đến khi từng đoạn chỉ còn 1 phần tử — mảng 1 phần tử luôn được coi là đã sắp xếp. Đây là điều kiện dừng đệ quy.

**Bước gộp (đi lên):**

```
[5] và [3]  → Merge → [3, 5]
[1] và [6]  → Merge → [1, 6]
[8] và [1, 6] → Merge → [1, 6, 8]
[3, 5] và [1, 6, 8] → Merge → [1, 3, 5, 6, 8]
```

Hãy chạy tay chi tiết lần Merge cuối cùng: gộp `[3, 5]` và `[1, 6, 8]`.

```
i=0 (trỏ vào 3), j=0 (trỏ vào 1)
So sánh: 3 > 1 → lấy 1.  C=[1],          i=0, j=1
So sánh: 3 < 6 → lấy 3.  C=[1,3],        i=1, j=1
So sánh: 5 < 6 → lấy 5.  C=[1,3,5],      i=2, j=1 → i vượt mid, dừng while đầu
Còn lại bên phải: [6,8]  C=[1,3,5,6,8]
```

Kết quả: `[1, 3, 5, 6, 8]` — đúng.

**Nhận xét quan trọng:** Thao tác Merge luôn tốn O(n) thời gian và O(n) bộ nhớ phụ (mảng C). Đây là giá phải trả của Merge Sort — nó cần thêm bộ nhớ bằng kích thước mảng gốc, không thể sắp xếp in-place như Quick Sort.

### Code C

```c
#include <stdio.h>
#include <stdlib.h>

void merge(int arr[], int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    // Tạo mảng tạm
    int *L = (int *)malloc(n1 * sizeof(int));
    int *R = (int *)malloc(n2 * sizeof(int));

    for (int i = 0; i < n1; i++) L[i] = arr[left + i];
    for (int j = 0; j < n2; j++) R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;

    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {
            arr[k] = L[i];
            i++;
        } else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }

    while (i < n1) { arr[k] = L[i]; i++; k++; }
    while (j < n2) { arr[k] = R[j]; j++; k++; }

    free(L);
    free(R);
}

void mergeSort(int arr[], int left, int right) {
    if (left < right) {
        int mid = (left + right) / 2;
        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);
        merge(arr, left, mid, right);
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

    mergeSort(arr, 0, n - 1);

    printf("Sau khi sap xep:   ");
    printArray(arr, n);

    return 0;
}
```

### Tại sao dùng `malloc` thay vì mảng tĩnh?

Vì kích thước của mảng tạm L và R thay đổi theo từng lần gọi đệ quy — lúc thì cần 1 phần tử, lúc cần n/2 phần tử. `malloc` cấp phát đúng lượng bộ nhớ cần thiết mỗi lần, và `free` trả lại sau khi dùng xong. Đây là cách quản lý bộ nhớ đúng đắn.

### Độ phức tạp và nhận xét thực tế

Merge Sort luôn là **O(n log n)** — không quan trọng mảng đầu vào trông như thế nào. Đây là điểm mạnh lớn nhất: không có trường hợp xấu như Quick Sort.

Merge Sort **stable** — hai phần tử bằng nhau giữ nguyên thứ tự, vì trong bước Merge, khi bằng nhau (`L[i] <= R[j]`), ưu tiên lấy từ mảng trái (tức phần tử xuất hiện trước).

Điểm yếu: cần thêm **O(n) bộ nhớ**. Trong môi trường hạn chế bộ nhớ (embedded systems, vi điều khiển), đây là vấn đề nghiêm trọng.

Điểm mạnh ít biết: Merge Sort **phù hợp với dữ liệu phân tán** — khi dữ liệu không nằm gọn trong RAM mà trải ra nhiều ổ đĩa hoặc nhiều máy, Merge Sort là thuật toán tự nhiên nhất. Đây là lý do các hệ thống xử lý dữ liệu lớn (Hadoop, Spark) đều dựa trên tư duy Merge Sort.

---

### Bài tập — Merge Sort

**Đề bài:** Viết chương trình C sắp xếp mảng bằng Merge Sort. In ra trạng thái mảng sau mỗi lần gọi `merge` hoàn thành.

**Bước 1 — Phân tích trước khi code**

Vẽ cây đệ quy cho mảng `{4, 2, 7, 1, 5, 3}`:
- Có bao nhiêu lần chia? Bao nhiêu lần merge?
- Lần merge nào xảy ra đầu tiên? Lần nào xảy ra cuối cùng?

**Bước 2 — Liệt kê các bước cần làm**

1. Sau dòng `merge(arr, left, mid, right)` trong `mergeSort`, thêm lời gọi `printArray` để in trạng thái.
2. In thêm `left` và `right` để biết đang merge đoạn nào.

**Bước 3 — Code và kiểm tra**

Chạy với `{4, 2, 7, 1, 5, 3}` và đối chiếu output với cây đệ quy vẽ tay ở bước phân tích.

**Câu hỏi suy ngẫm:** Tại sao điều kiện trong `merge` là `L[i] <= R[j]` chứ không phải `L[i] < R[j]`? Điều gì xảy ra với tính stable nếu đổi thành `<`?

---

## Phần 2 — Heap Sort

### Ý tưởng — Selection Sort thông minh hơn

Nhớ lại Selection Sort: mỗi lượt, duyệt qua toàn bộ phần chưa sắp xếp để tìm phần tử lớn nhất, rồi đặt vào đúng vị trí. Tốn O(n) mỗi lượt, n lượt, tổng cộng O(n²).

Câu hỏi tự nhiên: *"Có cách nào tìm phần tử lớn nhất nhanh hơn O(n) không?"*

Có — dùng cấu trúc dữ liệu **Heap**. Heap là một cây nhị phân đặc biệt mà phần tử lớn nhất luôn nằm ở gốc (root). Tìm max chỉ tốn O(1) — nhìn vào gốc là xong. Và sau khi lấy max ra, khôi phục lại tính chất heap chỉ tốn O(log n) thay vì O(n).

Thay n lần O(n) bằng n lần O(log n) → tổng: O(n log n). Đó là Heap Sort.

### Cấu trúc Heap — mảng nhìn như cây

Điều kỳ diệu là heap không cần cấp phát cây thực sự — **một mảng bình thường có thể được nhìn như một cây nhị phân** thông qua công thức index:

- Node cha của node `i`: `parent(i) = (i - 1) / 2`
- Con trái của node `i`: `leftChild(i) = 2*i + 1`
- Con phải của node `i`: `rightChild(i) = 2*i + 2`

Ví dụ mảng `[34, 17, 66, 68, 25, 50, 71, 94]` tương ứng với cây:

```
           34 (index 0)
          /            \
      17 (1)          66 (2)
      /    \          /    \
  68 (3)  25 (4)  50 (5)  71 (6)
   /
94 (7)
```

Node 94 ở index 7: parent = (7-1)/2 = 3, tức là node 68. Con trái của node 17 (index 1): 2*1+1 = 3, tức là node 68. Kiểm tra lại trên cây — đúng.

**Max-Heap** là heap mà mỗi node cha đều lớn hơn hoặc bằng hai con. Tức là phần tử lớn nhất luôn ở index 0. Mảng trên chưa là max-heap vì 94 (index 7) lớn hơn cha nó là 68 (index 3).

### PushDown — Khôi phục tính chất heap từ trên xuống

Sau khi lấy phần tử lớn nhất ra khỏi gốc (để đặt về cuối mảng), cần khôi phục lại tính chất max-heap. Làm thế nào? Đặt phần tử cuối cùng lên gốc, rồi "đẩy nó xuống" đúng vị trí.

Hình ảnh: như một ông giám đốc bị sa thải, một nhân viên tạm thời ngồi vào ghế giám đốc. Nhưng vì năng lực không đủ, anh ta cứ bị "đẩy xuống" — ai giỏi hơn thì lên, anh ta xuống chỗ người đó — cho đến khi tìm được vị trí phù hợp.

```
PushDown(Arr, root, max_i)
  i = root
  while (2*i + 1 <= max_i)       // còn ít nhất con trái
    tmp = 2*i + 1                 // giả sử con trái lớn hơn
    if (2*i + 2 <= max_i && Arr[tmp] < Arr[2*i + 2])
      tmp = 2*i + 2               // thực ra con phải mới lớn hơn
    if (Arr[i] < Arr[tmp])
      swap(Arr[i], Arr[tmp])
      i = tmp                     // tiếp tục đẩy xuống
    else
      break                       // đã đúng vị trí, dừng
```

### Chạy tay PushDown — ví dụ từ slide

Mảng `[34, 94, 66, 25, 50, 71, 68, 17]`, gọi `PushDown(root=0, max_i=7)`.

```
Cây ban đầu:
           34 (0)
          /       \
      94 (1)     66 (2)
      /    \     /    \
  25 (3) 50 (4) 71 (5) 68 (6)
   /
17 (7)
```

**Bước 1:** i=0. Con trái: index 1 = 94. Con phải: index 2 = 66. Max của hai con: 94 (index 1). Arr[0]=34 < 94 → swap(Arr[0], Arr[1]). i=1.

```
[94, 34, 66, 25, 50, 71, 68, 17]
```

**Bước 2:** i=1. Con trái: index 3 = 25. Con phải: index 4 = 50. Max của hai con: 50 (index 4). Arr[1]=34 < 50 → swap(Arr[1], Arr[4]). i=4.

```
[94, 50, 66, 25, 34, 71, 68, 17]
```

**Bước 3:** i=4. Con trái: index 9 = 2*4+1 = 9 > max_i=7 → không còn con. Dừng.

Kết quả:
```
           94 (0)  ← max-heap, phần tử lớn nhất ở gốc
          /       \
      50 (1)     66 (2)
      /    \     /    \
  25 (3) 34 (4) 71 (5) 68 (6)
   /
17 (7)
```

### Heap Sort — toàn bộ quá trình

Heap Sort gồm hai giai đoạn:

**Giai đoạn 1 — Xây dựng max-heap:** Duyệt từ node cha cuối cùng (`par = (n-2)/2`) lên đến gốc, gọi `PushDown` cho từng node. Tốn O(n log n) — thực ra có thể chứng minh là O(n), nhưng ở mức này O(n log n) là đủ để hiểu.

**Giai đoạn 2 — Sắp xếp:** Lặp n-1 lần:
- Swap gốc (phần tử lớn nhất) với phần tử cuối mảng chưa sắp xếp.
- Thu hẹp heap lại một phần tử (phần tử vừa swap về cuối đã đúng vị trí).
- Gọi `PushDown` để khôi phục max-heap.

```
HeapSort(Arr, n)
  par = (n - 2) / 2
  for (i = par; i >= 0; i--)      // Giai đoạn 1: xây heap
    PushDown(Arr, i, n - 1)
  for (i = n - 1; i > 0; i--)    // Giai đoạn 2: sắp xếp
    swap(Arr[0], Arr[i])
    PushDown(Arr, 0, i - 1)
```

### Chạy tay từng bước — mảng `{5, 3, 8, 1, 6}`

**Giai đoạn 1: Xây max-heap**

```
Mảng ban đầu: [5, 3, 8, 1, 6]
Cây:
        5 (0)
       /     \
    3 (1)   8 (2)
    /  \
 1 (3) 6 (4)
```

`par = (5-2)/2 = 1`. Gọi PushDown từ i=1 xuống i=0.

**PushDown(i=1, max_i=4):** Node 3 có con trái=1 (index 3) và con phải=6 (index 4). Max con = 6. Arr[1]=3 < 6 → swap. i=4, không còn con. Dừng.

```
[5, 6, 8, 1, 3]
```

**PushDown(i=0, max_i=4):** Node 5 có con trái=6 (index 1) và con phải=8 (index 2). Max con = 8. Arr[0]=5 < 8 → swap. i=2. Con trái của 2: index 5 > max_i=4. Dừng.

```
[8, 6, 5, 1, 3]  ← Max-heap xây xong, 8 ở gốc
```

**Giai đoạn 2: Sắp xếp**

**i=4:** swap(Arr[0], Arr[4]) → `[3, 6, 5, 1, 8]`. PushDown(root=0, max_i=3):
- Node 3: con trái=6 (index 1), con phải=5 (index 2). Max=6. Swap. i=1.
- Node 6 (mới ở index 1): con trái=1 (index 3), con phải index 4 > max_i=3. Max con=1. Arr[1]=6 > 1. Dừng.

```
[6, 3, 5, 1, | 8]
                ✓
```

**i=3:** swap(Arr[0], Arr[3]) → `[1, 3, 5, 6, | 8]`. PushDown(root=0, max_i=2):
- Node 1: con trái=3 (index 1), con phải=5 (index 2). Max=5. Swap. i=2.
- Node 5 (mới ở index 2): con trái index 5 > max_i=2. Dừng.

```
[5, 3, 1, | 6, 8]
            ✓  ✓
```

**i=2:** swap(Arr[0], Arr[2]) → `[1, 3, 5, | 6, 8]`. PushDown(root=0, max_i=1):
- Node 1: con trái=3 (index 1), con phải index 2 > max_i=1. Max con=3. Swap. i=1. Không còn con. Dừng.

```
[3, 1, | 5, 6, 8]
         ✓  ✓  ✓
```

**i=1:** swap(Arr[0], Arr[1]) → `[1, 3, | 5, 6, 8]`. PushDown(root=0, max_i=0): không còn con. Dừng.

```
[1, 3, 5, 6, 8]  ← Xong!
```

### Code C

```c
#include <stdio.h>

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void pushDown(int arr[], int root, int max_i) {
    int i = root;

    while (2 * i + 1 <= max_i) {
        int tmp = 2 * i + 1; // Giả sử con trái lớn hơn

        // Nếu con phải tồn tại và lớn hơn con trái
        if (2 * i + 2 <= max_i && arr[tmp] < arr[2 * i + 2])
            tmp = 2 * i + 2;

        if (arr[i] < arr[tmp]) {
            swap(&arr[i], &arr[tmp]);
            i = tmp;
        } else {
            break;
        }
    }
}

void heapSort(int arr[], int n) {
    // Giai đoạn 1: Xây max-heap
    int par = (n - 2) / 2;
    for (int i = par; i >= 0; i--)
        pushDown(arr, i, n - 1);

    // Giai đoạn 2: Sắp xếp
    for (int i = n - 1; i > 0; i--) {
        swap(&arr[0], &arr[i]);
        pushDown(arr, 0, i - 1);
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

    heapSort(arr, n);

    printf("Sau khi sap xep:   ");
    printArray(arr, n);

    return 0;
}
```

### Giải thích các điểm quan trọng trong code

**Tại sao `par = (n-2)/2`?**

Node cha cuối cùng trong mảng n phần tử (index 0 đến n-1) có index là `(n-2)/2`. Tại sao? Phần tử cuối cùng của mảng là index `n-1`. Con trái của node `i` là `2i+1`. Vậy nếu `2i+1 = n-1`, thì `i = (n-2)/2`. Các node từ `(n-2)/2 + 1` đến `n-1` đều là node lá, không có con — không cần PushDown.

**Tại sao PushDown thay vì PushUp?**

PushUp (đẩy từ dưới lên) dùng khi thêm một phần tử mới vào heap — phần tử mới ở dưới đáy, có thể lớn hơn cha nó nên cần đẩy lên. PushDown (đẩy từ trên xuống) dùng khi phần tử ở một vị trí có thể nhỏ hơn con nó — cần đẩy xuống. Trong giai đoạn 2 của Heap Sort, ta đặt phần tử cuối (thường nhỏ) lên gốc, nên cần PushDown.

**Tại sao vòng giai đoạn 2 chạy `i` từ `n-1` xuống `1`, không phải `0`?**

Khi `i=1`, sau swap thì Arr[0] và Arr[1] đã được sắp xếp đúng — 2 phần tử cuối cùng tự khắc đúng cả hai. Không cần lượt `i=0`.

### Độ phức tạp và nhận xét thực tế

**Giai đoạn 1 (xây heap):** O(n) — có thể chứng minh chặt chẽ, nhưng trực giác là: các node gần lá rất nhiều nhưng PushDown ít bước; các node gần gốc ít nhưng PushDown nhiều bước — tổng cộng cân bằng thành O(n).

**Giai đoạn 2 (sắp xếp):** n-1 lần swap + n-1 lần PushDown O(log n) = O(n log n).

**Tổng: O(n log n)** — và quan trọng hơn, **không có trường hợp xấu**. Khác với Quick Sort có thể tụt xuống O(n²), Heap Sort luôn ổn định ở O(n log n).

Heap Sort **không stable** — quá trình swap trong PushDown có thể đảo thứ tự các phần tử bằng nhau.

Heap Sort **không cần bộ nhớ phụ** — sắp xếp in-place, khác Merge Sort cần O(n).

Trong thực tế, Heap Sort ít được dùng trực tiếp hơn Quick Sort vì cache performance kém hơn (truy cập bộ nhớ theo pattern nhảy cóc không liên tục). Nhưng cấu trúc heap được dùng rất nhiều dưới dạng **priority queue** — hàng đợi ưu tiên, xuất hiện trong Dijkstra, A*, hệ thống xử lý sự kiện, scheduler của hệ điều hành.

---

### Bài tập — Heap Sort

**Đề bài:** Viết chương trình C sắp xếp mảng bằng Heap Sort. In ra trạng thái mảng sau mỗi lần PushDown trong giai đoạn 2 (giai đoạn sắp xếp), để quan sát quá trình phần tử lớn nhất dần được đưa về cuối.

**Bước 1 — Phân tích trước khi code**

Với mảng `{4, 10, 3, 5, 1}`:

- Vẽ cây tương ứng. Node cha cuối cùng ở index nào?
- Chạy tay giai đoạn 1: xây max-heap. Trạng thái mảng sau khi xong?
- Giai đoạn 2, lượt i=4: swap gốc với Arr[4], rồi PushDown. Kết quả?

**Bước 2 — Liệt kê các bước cần làm**

1. Sau lời gọi `pushDown(arr, 0, i-1)` trong vòng lặp giai đoạn 2, thêm `printArray`.
2. In tiêu đề rõ ràng: `"Sau buoc i=%d: "` trước mỗi lần in.

**Bước 3 — Code và kiểm tra**

Đối chiếu output với kết quả chạy tay.

**Câu hỏi suy ngẫm:** Heap Sort và Selection Sort đều lấy phần tử lớn nhất rồi đưa về cuối mảng mỗi lượt. Điểm khác nhau duy nhất là cách tìm phần tử lớn nhất. Bạn có thể mô tả sự khác biệt đó bằng một câu không?

---

## So sánh Quick Sort, Merge Sort, Heap Sort

| | Quick Sort | Merge Sort | Heap Sort |
|---|---|---|---|
| Tư duy | Chia quanh pivot | Chia đôi rồi gộp | Heap + Selection |
| Best case | O(n log n) | O(n log n) | O(n log n) |
| Worst case | O(n²) | O(n log n) | O(n log n) |
| Bộ nhớ phụ | O(log n) stack | O(n) | O(1) |
| Stable | Không | Có | Không |
| Thực tế | Nhanh nhất trung bình | Dữ liệu lớn, phân tán | Priority queue |

---

## Câu hỏi ôn tập

1. Merge Sort cần O(n) bộ nhớ phụ — tại sao? Bộ nhớ đó dùng để làm gì trong quá trình Merge?

2. Trong PushDown, tại sao phải tìm con **lớn hơn** trong hai con rồi mới so sánh với cha, thay vì so sánh cha với từng con một?

3. Với mảng `[94, 68, 71, 25, 50, 66, 34, 17]` — đây có phải max-heap không? Kiểm tra bằng công thức index.

4. Heap Sort giai đoạn 1 gọi PushDown từ `par` xuống đến 0 — tức là từ dưới lên. Tại sao không gọi từ gốc xuống node lá?
