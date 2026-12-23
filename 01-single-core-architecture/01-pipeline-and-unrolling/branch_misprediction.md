# Hướng dẫn trực quan: `branch_misprediction.c`

> File mã nguồn: [`branch_misprediction.c`](./branch_misprediction.c)

## 1. Mục tiêu trong 1 câu
Chứng minh rằng **cùng 1 vòng lặp `if`**, nếu dữ liệu ngẫu nhiên khiến CPU đoán sai hướng rẽ nhánh, chương trình có thể **chậm gấp >12 lần** so với khi dữ liệu dễ đoán hoặc khi bỏ lệnh nhảy (`branchless`).

---

## 2. Luồng chạy tổng quan của chương trình

```mermaid
flowchart TD
    A["main()"] --> B["Phần 1: Mô phỏng Pipeline bằng lý thuyết"]
    A --> C["Phần 2: Đo thật trên CPU bằng rdtsc"]

    B --> B1["In sơ đồ ASCII: Đoán đúng vs Flush"]
    B1 --> B2["Chạy giả lập L = 5, 12, 20 công đoạn"]
    B2 --> B3["So sánh CPI trên Sorted / Alt / Random"]

    C --> C1["Tạo 2 mảng 32 KB: Unsorted và Sorted"]
    C1 --> C2["2A: So sánh Branchy Sorted vs Unsorted vs Branchless"]
    C2 --> C3["2B: Quét xác suất taken 0% -> 100% tạo đồ thị chữ U ngược"]
```

---

## 3. Hình vẽ trực quan: Tại sao đoán sai lại chậm?

### Cơ chế bên trong dây chuyền (Pipeline)

```mermaid
flowchart LR
    IF["1. Nạp lệnh (IF)"] --> ID["2. Giải mã (ID)"]
    ID --> EX["3. Kiểm tra if (EX)"]
    EX -->|"Đoán ĐÚNG"| OK["Chạy tiếp mượt mà (0 chu kỳ phạt)"]
    EX -->|"Đoán SAI"| FLUSH["Xả sạch lệnh đang chạy dở (FLUSH)"]
    FLUSH --> RELOAD["Nạp lại từ nhánh đúng (mất 10-20 chu kỳ)"]
```

### So sánh 3 kịch bản trong Phần 2A (`threshold = 128`)

```text
1) Mảng đã sắp xếp (Sorted):
   [0, 1, 2, ..., 127 | 128, 129, ..., 255]
   └── luôn FALSE ───┘ └─── luôn TRUE ────┘
   => CPU chỉ đoán sai đúng 1 lần tại ranh giới 127 -> 128! (~0.64 cyc/phần tử)

2) Mảng ngẫu nhiên (Unsorted):
   [210, 14, 189, 55, 132, 9, ...]
     T    F    T   F    T  F  ... (xác suất 50/50)
   => CPU đoán sai liên tục, xả đường ống liên tục! (~7.76 cyc/phần tử -> chậm 12×)

3) Không rẽ nhánh (Branchless):
   Không hỏi "if", dùng phép toán bit / cmov để cộng 0 hoặc cộng data[i]
   => Không bao giờ bị xả đường ống! (~0.59 cyc/phần tử)
```

---

## 4. Chỉ cần đọc đúng 2 hàm cốt lõi này

Toàn bộ "linh hồn" của bài thí nghiệm nằm ở 2 hàm nhỏ này:

```c
// 1. Có rẽ nhánh (Branchy) - dòng 226 trong branch_misprediction.c
int64_t sum_branchy(const unsigned char *data, int n, int threshold) {
    int64_t sum = 0;
    for (int i = 0; i < n; i++) {
        if (data[i] >= threshold) {   // <-- CPU phải ĐOÁN trước nhánh này
            sum += data[i];
            FORCE_BRANCH_BARRIER();   // <-- ép trình biên dịch giữ lệnh nhảy thật
        }
    }
    return sum;
}

// 2. Không rẽ nhánh (Branchless) - dòng 238 trong branch_misprediction.c
int64_t sum_branchless(const unsigned char *data, int n, int threshold) {
    int64_t sum = 0;
    for (int i = 0; i < n; i++) {
        int mask = -((int)data[i] >= threshold); // đúng -> 0xFFFFFFFF, sai -> 0
        sum += (data[i] & mask);                 // không cần nhảy!
    }
    return sum;
}
```

---

## 5. Những phần trong file `.c` bạn có thể bỏ qua
- **Dòng 17–44 (`rdtsc`, `NOINLINE`, `FORCE_BRANCH_BARRIER`):** Đoạn kỹ thuật đo chu kỳ CPU và chặn trình biên dịch tối ưu quá tay.
- **Dòng 46–215 (`simulate_pipeline`, `run_pipeline_simulator`):** Code in sơ đồ ASCII và tính toán mô phỏng lý thuyết.
- **Dòng 247–360 (`malloc`, `qsort`, `warm-up`, vẽ thanh `###`):** Chuẩn bị mảng và in bảng đẹp.

---

## 6. Cách đọc kết quả & chạy lại

| Hạng mục cần nhìn | Ý nghĩa |
| :--- | :--- |
| `Branchy (Sorted)` vs `Branchy (Unsorted)` | Cùng code, chỉ khác thứ tự dữ liệu mà tốc độ chênh ~12× |
| `Branchless (Unsort)` | Nhanh ngang `Sorted` dù dữ liệu vẫn hoàn toàn ngẫu nhiên |
| Bảng quét `0% → 100%` | Đỉnh chậm nhất nằm tại **~50%** (hình chữ U ngược), vì 50/50 là khó đoán nhất |

```powershell
gcc -O2 -Wall -Wextra branch_misprediction.c -o branch_misprediction.exe
.\branch_misprediction.exe
```
