# Danh Sách Liên Kết — Từ Khái Niệm Đến Bài Tập Thực Hành

## Nhắc lại nhanh: Linked list là gì và tại sao nó tồn tại

Trước khi đi vào từng thao tác, hãy nhớ lại tại sao ta cần linked list ngay từ đầu.

Array buộc bạn phải biết trước mình cần bao nhiêu ô nhớ — khai báo `int arr[100]` mà chỉ dùng 3 phần tử thì lãng phí, dùng đến phần tử 101 thì tràn bộ nhớ. Chưa kể muốn chèn thêm một phần tử vào giữa mảng 1000 phần tử thì phải dịch chuyển hàng trăm phần tử phía sau — rất tốn kém.

Linked list giải quyết cả hai vấn đề đó bằng cách để mỗi phần tử tự cấp phát bộ nhớ khi cần, và tự ghi nhớ địa chỉ của phần tử kế tiếp. Hình ảnh dễ nhớ nhất: một đoàn tàu, mỗi toa biết toa nào đứng sau mình. Bạn chỉ cần biết đầu tàu — gọi là `head` — là có thể đi qua toàn bộ đoàn.

Mỗi toa tàu trong code C trông như thế này:

```c
typedef struct Node {
    int          data;   // Hàng hóa bên trong toa
    struct Node *next;   // Địa chỉ của toa tiếp theo
} Node;
```

Và để tạo một toa mới, ta luôn dùng một hàm tiện ích:

```c
Node* createNode(int value) {
    Node *newNode = (Node*) malloc(sizeof(Node));
    if (newNode == NULL) return NULL;
    newNode->data = value;
    newNode->next = NULL;
    return newNode;
}
```

Với nền tảng đó, ta đi thẳng vào sáu thao tác chính trong bài tập.

---

## Bài 1 — Thêm vào đầu danh sách

### Tại sao thêm vào đầu lại nhanh?

Thêm vào đầu là thao tác nhanh nhất của linked list — O(1), tức là dù danh sách có một triệu phần tử, tốc độ vẫn như nhau. Lý do đơn giản: bạn không cần đi qua danh sách, chỉ cần gắn toa mới vào trước đầu tàu rồi đổi đầu tàu là xong.

### Hình dung từng bước

Tưởng tượng danh sách đang là: `head → [6] → [2] → NULL`

Bạn muốn thêm số `9` vào đầu. Quy trình:

Bước 1 — Tạo toa mới chứa 9. Toa này đang đứng một mình, `next` trỏ về NULL.

Bước 2 — Cho toa mới trỏ vào toa cũ đang là head: `newNode->next = *head`. Lúc này toa 9 biết đằng sau mình là toa 6.

Bước 3 — Dịch head về toa mới: `*head = newNode`. Đoàn tàu giờ là `head → [9] → [6] → [2] → NULL`.

**Thứ tự hai bước này không thể đổi.** Nếu bạn dịch head trước khi nối, bạn mất đứt đuôi danh sách — không còn biết toa 6 ở đâu nữa.

### Code

```c
void insertFront(Node **head, int value) {
    Node *newNode = createNode(value);
    if (newNode == NULL) return;
    newNode->next = *head;  // Bước 2: nối vào đầu cũ
    *head = newNode;         // Bước 3: dịch head
}
```

Lưu ý tham số là `Node **head` — hai dấu sao. Bởi vì hàm cần thay đổi chính biến `head` bên ngoài. Nếu chỉ truyền `Node *head`, bên trong hàm chỉ có bản sao, thay đổi không có tác dụng ra ngoài.

### Áp dụng vào bài tập

Đề bài cho input: `4` rồi `2 6 7 9`, yêu cầu thêm từng số vào đầu.

Ta đọc lần lượt: thêm 2 → thêm 6 → thêm 7 → thêm 9. Mỗi số mới luôn đứng đầu, đẩy số cũ ra sau. Kết quả cuối: `9 → 7 → 6 → 2`. Đó chính xác là output đề yêu cầu — in từ đầu đến cuối cho ra `9 7 6 2`.

---

## Bài 2 — Thêm vào cuối danh sách

### Tại sao thêm vào cuối chậm hơn?

Thêm vào cuối là O(n) — phải duyệt từ đầu đến hết danh sách mới tìm được chỗ nối. Đây là điểm yếu của singly linked list: không có đường tắt đến cuối, phải đi từng bước.

### Hình dung từng bước

Danh sách đang là: `head → [2] → [6] → NULL`

Bạn muốn thêm số `7` vào cuối.

Bước 1 — Tạo toa mới chứa 7.

Bước 2 — Đi từ head, bước qua từng toa cho đến khi tìm thấy toa có `next == NULL` — đó là toa cuối.

