# Hướng dẫn trực quan: `cache_size.c`

> File mã nguồn: [`cache_size.c`](./cache_size.c)

## 1. Mục tiêu trong 1 câu
Đo độ trễ thực sự (tính bằng chu kỳ CPU) khi dữ liệu phình to từ `4 KB` đến `64 MB`, giúp bạn nhìn thấy tận mắt **các nấc thang L1 → L2 → L3 → RAM** trên chính CPU của mình mà không cần cài thư viện PAPI.

---

## 2. Luồng chạy tổng quan của chương trình

```mermaid
flowchart TD
    A["main()"] --> B["Cấp phát 64 MB gồm các Node 64 byte (= 1 cache line)"]
    B --> C["Lặp kích thước: 4 KB -> 8 KB -> ... -> 64 MB"]
    C --> D["Tạo vòng tròn liên kết ngẫu nhiên (Pointer Chasing)"]
    D --> E["Warm-up rồi chạy p = p->next vài triệu bước"]
    E --> F["Tính số chu kỳ trung bình / 1 lần truy cập"]
    F --> G["Vẽ biểu đồ bậc thang L1 / L2 / L3 / RAM"]
```

---

## 3. Hình vẽ trực quan: Tại sao phải "đuổi con trỏ ngẫu nhiên"?

### Ví dụ đời thường: "Truy tìm kho báu"
- Nếu bạn đọc mảng tuần tự `a[0], a[1], a[2]...`, CPU rất thông minh: nó **tự đoán trước (prefetch)** và bê sẵn dữ liệu về trước khi bạn hỏi → che mất độ trễ thật của RAM!
- Để **chặn CPU đoán trước**, ta chơi trò "truy tìm kho báu": mở hộp hiện tại mới biết địa chỉ hộp tiếp theo (`p = p->next`), và các hộp đặt ở vị trí ngẫu nhiên.

```mermaid
flowchart LR
    N0["Node A (64B)"] -->|"next"| N1["Node D (64B)"]
    N1 -->|"next"| N2["Node B (64B)"]
    N2 -->|"next"| N3["Node C (64B)"]
    N3 -->|"next (quay lại)"| N0
```

### Bậc thang phân cấp bộ nhớ (kết quả đo thật trên máy bạn)

```text
Kích thước      Độ trễ / lần đọc      Tầng bộ nhớ vừa đo được
─────────────────────────────────────────────────────────────────
4 KB  - 48 KB   ~  2.9 chu kỳ   ████  L1 Data Cache (48 KB — ngay cạnh nhân CPU)
64 KB - 1 MB    ~  8.8 - 12.8   ████  L2 Cache (~1 MB — xa hơn một chút)
2 MB  - 4 MB    ~ 44.9 - 93.5   ████  L3 Cache (dùng chung giữa các nhân)
8 MB  - 64 MB   ~ 216  - 272    ████  RAM (chậm hơn L1 gần 100 lần!)
```

---

## 4. Chỉ cần đọc đúng 2 đoạn cốt lõi này

```c
// 1. Mỗi nút cố tình làm đúng bằng 1 Cache Line = 64 byte (dòng 42)
typedef struct Node {
    struct Node *next;
    uint64_t pad[7];
} Node;

// 2. Kernel cốt lõi: đuổi con trỏ — bước sau buộc phải chờ bước trước (dòng 72)
Node *chase_pointers(Node *start, uint64_t steps) {
    Node *p = start;
    for (uint64_t i = 0; i < steps; i++) {
        p = p->next; // <-- không thể đoán trước, đo đúng độ trễ thật!
    }
    return p;
}
```

---

## 5. Những phần trong file `.c` bạn có thể bỏ qua
- **Dòng 18–39 (`rdtsc`, `NOINLINE`):** Công cụ đo chu kỳ CPU.
- **Dòng 48–69 (`build_random_cycle`):** Thuật toán xáo trộn Sattolo để nối các nút thành 1 vòng tròn duy nhất không bị lặp sớm.
- **Dòng 76–86 (unroll 8 dòng `p = p->next`):** Chỉ để giảm chi phí biến đếm `i++` của vòng lặp.
- **Dòng 135–165:** In bảng và thanh `###`.

---

## 6. Cách đọc kết quả & chạy lại
- Tìm những chỗ cột **`Cyc / access` nhảy vọt lên bậc mới**: đó chính là dung lượng thật của L1, L2, L3 Cache trên máy bạn.

```powershell
gcc -O2 -Wall -Wextra cache_size.c -o cache_size.exe
.\cache_size.exe
```
