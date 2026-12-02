# Stack và Queue — Hai Cấu Trúc Dữ Liệu Mà Bạn Đang Dùng Hàng Ngày Mà Không Biết

## Mở đầu — Tại sao cần thêm quy tắc vào danh sách?

Sau khi học linked list, bạn đã có một công cụ linh hoạt: có thể thêm, xóa ở bất kỳ đâu, theo bất kỳ thứ tự nào. Nghe có vẻ tốt, nhưng thực tế có những bài toán mà sự tự do đó lại là vấn đề.

Hãy tưởng tượng trình duyệt của bạn: bấm nút Back thì quay về trang trước, không phải trang đầu tiên bạn mở, cũng không phải trang ngẫu nhiên nào đó. Hay hệ thống in ấn văn phòng: ai gửi lệnh in trước thì in trước, sếp gửi sau cũng phải chờ — không có chuyện nhảy hàng. Trong cả hai trường hợp đó, dữ liệu phải tuân theo một quy tắc rất nghiêm ngặt về thứ tự ra vào.

Đó chính là lý do Stack và Queue tồn tại — chúng là linked list hoặc array được gắn thêm một bộ quy tắc cứng, biến cấu trúc dữ liệu thành một hợp đồng hành vi.

---

## Phần 1 — Stack: Chồng sách trên bàn

### Nguyên tắc cốt lõi

Stack là cấu trúc dữ liệu hoạt động theo nguyên tắc **vào sau ra trước** — Last In, First Out, viết tắt là LIFO. Cái gì được thêm vào gần đây nhất thì là cái được lấy ra đầu tiên.

Hình ảnh trực quan nhất là một chồng sách. Bạn chất sách lên bàn — cuốn nào chất sau cùng thì nằm trên cùng. Khi cần lấy sách, bạn luôn lấy cuốn trên cùng trước — không thể rút cuốn ở giữa ra mà không làm đổ cả chồng. Stack hoạt động y chang như vậy.

Hai thao tác chính của Stack được đặt tên theo đúng hành động đó: **Push** là chất thêm một cuốn sách lên đỉnh, **Pop** là lấy cuốn trên cùng xuống.

### Cài đặt Stack bằng Array

Cách đơn giản nhất để dựng Stack là dùng array với một biến `top` theo dõi vị trí phần tử trên cùng. Ban đầu `top = -1` có nghĩa là chồng sách đang rỗng — chưa có cuốn nào.

**Khởi tạo:**

```c
#define MAX 100
int arr[MAX];
int top = -1;   // -1 nghĩa là Stack rỗng
```

**Push — chất sách lên:**

```c
void push(int val) {
    if (top == MAX - 1) {
        printf("Stack full!\n");   // Chồng sách đã đầy trần
        return;
    }
    top++;
    arr[top] = val;
}
```

Trước khi chất sách lên, kiểm tra xem chồng có đầy chưa — `top == MAX - 1` nghĩa là đã chất đến ô cuối cùng. Nếu không, tăng `top` lên rồi đặt giá trị mới vào đó.

**Pop — lấy sách xuống:**

```c
int pop() {
    if (top == -1) {
        printf("Stack empty!\n");  // Chồng rỗng, không có gì để lấy
        return -1;
    }
    int tmp = arr[top];
    top--;
    return tmp;
}
```

Đọc giá trị trên cùng vào `tmp`, giảm `top` xuống một bậc — như lấy cuốn sách trên cùng xuống. Cuốn sách đó không còn trong chồng nữa, nhưng dữ liệu vẫn còn trong ô nhớ — chỉ là `top` không trỏ đến đó nữa, nên lần Pop tiếp theo sẽ lấy cuốn kế bên.

### Ứng dụng thực tế — Kiểm tra biểu thức toán học

Một trong những ứng dụng kinh điển nhất của Stack là kiểm tra xem biểu thức có dấu ngoặc hợp lệ không. Ví dụ: `{[(a+b)*c]+d}` — làm sao biết các dấu ngoặc mở và đóng có khớp nhau không?

Thuật toán rất tự nhiên: duyệt từ trái sang phải. Gặp dấu mở ngoặc (`(`, `[`, `{`) thì Push vào Stack. Gặp dấu đóng ngoặc (`)`, `]`, `}`) thì Pop ra và kiểm tra xem có khớp loại không — đóng tròn phải khớp mở tròn, đóng vuông phải khớp mở vuông. Nếu bất kỳ lúc nào Stack rỗng mà vẫn còn dấu đóng, hoặc kết thúc mà Stack vẫn còn phần tử — biểu thức sai.