Bước 3 — Nối toa cuối vào toa mới: `cur->next = newNode`.

Kết quả: `head → [2] → [6] → [7] → NULL`.

Trường hợp đặc biệt cần xử lý riêng: nếu danh sách đang rỗng (`*head == NULL`), không có gì để duyệt — toa mới trở thành head luôn.

### Code

```c
void insertEnd(Node **head, int value) {
    Node *newNode = createNode(value);
    if (newNode == NULL) return;

    if (*head == NULL) {        // Danh sách rỗng
        *head = newNode;
        return;
    }

    Node *cur = *head;
    while (cur->next != NULL)   // Đi đến toa cuối
        cur = cur->next;

    cur->next = newNode;        // Nối toa mới vào cuối
}
```

### Áp dụng vào bài tập

Input: `4` rồi `2 6 7 9`. Thêm từng số vào cuối theo thứ tự đọc vào. Kết quả: `2 → 6 → 7 → 9`. In ra: `2 6 7 9` — giữ nguyên thứ tự ban đầu, khác hoàn toàn với bài 1.

---

## Bài 3 — Xóa phần tử ở cuối danh sách

### Cơ chế

Xóa cuối cũng là O(n) — phải tìm toa áp cuối (toa có `next->next == NULL`) để ngắt liên kết. Sau đó free toa cuối và đặt `next` của toa áp cuối về NULL.

### Hình dung từng bước

Đề bài: thêm 4 số vào đầu (`2 6 7 9` → danh sách thành `9 7 6 2`), rồi xóa 2 phần tử ở cuối.

Danh sách: `head → [9] → [7] → [6] → [2] → NULL`

Lần xóa 1: tìm toa áp cuối là `[6]`, free toa `[2]`, đặt `[6]->next = NULL`. Còn lại: `9 → 7 → 6`.

Lần xóa 2: tìm toa áp cuối là `[7]`, free toa `[6]`, đặt `[7]->next = NULL`. Còn lại: `9 → 7`.

Output: `9 7`.

### Code

```c
void deleteEnd(Node **head) {
    if (*head == NULL) return;          // Danh sách rỗng

    if ((*head)->next == NULL) {        // Chỉ còn một node
        free(*head);
        *head = NULL;
        return;
    }

    Node *cur = *head;
    while (cur->next->next != NULL)     // Dừng ở toa áp cuối
        cur = cur->next;

    free(cur->next);                    // Xóa toa cuối
    cur->next = NULL;
}
```

Điều kiện dừng `cur->next->next != NULL` — không phải `cur->next != NULL` — vì cần đứng ở toa áp cuối để có thể thực hiện thao tác ngắt và free.

---

## Bài 4 — Xóa phần tử ở đầu danh sách

### Cơ chế

Xóa đầu là O(1) — nhanh nhất trong các thao tác xóa. Chỉ cần lưu head cũ, dịch head về node kế tiếp, rồi free node cũ.

### Hình dung từng bước

Danh sách: `head → [9] → [7] → [6] → [2] → NULL`

Lần xóa 1: lưu `temp = head` (tức node 9), dịch `head = head->next` (head giờ trỏ vào node 7), free temp. Còn lại: `7 → 6 → 2`.

Lần xóa 2: lưu temp = node 7, dịch head về node 6, free temp. Còn lại: `6 → 2`.

Output: `6 2`.

### Code

```c
void deleteFront(Node **head) {
    if (*head == NULL) return;
    Node *temp = *head;
    *head = (*head)->next;
    free(temp);
}
```

### Tại sao phải lưu temp trước?

Nếu free `*head` ngay, địa chỉ `(*head)->next` không còn truy cập được nữa — bạn mất đứt đuôi danh sách. Luôn lưu node cần xóa vào biến tạm, ngắt liên kết trước, rồi mới free.

---

## Bài 5 — Xóa phần tử ở giữa danh sách

### Đây là thao tác phức tạp nhất

Xóa giữa yêu cầu bạn tìm được node ngay trước node cần xóa — gọi là node "cha". Sau đó nối node cha với node cháu (node sau node cần xóa), rồi free node bị xóa. Hình ảnh: tháo một toa tàu ra khỏi giữa đoàn, nối đầu toa trước với đuôi toa sau.

### Đọc đề kỹ

Bài này có cách đặc thù: input cho một giá trị `b`, yêu cầu xóa node **liền sau** node có giá trị bằng `b`. Tức là tìm node có `data == b`, rồi xóa `node->next`.

### Hình dung từng bước

Đề bài: thêm vào đầu `8 4 1 9` → danh sách: `head → [9] → [1] → [4] → [8] → NULL`.

