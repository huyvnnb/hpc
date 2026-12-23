# Hướng dẫn trực quan: `cache_stride.c`

> File mã nguồn: [`cache_stride.c`](./cache_stride.c)

## 1. Mục tiêu trong 1 câu
Chứng minh sức mạnh của **Spatial Locality (tính cục bộ không gian)**: đọc liên tiếp (`stride = 1`, duyệt ma trận theo hàng) tận dụng trọn vẹn cache line 64 byte nên **nhanh hơn gấp ~21 lần** so với nhảy cóc theo cột.

---

## 2. Luồng chạy tổng quan của chương trình

```mermaid
flowchart TD
    A["main()"] --> P1["Phần 1: Quét stride = 1..16 (tương ứng line.c)"]
    A --> P2["Phần 2: Duyệt ma trận 4096 x 4096 (128 MB)"]

    P1 --> P1A["Cố định đọc 262K số double từ mảng 32 MB"]
    P1A --> P1B["Đo cycles/elem khi stride tăng 1 -> 16"]

    P2 --> P2A["Đo sum_row_major: for(i) for(j)"]
    P2A --> P2B["Đo sum_col_major: for(j) for(i)"]
    P2B --> P2C["So sánh tốc độ chênh lệch"]
```

---

## 3. Hình vẽ trực quan: Tại sao đổi 2 dòng `for` lại chênh 21 lần?

Trong C, ma trận 2D được trải phẳng **theo từng hàng liên tiếp** trong RAM:

```text
Ma trận 4x4 trong đầu bạn:          Trong RAM thật (trải phẳng thành 1 dãy):
  [ a00  a01  a02  a03 ]            [ a00 a01 a02 a03 | a10 a11 a12 a13 | a20 ... ]
  [ a10  a11  a12  a13 ]            └──── Hàng 0 ─────┘ └──── Hàng 1 ─────┘
  [ a20  a21  a22  a23 ]
```

- **Duyệt theo HÀNG (`for i → for j`):** Đọc `a00 → a01 → a02 → a03` — đi thẳng 1 mạch qua từng "vỉ trứng 8 quả" (cache line 64 byte), ăn sạch 8/8 phần tử + bật prefetcher → **`1.57 cyc/phần tử`**.
- **Duyệt theo CỘT (`for j → for i`):** Đọc `a00 → a10 → a20 → a30` — mỗi bước nhảy cách `4096` phần tử (= 32 KB), bê nguyên vỉ 8 quả về chỉ ăn đúng **1 quả** rồi vứt 7 quả → **`33.08 cyc/phần tử` (chậm hơn 21.1×!)**.

```mermaid
flowchart LR
    R["Duyệt theo HÀNG (stride = 1)"] --> R1["Dùng 8/8 phần tử mỗi cache line"] --> R2["1.57 cyc/elem (Nhanh!)"]
    C["Duyệt theo CỘT (stride = 4096)"] --> C1["Dùng 1/8 phần tử + mất prefetcher"] --> C2["33.08 cyc/elem (Chậm 21x!)"]
```

---

## 4. Chỉ cần đọc đúng 2 hàm cốt lõi này

Hai hàm tính **cùng một tổng**, chỉ đảo ngược đúng 2 dòng `for`:

```c
// 1. Duyệt theo HÀNG (dòng 52) — NHANH
double sum_row_major(const double *mat, int n) {
    double s = 0.0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            s += mat[(size_t)i * n + j]; // j tăng 1 -> đọc sát cạnh nhau trong RAM
        }
    }
    return s;
}

// 2. Duyệt theo CỘT (dòng 63) — CHẬM 21x
double sum_col_major(const double *mat, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        for (int i = 0; i < n; i++) {
            s += mat[(size_t)i * n + j]; // i tăng 1 -> nhảy cóc n phần tử!
        }
    }
    return s;
}
```

---

## 5. Những phần trong file `.c` bạn có thể bỏ qua
- **Dòng 16–39 (`rdtsc`, `NOINLINE`):** Công cụ đo chu kỳ CPU.
- **Dòng 75–125:** Cấp phát mảng 32 MB, vòng warm-up, và vẽ thanh `###`.

---

## 6. Cách đọc kết quả & chạy lại

| Hạng mục cần nhìn | Kết quả đo mẫu | Ý nghĩa |
| :--- | :---: | :--- |
| Phần 1: `stride = 1 → 8 → 16` | `1.16 → 4.44 → 10.35 cyc` | Càng nhảy xa, hiệu suất cache line càng tụt từ `100%` xuống `12.5%` |
| Phần 2: `Row-major` vs `Col-major` | `1.57` vs `33.08 cyc` | Chỉ đổi 2 dòng `for`, chậm hơn **21.10×** |

```powershell
gcc -O2 -Wall -Wextra cache_stride.c -o cache_stride.exe
.\cache_stride.exe
```
