# Hướng dẫn trực quan: `recursive_doubling.c`

> File mã nguồn: [`recursive_doubling.c`](./recursive_doubling.c)

## 1. Mục tiêu trong 1 câu
Minh họa cách **phá vỡ dây xích phụ thuộc dữ liệu** trong vòng lặp truy hồi `x[i] = a[i]*x[i-1] + b[i]` bằng cách nhảy cóc (Skip-2 / Recursive Doubling), đồng thời cho thấy **cái giá phải trả về bộ nhớ** khi đọc mảng nhảy cách (non-unit stride).

---

## 2. Luồng chạy tổng quan của chương trình

```mermaid
flowchart TD
    A["main()"] --> P1["Phần 1: Minh họa từng bước trên mảng nhỏ"]
    A --> P2["Phần 2: Đo thật trên CPU bằng rdtsc"]

    P1 --> T1["1A: Tách chẵn/lẻ ma trận nhị đường chéo (N = 8)"]
    T1 --> T2["1B: Parallel Prefix Sum (stride = 1, 2, 4)"]
    T2 --> T3["1C: Giả lập hiệu suất Cache Line 64 byte"]

    P2 --> B1["2A: Benchmark Truy hồi: Sequential vs Skip-2 vs Rec. Doubling"]
    B1 --> B2["2B: Benchmark đọc mảng 32 MB với stride = 1..32"]
```

---

## 3. Hình vẽ trực quan 3 ý tưởng chính

### Ý tưởng A: Phá vỡ dây xích phụ thuộc bằng Skip-2 (Tách 2 chuỗi chẵn/lẻ)

**Bình thường (tuần tự — mỗi bước phải chờ bước trước):**
```mermaid
flowchart LR
    x0["x[0]"] --> x1["x[1]"] --> x2["x[2]"] --> x3["x[3]"] --> x4["x[4]"] --> x5["x[5]"]
```

**Sau khi biến đổi nhảy 2 bước (2 dây chuyền chạy song song trong Pipeline):**
```mermaid
flowchart LR
    subgraph Even["Chuỗi CHẴN"]
        e0["x[0]"] --> e2["x[2]"] --> e4["x[4]"]
    end
    subgraph Odd["Chuỗi LẺ"]
        o1["x[1]"] --> o3["x[3]"] --> o5["x[5]"]
    end
```
Nhờ có 2 chuỗi độc lập, CPU chạy gối đầu được 2 phép tính cùng lúc → trên 1 core **nhanh gấp ~2×**.

---

### Ý tưởng B: Parallel Prefix Sum (Cộng dồn trong $\log_2 N$ bước)

```text
Ban đầu (8 số):   [ 3 | 1 | 7 | 0 | 4 | 1 | 6 | 3 ]
                    └─+─┘ └─+─┘ └─+─┘ └─+─┘ ...     (Bước 1: cộng cách 1)
Sau bước 1:       [ 3 | 4 | 8 | 7 | 4 | 5 | 7 | 9 ]
                    └───+───┘ └───+───┘ ...         (Bước 2: cộng cách 2)
Sau bước 2:       [ 3 | 4 |11 |11 |12 |12 |11 |14 ]
                    └───────+───────┘ ...           (Bước 3: cộng cách 4)
Kết quả cuối:     [ 3 | 4 |11 |11 |15 |16 |22 |25 ]
```
- **Ưu điểm:** Chỉ cần **3 bước** ($\log_2 8$) thay vì 7 bước nếu có nhiều core chạy đồng thời.
- **Nhược điểm trên 1 core:** Tổng số phép cộng tăng từ `7` lên `17` ($O(n \log n)$) → chạy 1 luồng sẽ chậm hơn tuần tự!

---

### Ý tưởng C: Nhược điểm Non-unit Stride trên Cache Line 64 byte

Mỗi lần CPU tải dữ liệu từ RAM về Cache, nó luôn bốc nguyên **1 khối 64 byte (= 8 số `double`)**:

```text
1 Cache Line (64 byte):  [ d0 | d1 | d2 | d3 | d4 | d5 | d6 | d7 ]

stride = 1 (x[i] = y[i]):     [ ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ | ✓ ]  -> Dùng 8/8 (100%)
stride = 2 (x[i] = y[2*i]):   [ ✓ | . | ✓ | . | ✓ | . | ✓ | . ]  -> Dùng 4/8 (50%)
stride = 4 (x[i] = y[4*i]):   [ ✓ | . | . | . | ✓ | . | . | . ]  -> Dùng 2/8 (25%)
stride >= 8 (x[i] = y[8*i]):  [ ✓ | . | . | . | . | . | . | . ]  -> Dùng 1/8 (12.5% - lãng phí 87.5%!)
```

---

## 4. Chỉ cần đọc đúng 3 đoạn cốt lõi này

```c
// 1. Tuần tự gốc (dòng 197): x[i] phải chờ x[i-1]
for (int i = 1; i < n; i++) {
    x[i] = a[i] * x[i - 1] + b[i];
}

// 2. Nhảy 2 bước Skip-2 (dòng 215): cập nhật 2 chuỗi chẵn & lẻ độc lập
double cur_even = A_even * prev_even + B_even;
double cur_odd  = A_odd  * prev_odd  + B_odd;

// 3. Đọc mảng nhảy bước (dòng 279): minh họa non-unit stride
for (int i = 0; i < count; i++) {
    double v = y[(size_t)i * (size_t)stride]; // stride càng lớn -> càng tốn cache line
    x[i] = v;
}
```

---

## 5. Những phần trong file `.c` bạn có thể bỏ qua
- **Dòng 18–45 (`rdtsc`, `NOINLINE`):** Công cụ đo chu kỳ CPU.
- **Dòng 50–190 (`trace_*`, `simulate_cache_line_stride`):** Các hàm in minh họa từng bước cho đẹp.
- **Dòng 240–275 (`recurrence_recursive_doubling`):** Biến thể tổng quát cho hàm affine `(a, b)` — chỉ cần hiểu ý tưởng là ghép cặp giống Prefix Sum ở Ý tưởng B, chưa cần thuộc công thức ngay.
- **Dòng 287–430 (`run_hardware_benchmarks`):** Cấp phát `malloc`, warm-up, đo và in biểu đồ.

---

## 6. Cách đọc kết quả & chạy lại

| Hạng mục cần nhìn | Ý nghĩa |
| :--- | :--- |
| `Skip-2` nhanh ~2× so với `Sequential` | Tách thành 2 chuỗi độc lập giúp lấp đầy Pipeline CPU |
| `Rec. Doubling` chậm trên 1 luồng | Vì tổng phép toán là $O(n \log n)$ — kỹ thuật này chỉ lời khi có nhiều core/GPU |
| `stride = 1 → 32` chậm hơn >10× | Đọc nhảy cóc làm lãng phí băng thông cache line 64 byte |

```powershell
gcc -O2 -Wall -Wextra recursive_doubling.c -lm -o recursive_doubling.exe
.\recursive_doubling.exe
```
