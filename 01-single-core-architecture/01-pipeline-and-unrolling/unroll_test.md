# Hướng dẫn trực quan: `unroll_test.c`

> File mã nguồn: [`unroll_test.c`](./unroll_test.c)

## 1. Mục tiêu trong 1 câu
Chứng minh rằng trong vòng lặp tính tích vô hướng `s += a[i] * b[i]`, việc **tách 1 biến tổng `s` thành nhiều biến tổng độc lập (`s1, s2, s3, s4`)** giúp CPU đẩy nhiều phép cộng gối đầu vào đường ống (Pipeline) và chạy nhanh hơn rõ rệt.

---

## 2. Luồng chạy tổng quan của chương trình

```mermaid
flowchart TD
    A["main()"] --> B["Cấp phát 2 mảng double a, b (N = 10,000, ~160 KB vừa L2 cache)"]
    B --> C["Warm-up cache và xung nhịp CPU"]
    C --> D["Đo Unroll 1 (1 biến tổng s) x 5000 lần"]
    D --> E["Đo Unroll 2 (2 biến tổng s1, s2) x 5000 lần"]
    E --> F["Đo Unroll 4 (4 biến tổng s1..s4) x 5000 lần"]
    F --> G["In số cycles/run và giá trị tổng để so sánh"]
```

---

## 3. Hình vẽ trực quan: Tại sao tách biến tổng lại nhanh hơn?

### Unroll 1 (Bị tắc cổ chai vì cùng ghi vào 1 biến `s`)
```mermaid
flowchart LR
    i0["s += a[0]*b[0]"] -->|"phải chờ s xong"| i1["s += a[1]*b[1]"]
    i1 -->|"phải chờ s xong"| i2["s += a[2]*b[2]"]
    i2 -->|"phải chờ s xong"| i3["s += a[3]*b[3]"]
```

### Unroll 4 (4 làn đường độc lập chạy song song trong Pipeline)
```mermaid
flowchart LR
    subgraph L1["Làn 1"]
        a0["s1 += a[0]*b[0]"] --> a4["s1 += a[4]*b[4]"]
    end
    subgraph L2["Làn 2"]
        a1["s2 += a[1]*b[1]"] --> a5["s2 += a[5]*b[5]"]
    end
    subgraph L3["Làn 3"]
        a2["s3 += a[2]*b[2]"] --> a6["s3 += a[6]*b[6]"]
    end
    subgraph L4["Làn 4"]
        a3["s4 += a[3]*b[3]"] --> a7["s4 += a[7]*b[7]"]
    end
    a4 --> SUM["Cuối vòng lặp: (s1 + s2) + (s3 + s4)"]
    a5 --> SUM
    a6 --> SUM
    a7 --> SUM
```

> **Cẩn thận khi mở quá nhiều (ví dụ Unroll 16+):** Khi số biến tạm vượt quá số thanh ghi vật lý của CPU, CPU buộc phải đẩy bớt ra RAM/Stack (**Register Spill**) làm tốc độ chậm ngược trở lại.

---

## 4. Chỉ cần đọc đúng 2 hàm cốt lõi này

```c
// Unroll 1 (dòng 39): 1 biến tích lũy duy nhất -> phụ thuộc vòng lặp
double dot_unroll1(const double *a, const double *b, int n) {
    double s = 0.0;
    for (int i = 0; i < n; i++) {
        s += a[i] * b[i];
    }
    return s;
}

// Unroll 4 (dòng 58): 4 biến tích lũy độc lập -> CPU chạy gối đầu 4 phép cộng
double dot_unroll4(const double *a, const double *b, int n) {
    double s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0;
    int i = 0;
    for (; i <= n - 4; i += 4) {
        s1 += a[i] * b[i];
        s2 += a[i + 1] * b[i + 1];
        s3 += a[i + 2] * b[i + 2];
        s4 += a[i + 3] * b[i + 3];
    }
    for (; i < n; i++) s1 += a[i] * b[i]; // xử lý phần dư nếu n không chia hết cho 4
    return (s1 + s2) + (s3 + s4);
}
```

---

## 5. Những phần trong file `.c` bạn có thể bỏ qua
- **Dòng 5–37 (`rdtsc`, `NOINLINE`):** Bộ đếm chu kỳ CPU và macro chặn inline.
- **Dòng 73–128 (`main`):** Cấp phát mảng, vòng lặp warm-up, gọi lặp `REPS = 5000` lần để lấy trung bình chu kỳ ổn định.

---

## 6. Cách đọc kết quả & chạy lại

| Hạng mục cần nhìn | Ý nghĩa |
| :--- | :--- |
| `cycles/run` giảm từ Unroll 1 → 2 → 4 | Chứng tỏ tách biến tổng phá được phụ thuộc dữ liệu trên Pipeline |
| Chữ số cuối cùng của `result` hơi khác | Hiện tượng **Floating-point Re-association** vì thứ tự cộng dấu phẩy động đã thay đổi |

```powershell
gcc -O2 unroll_test.c -o unroll_test.exe
.\unroll_test.exe
```
