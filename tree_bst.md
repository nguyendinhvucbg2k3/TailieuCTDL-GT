# Lab: Cây Nhị Phân Tìm Kiếm (BST) bằng Linked List — C

---

## Mở đầu: Từ mảng sang con trỏ — tại sao phải đổi?

Buổi trước các bạn đã dựng được cây nhị phân trên **mảng**. Nghe có vẻ ổn — chạy được, duyệt được. Nhưng hãy nhớ lại slide lưu trữ bằng mảng: nếu cây bị lệch (skewed tree), tức là liên tục chèn theo một hướng, thì mảng sẽ có rất nhiều ô trống ở giữa mà vẫn phải cấp phát. Một cái cây 10 nút nhưng lệch hoàn toàn có thể cần mảng cỡ 1024 ô. Lãng phí thậm tệ.

Linked list giải quyết đúng cái đó: **chỉ cấp phát khi có nút, không cấp phát trước**. Đổi lại, bạn mất đi khả năng nhảy trực tiếp theo index — mọi thứ phải đi qua con trỏ.

Đây là lý do tại sao senior dev không bao giờ hỏi "dùng cái nào tốt hơn" mà luôn hỏi "**dữ liệu của mình trông như thế nào trong thực tế**". Cây cân bằng, kích thước biết trước → mảng ổn. Cây động, kích thước thay đổi liên tục → linked list.

---

## Phần 1: Struct Node — Nền tảng của mọi thứ

### Ý tưởng trước khi code

Hãy nghĩ về một nút trong cây nhị phân như một **ngã ba đường**. Tại mỗi ngã ba, bạn có: một tấm biển ghi giá trị của chỗ đó, một mũi tên trỏ sang trái, một mũi tên trỏ sang phải. Đó chính xác là struct node.

Khi bạn còn đang ở trong mảng, bạn biết "nút trái của tôi ở index `2*n+1`" vì cả hai nằm trong cùng một dãy bộ nhớ liên tiếp. Bây giờ không còn dãy liên tiếp đó nữa — mỗi nút có thể nằm ở bất kỳ đâu trong RAM. Vậy thì làm sao biết nút trái ở đâu? **Con trỏ `left` chứa địa chỉ của nó.** Đó là toàn bộ bí mật của linked list áp dụng cho cây.

```c
typedef struct Node {
    int data;
    struct Node* left;
    struct Node* right;
} Node;
```

Cấu trúc này hoàn toàn giống với linked list các bạn đã học, chỉ thay vì một con trỏ `next` thì giờ có hai: `left` và `right`. Linked list là cây suy biến — mỗi nút chỉ có đúng một con.

### Tạo một nút mới

```c
Node* createNode(int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data  = value;
    newNode->left  = NULL;
    newNode->right = NULL;
    return newNode;
}
```

Lưu ý quan trọng: luôn gán `left = NULL` và `right = NULL` ngay khi tạo. Trong C, vùng nhớ từ `malloc` chứa rác — nếu không gán NULL thì con trỏ trỏ lung tung, chương trình crash theo cách không thể debug được.

---

## Phần 2: Insert — Xây dựng BST

### Phân tích trước khi viết code

Quy tắc BST từ slide: **trái nhỏ hơn, phải lớn hơn hoặc bằng**.

Trước khi gõ phím, hãy dừng lại và tự hỏi: nếu tôi là BST và ai đó muốn chèn giá trị `45` vào — tôi sẽ làm gì?

**Bước 1:** Đứng ở gốc. So sánh 45 với giá trị của gốc.
**Bước 2:** Nếu 45 nhỏ hơn → đi sang trái. Nếu lớn hơn hoặc bằng → đi sang phải.
**Bước 3:** Lặp lại bước 1 ở nút mới, cho đến khi gặp `NULL`.
**Bước 4:** Gặp `NULL` → đây là chỗ trống, đặt nút mới vào đây.

Đây chính xác là Binary Search — các bạn đã học thuật toán đó rồi. Insert vào BST không gì khác hơn là **search cho đến khi hết đường, rồi đặt xuống**.

```c
Node* insert(Node* root, int value) {
    // Base case: gặp chỗ trống → tạo nút mới tại đây
    if (root == NULL) {
        return createNode(value);
    }

    if (value < root->data) {
        // Giá trị nhỏ hơn → đi sang trái
        root->left = insert(root->left, value);
    } else {
        // Giá trị lớn hơn hoặc bằng → đi sang phải
        root->right = insert(root->right, value);
    }

    // Trả về root để cây không bị mất liên kết
    return root;
}
```

