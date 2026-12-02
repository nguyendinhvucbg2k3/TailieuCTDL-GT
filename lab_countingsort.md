# Buổi thực hành: Counting Sort

---

## Ý tưởng — Phá vỡ luật chơi

Tất cả các thuật toán đã học — Selection, Bubble, Insertion, Quick, Merge, Heap — đều làm cùng một thứ: **so sánh hai phần tử với nhau** rồi quyết định cái nào đứng trước. Đây là cách tự nhiên nhất để sắp xếp, và người ta đã chứng minh toán học rằng bất kỳ thuật toán nào dựa trên so sánh đều bị giới hạn ở O(n log n) — không thể nhanh hơn.

Counting Sort **không so sánh gì cả**. Thay vào đó, nó hỏi: *"Nếu tôi biết trước các phần tử chỉ nằm trong khoảng từ 0 đến k, tôi có thể đếm xem mỗi giá trị xuất hiện bao nhiêu lần, rồi tái tạo lại mảng đã sắp xếp mà không cần so sánh không?"*

Câu trả lời là có — và kết quả là **O(n + k)**, nhanh hơn O(n log n) khi k nhỏ.

Hình ảnh dễ nhớ: hãy nghĩ đến việc kiểm phiếu bầu cử. Thay vì xếp hàng 1000 phiếu theo tên ứng viên từ A đến Z, ban kiểm phiếu chia sẵn 26 ô (một ô cho mỗi chữ cái), rồi bỏ từng phiếu vào ô tương ứng. Cuối cùng đọc từng ô từ trái sang phải — xong. Không một lần so sánh nào cả. Đó là Counting Sort.

---

## Biến thể đơn giản — Đếm rồi in lại

### Pseudocode (theo giáo trình)

```
countingSort(input, k)
  for (i = 0; i < length(input); i++)
    count[input[i]]++            // Đếm số lần xuất hiện
  index = 0
  for (i = 0; i <= k; i++)
    for (j = 0; j < count[i]; j++)
      output[index] = i          // In lại theo số đã đếm
      index++
  return output
```

### Chạy tay từng bước — mảng `{4, 2, 2, 8, 3, 3, 1}`, k=8

**Bước 1 — Đếm:**

Duyệt từng phần tử, tăng ô tương ứng trong mảng count:

```
Duyệt 4 → count[4]++
Duyệt 2 → count[2]++
Duyệt 2 → count[2]++
Duyệt 8 → count[8]++
Duyệt 3 → count[3]++
Duyệt 3 → count[3]++
Duyệt 1 → count[1]++

Kết quả mảng count (index 0 đến 8):
index: 0  1  2  3  4  5  6  7  8
count: 0  1  2  2  1  0  0  0  1
```

**Bước 2 — Tái tạo:**

Duyệt count từ i=0 đến i=8. Với mỗi i, in ra `count[i]` lần giá trị i:

```
i=0: count[0]=0 → không in gì
i=1: count[1]=1 → in: 1
i=2: count[2]=2 → in: 2 2
i=3: count[3]=2 → in: 3 3
i=4: count[4]=1 → in: 4
i=5 đến i=7: count=0 → không in gì
i=8: count[8]=1 → in: 8

Output: [1, 2, 2, 3, 3, 4, 8]  ← Đúng!
```

**Nhận xét:** Không một lần so sánh nào giữa các phần tử với nhau. Toàn bộ logic là đếm và tái tạo.

### Code C — Biến thể đơn giản

```c
#include <stdio.h>
#include <string.h>

#define MAX_K 100001

void countingSort(int input[], int n, int output[], int k) {
    int count[MAX_K];
    memset(count, 0, sizeof(count));  // Khởi tạo toàn bộ count = 0

    // Bước 1: Đếm
    for (int i = 0; i < n; i++)
        count[input[i]]++;

    // Bước 2: Tái tạo
    int index = 0;
    for (int i = 0; i <= k; i++)
        for (int j = 0; j < count[i]; j++)
            output[index++] = i;
}

void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

int main() {
    int input[] = {4, 2, 2, 8, 3, 3, 1};
    int n = sizeof(input) / sizeof(input[0]);
    int output[7];
    int k = 8; // Giá trị lớn nhất trong mảng

    printf("Truoc khi sap xep: ");
    printArray(input, n);

    countingSort(input, n, output, k);

    printf("Sau khi sap xep:   ");
    printArray(output, n);

    return 0;
}
```