Tại sao Stack lại tự nhiên cho bài toán này? Vì dấu ngoặc hoạt động theo đúng nguyên tắc LIFO — dấu mở gần nhất phải được đóng trước.

---

## Phần 2 — Queue: Hàng người chờ tính tiền

### Nguyên tắc cốt lõi

Queue là cấu trúc dữ liệu hoạt động theo nguyên tắc **vào trước ra trước** — First In, First Out, viết tắt là FIFO. Ai vào trước thì ra trước. Công bằng tuyệt đối.

Hình ảnh là hàng người xếp hàng chờ tính tiền siêu thị. Người đứng đầu hàng được phục vụ trước. Người mới đến phải xếp vào cuối hàng. Không ai được chen hàng — đó là quy tắc xã hội, và cũng là quy tắc của Queue.

Hai thao tác chính: **Enqueue** là xếp vào cuối hàng, **Dequeue** là phục vụ người đứng đầu hàng và cho họ ra ngoài.

### Cài đặt Queue bằng Array — Hàng đợi vòng tròn

Cài Queue bằng array thẳng có một vấn đề: sau nhiều lần Dequeue, phần đầu array bị bỏ trống và không tái sử dụng được — lãng phí. Giải pháp là **hàng đợi vòng tròn** (circular queue): khi chỉ số `right` chạy đến cuối array thì quay vòng về đầu.

Để phân biệt hàng rỗng và hàng đầy trong circular queue, slide dùng biến `count` đếm số phần tử hiện có — đây là cách rõ ràng và không gây nhầm lẫn.

**Khởi tạo:**

```c
#define MAX 100
int arr[MAX];
int left  = 0;    // Chỉ số đầu hàng — người sẽ được phục vụ tiếp
int right = -1;   // Chỉ số cuối hàng — vị trí người mới nhất vừa xếp vào
int count = 0;    // Số người đang trong hàng
```

**Enqueue — xếp vào cuối hàng:**

```c
void enQueue(int val) {
    if (count == MAX) {
        printf("Queue full!\n");
        return;
    }
    if (right == MAX - 1)
        right = 0;      // Quay vòng về đầu array
    else
        right++;
    arr[right] = val;
    count++;
}
```

Trước khi dịch `right`, kiểm tra xem nó có đang ở cuối array không. Nếu có, quay về vị trí 0 thay vì tràn ra ngoài — đó là kỹ thuật vòng tròn. Sau đó tăng `count`.

**Dequeue — phục vụ đầu hàng:**

```c
int deQueue() {
    if (count == 0) {
        printf("Queue empty!\n");
        return -1;
    }
    int tmp = arr[left];
    if (left == MAX - 1)
        left = 0;       // Quay vòng
    else
        left++;
    count--;
    return tmp;
}
```

Tương tự, `left` cũng quay vòng khi chạy đến cuối. Giảm `count` sau mỗi lần phục vụ.

Tại sao cần `count`? Vì trong circular queue, nếu chỉ dùng `left` và `right` để kiểm tra đầy/rỗng, sẽ có trường hợp `left == right` mà không biết là đầy hay rỗng. Biến `count` giải quyết triệt để sự nhập nhằng đó.

---

## Tổng kết — Stack, Queue và Linked List: Mối quan hệ như thế nào?

Sau khi học cả ba, bức tranh trở nên rõ hơn. Linked list là một cấu trúc lưu trữ linh hoạt — không có quy tắc cứng về thứ tự. Stack và Queue không phải cấu trúc lưu trữ mới — chúng là **linked list hoặc array được gắn thêm quy tắc hành vi**.

Stack áp đặt quy tắc LIFO: chỉ được Push và Pop ở đỉnh. Queue áp đặt quy tắc FIFO: Enqueue vào cuối, Dequeue từ đầu. Những quy tắc đó không làm chúng yếu hơn — chúng làm cho chúng phù hợp với những bài toán cụ thể mà linked list thuần túy không diễn đạt được rõ ràng.

Bảng so sánh nhanh để ghi nhớ:

Stack Push/Pop đều ở một đầu — LIFO. Ứng dụng: lịch sử trình duyệt, undo/redo, kiểm tra ngoặc, đệ quy.

Queue Enqueue ở đuôi, Dequeue ở đầu — FIFO. Ứng dụng: hàng đợi in ấn, xử lý request server, BFS trong đồ thị.