**Tại sao hàm trả về `Node*` thay vì `void`?**

Đây là điểm nhiều bạn thắc mắc. Hãy tưởng tượng bạn đang dẫn đường cho một người giao hàng vào một khu phố mới xây: "Rẽ trái, rẽ phải, đến cuối đường thì đặt kiện hàng xuống." Nhưng khi kiện hàng được đặt xuống — *địa chỉ của nó cần được ghi lại để người gửi biết*. Hàm trả về `Node*` là để mỗi tầng đệ quy cập nhật lại `left` hoặc `right` của nút cha, giữ cho cây không bị đứt gãy.

### Bài tập 1 — Xây cây từ dãy số

Cho dãy: `34, 47, 50, 11, 87, 85, 91, 71, 32`

**Phân tích đề bài:**
- Phần tử đầu tiên (34) sẽ là gốc.
- Từ phần tử thứ hai trở đi, gọi `insert` lần lượt.
- Kết quả cuối cùng là một BST hoàn chỉnh.

**Các bước cần làm:**
1. Khởi tạo `Node* root = NULL`.
2. Lần lượt gọi `root = insert(root, value)` cho từng phần tử.
3. Sau khi build xong, in cây theo một phép duyệt để kiểm tra.

**Câu hỏi để kiểm tra bản thân:** sau khi insert xong, nếu duyệt trung thứ tự (in-order) thì kết quả phải là dãy **tăng dần**. Nếu không — có bug trong hàm insert hoặc hàm duyệt.

---

## Phần 3: Duyệt Trung Thứ Tự (In-order)

### Ý tưởng

Các bạn đã biết duyệt tiền thứ tự (pre-order): thăm gốc trước, rồi trái, rồi phải. Trung thứ tự chỉ thay đổi **thứ tự thăm gốc**: trái trước, rồi **gốc**, rồi phải.

Tại sao đặt tên là "trung" (in-order)? Vì gốc được thăm ở **giữa**, sau khi đã đi hết nhánh trái.

Tính chất đặc biệt của BST: duyệt trung thứ tự luôn cho ra **dãy tăng dần**. Đây là cách kiểm tra nhanh nhất xem BST của mình có đúng không.

```c
void inOrder(Node* root) {
    if (root == NULL) return;

    inOrder(root->left);    // Đi hết nhánh trái trước
    printf("%d ", root->data); // Thăm nút hiện tại
    inOrder(root->right);   // Rồi mới sang phải
}
```

### Bài tập 2 — Duyệt trung thứ tự

Dùng cây đã build ở Bài tập 1. Gọi `inOrder(root)` và kiểm tra xem output có tăng dần không: `11 32 34 47 50 71 85 87 91`.

---

## Phần 4: Duyệt Hậu Thứ Tự (Post-order)

### Ý tưởng

Hậu thứ tự: trái, phải, rồi mới thăm **gốc**. Gốc được thăm **sau cùng** — tên "hậu" (post) là vì vậy.

Ứng dụng thực tế: khi bạn cần **xóa toàn bộ cây** hoặc **giải phóng bộ nhớ**, hậu thứ tự là cách đúng đắn. Tại sao? Vì bạn phải giải phóng lá trước, rồi mới giải phóng nút cha — không thể xóa cha trước khi biết địa chỉ con.

```c
void postOrder(Node* root) {
    if (root == NULL) return;

    postOrder(root->left);    // Trái trước
    postOrder(root->right);   // Rồi phải
    printf("%d ", root->data); // Gốc sau cùng
}
```

### Bài tập 3 — Duyệt hậu thứ tự

Với cây từ Bài tập 1, kết quả hậu thứ tự mong đợi: `32 11 71 85 91 87 50 47 34`.

---

## Phần 5: Search — Tìm kiếm trong BST

### Phân tích trước khi viết code

Đây chính là lý do BST tồn tại. Với linked list thông thường, tìm kiếm là O(n) — phải duyệt từng nút một. BST làm được O(log n) trung bình vì mỗi bước so sánh **loại bỏ một nửa cây**.

**Các bước:**
1. Nếu `root == NULL` → không tìm thấy, trả về `NULL`.
2. Nếu `key == root->data` → tìm thấy, trả về `root`.
3. Nếu `key < root->data` → giá trị cần tìm chỉ có thể nằm ở **nhánh trái** → đệ quy sang trái.
4. Nếu `key > root->data` → chỉ có thể nằm ở **nhánh phải** → đệ quy sang phải.