### Tại sao dùng `memset` thay vì vòng for?

`memset(count, 0, sizeof(count))` là cách chuẩn trong C để khởi tạo toàn bộ mảng về 0, nhanh hơn vòng for vì hệ điều hành có thể dùng lệnh tối ưu ở mức phần cứng. Chỉ dùng được khi khởi tạo về 0 hoặc -1 (do cách biểu diễn nhị phân).

---

## Biến thể nâng cao — Stable Counting Sort

Biến thể đơn giản có một điểm yếu: nó **mất thông tin về đối tượng gốc**. Nghĩa là nó chỉ sắp xếp được số nguyên thuần túy — nếu mỗi phần tử là một object phức tạp (ví dụ sinh viên với mã số, tên, điểm), biến thể đơn giản không dùng được vì khi tái tạo, nó chỉ in lại giá trị, không biết object nào tương ứng.

Biến thể nâng cao giải quyết điều này bằng cách **tích lũy count** rồi đặt từng phần tử vào đúng vị trí trong mảng output.

### Pseudocode (theo giáo trình)

```
countingSort(A, k)
  for (i = 0; i < length(A); i++)
    C[A[i]]++                        // Bước 1: Đếm

  for (i = 1; i <= k; i++)
    C[i] = C[i] + C[i-1]            // Bước 2: Tích lũy

  for (i = length(A) - 1; i >= 0; i--)
    j = A[i]
    B[C[j]] = j                      // Bước 3: Đặt vào đúng vị trí
    C[j]--
  return B
```

### Ý nghĩa của bước tích lũy

Sau bước đếm, `C[i]` cho biết có bao nhiêu phần tử có giá trị bằng `i`. Sau bước tích lũy, `C[i]` cho biết có bao nhiêu phần tử có giá trị **nhỏ hơn hoặc bằng `i`** — tức là phần tử có giá trị `i` cuối cùng nên nằm ở **vị trí `C[i]`** trong mảng đã sắp xếp (tính từ 1).

Bước 3 duyệt **từ phải sang trái** để đảm bảo tính stable: nếu hai phần tử có cùng giá trị, phần tử nào xuất hiện sau trong mảng gốc sẽ được đặt vào trước — và khi duyệt từ phải sang trái, phần tử sau được xử lý trước, được đặt vào vị trí `C[j]`, rồi giảm `C[j]` đi 1 để phần tử trước (cùng giá trị) sẽ vào vị trí liền trước. Thứ tự tương đối được giữ nguyên.

### Chạy tay từng bước — mảng `{4, 2, 2, 8, 3, 3, 1}`, k=8

**Bước 1 — Đếm (giống biến thể đơn giản):**

```
index: 0  1  2  3  4  5  6  7  8
C:     0  1  2  2  1  0  0  0  1
```

**Bước 2 — Tích lũy:**

```
C[1] = C[1] + C[0] = 1 + 0 = 1
C[2] = C[2] + C[1] = 2 + 1 = 3
C[3] = C[3] + C[2] = 2 + 3 = 5
C[4] = C[4] + C[3] = 1 + 5 = 6
C[5] = C[5] + C[4] = 0 + 6 = 6
C[6] = 6, C[7] = 6
C[8] = C[8] + C[7] = 1 + 6 = 7

index: 0  1  2  3  4  5  6  7  8
C:     0  1  3  5  6  6  6  6  7
```

Đọc ý nghĩa: C[4]=6 nghĩa là có 6 phần tử ≤ 4, tức phần tử 4 nên nằm ở vị trí thứ 6 (index 5 nếu tính từ 0).

**Bước 3 — Đặt vào vị trí, duyệt từ phải sang trái:**

Mảng B được tạo với index bắt đầu từ 1 trong pseudocode, ở đây tôi dùng index bắt đầu từ 0 để khớp C:

```
i=6: j=A[6]=1. B[C[1]-1]=B[0]=1. C[1]=0.   B=[1,_,_,_,_,_,_]
i=5: j=A[5]=3. B[C[3]-1]=B[4]=3. C[3]=4.   B=[1,_,_,_,3,_,_]
i=4: j=A[4]=3. B[C[3]-1]=B[3]=3. C[3]=3.   B=[1,_,_,3,3,_,_]
i=3: j=A[3]=8. B[C[8]-1]=B[6]=8. C[8]=6.   B=[1,_,_,3,3,_,8]
i=2: j=A[2]=2. B[C[2]-1]=B[2]=2. C[2]=2.   B=[1,_,2,3,3,_,8]
i=1: j=A[1]=2. B[C[2]-1]=B[1]=2. C[2]=1.   B=[1,2,2,3,3,_,8]
i=0: j=A[0]=4. B[C[4]-1]=B[5]=4. C[4]=5.   B=[1,2,2,3,3,4,8]
```

Kết quả: `[1, 2, 2, 3, 3, 4, 8]` — đúng và stable.

### Code C — Biến thể nâng cao

```c
#include <stdio.h>
#include <string.h>

#define MAX_K 100001

void countingSortStable(int A[], int n, int B[], int k) {
    int C[MAX_K];
    memset(C, 0, sizeof(C));

    // Bước 1: Đếm
    for (int i = 0; i < n; i++)
        C[A[i]]++;

    // Bước 2: Tích lũy
    for (int i = 1; i <= k; i++)
        C[i] = C[i] + C[i - 1];

    // Bước 3: Đặt vào đúng vị trí, duyệt từ phải sang trái
    for (int i = n - 1; i >= 0; i--) {
        int j = A[i];
        B[C[j] - 1] = j;  // -1 vì index mảng bắt đầu từ 0
        C[j]--;
    }
}

void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

int main() {
    int A[] = {4, 2, 2, 8, 3, 3, 1};
    int n = sizeof(A) / sizeof(A[0]);
    int B[7];
    int k = 8;

    printf("Truoc khi sap xep: ");
    printArray(A, n);

    countingSortStable(A, n, B, k);

    printf("Sau khi sap xep:   ");
    printArray(B, n);

    return 0;
}
```

---

## Độ phức tạp và nhận xét thực tế

**O(n + k)** — trong đó n là số phần tử và k là khoảng giá trị (max - min). Khi k nhỏ hoặc xấp xỉ n, đây là thuật toán nhanh nhất có thể.

Cụ thể: nếu bạn sắp xếp 10⁶ điểm thi (mỗi điểm từ 0 đến 100), thì k=100, n=10⁶ → O(10⁶ + 100) ≈ O(10⁶). Quick Sort tốt nhất là O(10⁶ × 20) ≈ O(2×10⁷). Counting Sort nhanh hơn khoảng 20 lần.

**Khi nào KHÔNG dùng Counting Sort:**

Nếu k quá lớn so với n — ví dụ sắp xếp 100 số nguyên trong khoảng từ 0 đến 10⁹. Mảng count cần 10⁹ ô, tốn cả gigabyte bộ nhớ trong khi chỉ có 100 phần tử. Hoàn toàn không hợp lý.

**Chỉ dùng với số nguyên không âm** (hoặc có thể quy về số nguyên không âm). Không dùng được với số thực, chuỗi ký tự, hay đối tượng phức tạp.

Biến thể đơn giản **không stable**, biến thể nâng cao **stable**.

Trong thực tế, Counting Sort là bước nền tảng của **Radix Sort** — một thuật toán sắp xếp số nguyên lớn bằng cách áp dụng Counting Sort từng chữ số một, từ hàng đơn vị đến hàng cao nhất.

---

## Bài tập — Counting Sort

### Bài tập 1: Biến thể đơn giản

**Đề bài:** Cho mảng n điểm thi (0 ≤ điểm ≤ 100). Sắp xếp tăng dần bằng Counting Sort biến thể đơn giản. In ra kết quả và số lần mỗi điểm xuất hiện.