Xóa liền sau node có giá trị `8`: node 8 là node cuối, `8->next == NULL`, không có gì để xóa — bỏ qua.

Xóa liền sau node có giá trị `1`: tìm node có `data == 1`, đó là node thứ hai. Node liền sau nó là node `[4]`. Lưu `temp = node[4]`, nối `node[1]->next = node[4]->next` (tức là `node[8]`), free temp.

Sau bước này: `head → [9] → [1] → [8] → NULL`. In ra: `9 1 8`.

### Code

```c
void deleteAfter(Node *head, int b) {
    Node *cur = head;
    while (cur != NULL) {
        if (cur->data == b) {
            if (cur->next == NULL) {  // Không có node sau để xóa
                return;
            }
            Node *temp = cur->next;
            cur->next  = temp->next;
            free(temp);
            return;
        }
        cur = cur->next;
    }
    // Không tìm thấy node có giá trị b — không làm gì
}
```

---

## Bài 6 — Thêm vào giữa danh sách

### Cơ chế

Thêm vào giữa nghĩa là: tìm node có giá trị `b`, rồi chèn node mới vào ngay sau đó. Thứ tự nối cực kỳ quan trọng — phải để node mới trỏ vào phần sau trước, rồi mới nối phần trước vào node mới.

### Hình dung từng bước

Danh sách đang là: `head → [2] → [6] → NULL`. Muốn chèn `7` vào sau node có giá trị `3` — nhưng danh sách không có node nào giá trị `3`, nên theo đề, chèn vào đầu. Kết quả: `7 → 2 → 6`.

Tiếp theo, chèn `9` vào sau node có giá trị `7`. Tìm thấy node `[7]` ở đầu. Chèn: `newNode->next = node[7]->next` (trỏ vào node 2), rồi `node[7]->next = newNode`. Kết quả: `7 → 9 → 2 → 6`.

### Code

```c
void insertAfter(Node **head, int a, int b) {
    // Tìm node có giá trị b
    Node *cur = *head;
    while (cur != NULL) {
        if (cur->data == b) {
            Node *newNode = createNode(a);
            newNode->next = cur->next;  // Bước 1: nối phần sau
            cur->next = newNode;         // Bước 2: nối phần trước
            return;
        }
        cur = cur->next;
    }
    // Không tìm thấy b: chèn vào đầu
    insertFront(head, a);
}
```

**Thứ tự hai bước không đổi được.** Nếu đặt `cur->next = newNode` trước, bạn mất luôn địa chỉ phần đuôi danh sách — không thể gán lại cho `newNode->next` nữa.

---

## Tổng kết — Bảng ghi nhớ nhanh sáu thao tác

Sau khi đi qua cả sáu bài tập, đây là bảng ghi nhớ để so sánh:

**Thêm vào đầu** — O(1). Nối mới vào head cũ, dịch head. Thứ tự: nối trước, dịch sau.

**Thêm vào cuối** — O(n). Duyệt đến toa cuối rồi nối. Xử lý riêng trường hợp danh sách rỗng.

**Thêm vào giữa** — O(n). Tìm node đích, nối đuôi trước, nối đầu sau. Không tìm thấy thì chèn vào đầu.

**Xóa ở đầu** — O(1). Lưu temp, dịch head, free temp. Không bao giờ free trước khi lưu.

**Xóa ở cuối** — O(n). Dừng ở toa áp cuối (`next->next == NULL`), free toa cuối, đặt `next = NULL`.

**Xóa ở giữa** — O(n). Tìm node cha, lưu node cần xóa vào temp, nối cha với cháu, free temp.

---

## Câu hỏi để tự kiểm tra

Sau khi học xong sáu thao tác, thử trả lời những câu này mà không nhìn lại code:

Trong bài thêm vào đầu, nếu đổi thứ tự hai dòng — dịch head trước rồi mới nối — điều gì xảy ra?

Trong bài xóa ở cuối, tại sao điều kiện vòng lặp là `cur->next->next != NULL` thay vì `cur->next != NULL`?

Bài 5 yêu cầu xóa node liền sau node có giá trị `b`. Nếu trong danh sách có hai node cùng giá trị `b`, hàm sẽ xóa sau node nào? Đây có phải lỗi không, hay là đặc tính của thuật toán?

Viết hàm in danh sách theo chiều ngược lại mà không dùng mảng phụ — gợi ý: đệ quy.

---

*Tài liệu này đi kèm bài tập thực hành trên hệ thống. Sau khi đọc và hiểu từng thao tác, hãy tự code lại từ đầu mà không nhìn gợi ý — đó là cách duy nhất để thật sự nắm được linked list.*