```c
Node* search(Node* root, int key) {
    // Không tìm thấy hoặc tìm thấy đúng nút
    if (root == NULL || root->data == key) {
        return root;
    }

    if (key < root->data) {
        return search(root->left, key);
    } else {
        return search(root->right, key);
    }
}
```

### Bài tập 4 — Tìm kiếm

Dùng cây từ Bài tập 1, tìm các giá trị: `85`, `100`, `34`.

Với mỗi kết quả, in ra thông báo tìm thấy hay không, nếu tìm thấy thì in giá trị của nút đó.

---

## Phần 6: Delete — Xóa nút khỏi BST

### Phân tích trước khi viết code

Delete là thao tác phức tạp nhất — không phải vì code dài, mà vì có **3 trường hợp** cần xử lý khác nhau. Phải phân loại trường hợp trước, rồi mới code.

**Trường hợp 1: Xóa nút lá** (không có con)
Đơn giản nhất. Giải phóng nút, trả về `NULL` cho nút cha.

**Trường hợp 2: Xóa nút có một con**
Bỏ nút đó đi, nối trực tiếp nút cha với nút con duy nhất. Giống như cắt một đốt trong chuỗi xích — nối hai đầu còn lại lại với nhau.

**Trường hợp 3: Xóa nút có hai con**
Đây là trường hợp không thể làm đơn giản vì nút đó đang giữ cân bằng cho cả hai nhánh. Giải pháp: **tìm nút thay thế** — lấy nút nhỏ nhất của nhánh phải (in-order successor). Nút đó đảm bảo: lớn hơn toàn bộ nhánh trái, nhỏ hơn toàn bộ phần còn lại của nhánh phải — giữ nguyên tính chất BST.

```c
// Hàm tìm nút nhỏ nhất trong một cây (đi hết sang trái)
Node* findMin(Node* root) {
    while (root->left != NULL) {
        root = root->left;
    }
    return root;
}

Node* deleteNode(Node* root, int key) {
    if (root == NULL) return NULL;

    if (key < root->data) {
        // Key nhỏ hơn → xóa ở nhánh trái
        root->left = deleteNode(root->left, key);
    } else if (key > root->data) {
        // Key lớn hơn → xóa ở nhánh phải
        root->right = deleteNode(root->right, key);
    } else {
        // Tìm thấy nút cần xóa

        // Trường hợp 1 & 2: không có con trái hoặc không có con phải
        if (root->left == NULL) {
            Node* temp = root->right;
            free(root);
            return temp;
        } else if (root->right == NULL) {
            Node* temp = root->left;
            free(root);
            return temp;
        }

        // Trường hợp 3: có cả hai con
        // Tìm in-order successor (nút nhỏ nhất của nhánh phải)
        Node* successor = findMin(root->right);

        // Thay giá trị nút hiện tại bằng giá trị của successor
        root->data = successor->data;

        // Xóa successor khỏi nhánh phải (successor chắc chắn không có con trái)
        root->right = deleteNode(root->right, successor->data);
    }

    return root;
}
```

**Tại sao dùng in-order successor mà không phải in-order predecessor?**

Cả hai đều đúng về mặt logic. In-order successor (nút nhỏ nhất của nhánh phải) và in-order predecessor (nút lớn nhất của nhánh trái) đều duy trì được tính chất BST. Convention phổ biến là dùng successor — nhưng trong bài kiểm tra, nếu đề không chỉ định, dùng cái nào cũng được, miễn là giải thích được lý do.

### Bài tập 5 — Xóa nút

Với cây từ Bài tập 1, thực hiện lần lượt:

1. Xóa `32` (nút lá) → duyệt in-order kiểm tra.
2. Xóa `87` (nút có một con) → duyệt in-order kiểm tra.
3. Xóa `47` (nút có hai con) → duyệt in-order kiểm tra.

Sau mỗi bước xóa, kết quả in-order vẫn phải là dãy tăng dần.

---

**Gợi ý cấu trúc chương trình** — hãy chia hàm `main` thành từng bước rõ ràng, mỗi bước tương ứng một yêu cầu trên. Đừng viết toàn bộ trong `main` một mạch — đó là cách mà sau 2 tuần chính bạn cũng không đọc lại được.
