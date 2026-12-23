# Hướng dẫn trực quan: `cache_assoc_tlb.c`

> File mã nguồn: [`cache_assoc_tlb.c`](./cache_assoc_tlb.c)

## 1. Mục tiêu trong 1 câu
Chứng minh 2 "cái bẫy tàng hình" dù dữ liệu **rất nhỏ** vẫn bị chậm:
1. **Cache Conflict Miss (Associativity):** Các phần tử cách nhau đúng lũy thừa của 2 bị ép chui vào cùng 1 ngăn tủ cache rồi đá nhau ra.
2. **TLB Miss:** Dữ liệu rải rác trên quá nhiều trang nhớ ảo 4 KB khiến sổ tra địa chỉ nhanh (TLB) bị tràn.

---

## 2. Luồng chạy tổng quan của chương trình

```mermaid
flowchart TD
    A["main()"] --> P1["Phần 1: Cache Associativity (assoc.c)"]
    A --> P2["Phần 2: TLB Miss (tlb.c)"]

    P1 --> A1["Đọc vòng tròn 24 nút (= 1.5 KB) cách nhau 64 KB"]
    A1 --> A2["Đệm thêm +64 byte (64 KB + 64B) rồi đo lại"]

    P2 --> T1["Mỗi bước nhảy sang 1 trang 4 KB khác nhau"]
    T1 --> T2["Tăng số trang: 16 -> 32 -> ... -> 4096 trang"]
    T2 --> T3["Quan sát độ trễ nhảy bậc khi tràn L1 dTLB và L2 STLB"]
```

---

## 3. Hình vẽ trực quan 2 hiện tượng

### Hiện tượng 1: Xung đột ngăn tủ Cache (Associativity Conflict Miss)
Hãy tưởng tượng L1 Cache giống **một tủ hồ sơ có 64 ngăn**, mỗi ngăn chỉ nhét vừa tối đa **8–12 tờ giấy** (8-way / 12-way):

```text
1) Stride = 64 KB (lũy thừa của 2):
   Cả 24 tờ giấy đều bị gán vào ĐÚNG NGĂN SỐ 0!
   Ngăn 0: [████████████] <-- ĐẦY! Nhét tờ mới vào là phải vứt tờ cũ ra (Conflict Miss)
   Ngăn 1: [            ] <-- TRỐNG KHÔNG!
   Ngăn 2: [            ] <-- TRỐNG KHÔNG!
   => Tốn ~12.91 chu kỳ / lần đọc (dù tổng chỉ có 1.5 KB!)

2) Stride = 64 KB + 64 byte (đệm thêm đúng 1 cache line):
   24 tờ giấy được chia đều vào 24 ngăn khác nhau!
   Ngăn 0: [█]   Ngăn 1: [█]   Ngăn 2: [█] ... Ngăn 23: [█]
   => Nằm gọn trong L1 Cache! Giảm xuống ~6.96 chu kỳ (nhanh hơn ~1.86×)
```

---

### Hiện tượng 2: Tràn sổ danh bạ địa chỉ (TLB Miss)
- Hệ điều hành chia RAM thành từng **trang 4 KB**. Để biết địa chỉ ảo nằm ở đâu trong RAM thật, CPU tra một cuốn **sổ danh bạ siêu nhanh gọi là TLB**.
- Nếu bạn chỉ dùng **1 chút dữ liệu** (ví dụ `64 KB`), nhưng lại **rải mỗi nơi 1 mẩu 64 byte trên 1.024 trang 4 KB khác nhau**, cuốn sổ TLB bị đầy và CPU phải chạy ra RAM tra lại mục lục (Page Table Walk)!

```mermaid
flowchart LR
    P1["16 - 96 trang (1-6 KB)"] -->|"Vừa L1 dTLB"| L1["~2.9 cyc/access"]
    P2["128 - 512 trang (8-32 KB)"] -->|"Tràn L1 dTLB -> L2 STLB"| L2["~6.8 cyc/access"]
    P3["1024 - 4096 trang (64-256 KB)"] -->|"Tràn L2 STLB -> Page Table Walk"| L3["26 - 55 cyc/access!"]
```

---

## 4. Chỉ cần đọc đúng 2 đoạn cốt lõi này

```c
// 1. Khác biệt duy nhất ở Phần 1 (dòng 94): chỉ đệm thêm +64 byte (+8 double)
const size_t BASE_STRIDE   = 65536;      // 64 KB -> tất cả rơi vào 1 set!
const size_t PADDED_STRIDE = 65536 + 64; // +1 cache line -> tản đều sang các set khác!

// 2. Phần 2 (dòng 143): mỗi nút nằm trên 1 trang 4 KB riêng, lệch 64B để tránh conflict cache
size_t off_cur = (i & 63) * 64;
PageNode *cur  = (PageNode *)(mem + i * 4096 + off_cur);
```

---

## 5. Những phần trong file `.c` bạn có thể bỏ qua
- **Dòng 22–47 (`rdtsc`, `NOINLINE`):** Công cụ đo chu kỳ CPU.
- **Dòng 53–60 (`chase_pages`):** Vòng lặp đuổi con trỏ giống hệt bài `cache_size.c`.
- **Dòng 125–156 (`build_page_cycle`):** Trộn ngẫu nhiên thứ tự các trang để chặn hardware prefetcher.

---

## 6. Cách đọc kết quả & chạy lại

| Hạng mục cần nhìn | Kết quả đo mẫu | Ý nghĩa |
| :--- | :---: | :--- |
| Phần 1: `64 KB` vs `64 KB + 64B` | `12.91` vs `6.96 cyc` | Tránh kích thước hàng là lũy thừa của 2 bằng padding `+8 double` giúp hết conflict miss |
| Phần 2: `96 → 128 → 1024 trang` | `3.1 → 6.8 → 26.1 cyc` | Lộ rõ ngưỡng tràn L1 dTLB (~96 trang) và L2 STLB (~1024 trang) |

```powershell
gcc -O2 -Wall -Wextra cache_assoc_tlb.c -o cache_assoc_tlb.exe
.\cache_assoc_tlb.exe
```