**Bước 1 — Phân tích trước khi code**

- Input là gì? Output là gì? k bằng bao nhiêu?
- Với mảng `{85, 70, 85, 90, 70, 100, 85}`, mảng count trông như thế nào sau bước đếm? Gợi ý: không cần mô tả toàn bộ 101 ô, chỉ cần các ô khác 0.
- Bước tái tạo sẽ in theo thứ tự nào?

**Bước 2 — Liệt kê các bước cần làm**

1. Nhập n và mảng từ bàn phím.
2. Khai báo mảng count kích thước 101, khởi tạo về 0.
3. Duyệt mảng đầu vào, tăng count tương ứng.
4. Duyệt count từ 0 đến 100, in lại từng giá trị đúng số lần.
5. In thêm số lần xuất hiện của từng điểm khác 0.

**Bước 3 — Code và kiểm tra**

Test với `{85, 70, 85, 90, 70, 100, 85}`. Output mong đợi: `70 70 85 85 85 90 100`.

---

### Bài tập 2: Ứng dụng thực tế

**Đề bài:** Cho một dãy n số nguyên trong khoảng [0, 9] (tức là chỉ gồm các chữ số 0-9). Sắp xếp dãy số và in ra số lần xuất hiện của từng chữ số.

**Ví dụ:**
- Input: `{3, 1, 4, 1, 5, 9, 2, 6, 5, 3, 5}`
- Output sắp xếp: `1 1 2 3 3 4 5 5 5 6 9`
- Thống kê: `1 xuất hiện 2 lần, 2 xuất hiện 1 lần, 3 xuất hiện 2 lần, ...`

**Câu hỏi mở rộng:** Nếu mảng đầu vào gồm các số trong khoảng [-50, 50] thay vì [0, 9], bạn cần điều chỉnh code như thế nào? (Gợi ý: index mảng count không thể âm — cần dịch chuyển offset.)

---

## Câu hỏi ôn tập

1. Tại sao bước 3 trong biến thể nâng cao phải duyệt **từ phải sang trái**? Điều gì xảy ra nếu duyệt từ trái sang phải?

2. Mảng `{5, 2, 9, 1, 5, 2}` có k=9. Sau bước tích lũy, C[5] bằng bao nhiêu? Điều đó có nghĩa là gì?

3. Counting Sort có dùng được để sắp xếp một mảng số thực như `{1.5, 2.3, 0.7}` không? Tại sao?

4. Trong bài tập bài thi có n ≤ 10⁵ và điểm ∈ [0, 100], bạn nên dùng Counting Sort hay Quick Sort? Vì sao? Nếu điểm có thể là số thực (ví dụ 8.5, 9.0), lựa chọn thay đổi không?

---

## Nhìn lại toàn bộ chủ đề Sorting

Sau khi đi qua sáu thuật toán, đây là bức tranh toàn cảnh:

| Thuật toán | Độ phức tạp | Bộ nhớ phụ | Stable | Dùng khi |
|---|---|---|---|---|
| Selection Sort | O(n²) | O(1) | Không | Swap tốn kém, n nhỏ |
| Bubble Sort | O(n²) / O(n) tốt nhất | O(1) | Có | Dữ liệu gần sắp xếp |
| Insertion Sort | O(n²) / O(n) tốt nhất | O(1) | Có | Dữ liệu gần sắp xếp, online |
| Quick Sort | O(n log n) TB / O(n²) xấu | O(log n) | Không | Dữ liệu ngẫu nhiên, cần tốc độ |
| Merge Sort | O(n log n) mọi TH | O(n) | Có | Dữ liệu lớn, cần stable |
| Heap Sort | O(n log n) mọi TH | O(1) | Không | Cần O(n log n) không tốn RAM |
| Counting Sort | O(n + k) | O(k) | Có (biến thể nâng cao) | k nhỏ, chỉ số nguyên |

Không có thuật toán nào tốt nhất trong mọi tình huống. Đây là bài học cốt lõi: chọn đúng công cụ cho đúng bài toán, dựa trên hiểu biết về dữ liệu đầu vào và ràng buộc của hệ thống.
