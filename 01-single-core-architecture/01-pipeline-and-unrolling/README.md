# Lab 1.1: Đường ống lệnh (Instruction Pipeline), Branch Misprediction & Loop Unrolling

> Tài liệu tham khảo chính: Victor Eijkhout, *Introduction to High-Performance Scientific Computing* — Mục 1.2, Mục 1.7.2, Bảng 1.2 và Mục 37.2.

---

## 1. Lý thuyết cốt lõi

### 1.1. Đường ống lệnh (Instruction Pipeline) và thông số $n_{1/2}$

- **Cơ chế hoạt động**: Một phép toán (như phép cộng dấu phẩy động) được chia thành nhiều công đoạn nhỏ có phần cứng riêng — ví dụ 6 công đoạn:
  1. Giải mã lệnh (Decode)
  2. Nạp toán hạng vào thanh ghi (Fetch operands)
  3. Căn chỉnh số mũ (Align exponents)
  4. Cộng phần định trị (Add mantissas)
  5. Chuẩn hóa kết quả (Normalize)
  6. Lưu kết quả (Store)

  Lệnh đầu tiên vẫn mất trọn 6 chu kỳ (**latency**) mới xong, nhưng ngay khi nó chuyển sang công đoạn 2 thì lệnh thứ hai bước vào công đoạn 1, nên kết quả thứ hai xuất hiện chỉ **1 chu kỳ** sau kết quả đầu. Chuỗi phép toán độc lập đạt thông lượng (**throughput**) tiệm cận 1 kết quả/chu kỳ.

- **Ý nghĩa của $n_{1/2}$**: Thời gian thực thi $n$ phép toán độc lập trên đường ống có dạng:
  $$t(n) = [s + \ell + n - 1]\tau = [n + n_{1/2}]\tau$$
  trong đó $\ell$ là số công đoạn, $s$ là chi phí khởi tạo ban đầu, và $\tau$ là thời gian một chu kỳ xung nhịp.
  - $n_{1/2}$ là **số lượng phép toán độc lập tối thiểu cần thiết để đường ống đạt được một nửa tốc độ tối đa**: $r(n_{1/2}) = r_\infty / 2$.

- **Tại sao đường ống ngày càng dài lại phản tác dụng?**
  Khi tần số xung nhịp tăng lên, thời gian mỗi chu kỳ $\tau$ ngắn lại, buộc nhà thiết kế chặt nhỏ công đoạn khiến pipeline sâu hơn (20+ công đoạn). Pipeline càng sâu thì $n_{1/2}$ càng lớn, đòi hỏi chương trình phải cung cấp càng nhiều lệnh độc lập cùng lúc mới lấp đầy được dây chuyền.

### 1.2. Rẽ nhánh & Dự đoán nhánh sai (Branch Misprediction)

- Khi gặp câu lệnh điều kiện (`if`) hoặc điều kiện dừng vòng lặp, CPU chưa biết chắc lệnh tiếp theo nên pipeline có nguy cơ bị dừng khựng (**stall**).
- Để không chờ, CPU dùng **thực thi suy đoán (speculative execution)**: đoán trước hướng rẽ và đẩy sẵn các lệnh tiếp theo vào pipeline.
- Nếu đoán sai (**branch misprediction**), toàn bộ lệnh đang chạy dở trên dây chuyền phải bị xả sạch (**flushed**) để nạp lại từ nhánh đúng. Thời gian mất đi gọi là **branch penalty** — pipeline càng sâu, hình phạt càng nặng.

### 1.3. Giới hạn ILP và bước ngoặt Đa nhân (Multicore)

- Chương trình thực tế hiếm khi có đủ mức độ song song cấp lệnh (**ILP — Instruction-Level Parallelism**) để nuôi pipeline quá sâu do phụ thuộc dữ liệu (data dependency), rẽ nhánh và giới hạn trình biên dịch.
- Mạch thực thi ngoài thứ tự (**out-of-order execution**) tiêu tốn nhiều transistor và điện năng; đồng thời tăng xung nhịp vấp phải **Power Wall** (nhiệt độ & công suất tỏa nhiệt).
- Vì vậy ngành bán dẫn chuyển sang **kiến trúc đa nhân (multicore)**.

---

## 2. Thực hành: Mở vòng lặp (Loop Unrolling)

### 2.1. Tại sao vòng lặp tích vô hướng làm tắc Pipeline?

```c
for (int i = 0; i < N; i++)
    s += a[i] * b[i];
```

Biến tích lũy `s` vừa bị đọc vừa bị ghi ở mọi bước lặp (**loop-carried dependency**): phép cộng ở bước `i+1` phải đợi phép cộng ở bước `i` hoàn tất và ghi xong vào `s` rồi mới chạy tiếp được, khiến pipeline bị bỏ trống giữa các chu kỳ.

Bằng cách tách thành nhiều biến tổng độc lập (`s1`, `s2`, `s3`, `s4`, ...), CPU có nhiều chuỗi cộng-nhân độc lập để đẩy gối đầu vào pipeline.

### 2.2. Ba lưu ý thực tế quan trọng

1. **Tràn thanh ghi (Register Spill)**: Mở vòng lặp quá sâu làm số biến tạm vượt quá số thanh ghi vật lý → CPU phải đẩy dữ liệu ngược ra stack/cache, khiến hiệu năng sụt giảm trở lại (ví dụ Bảng 1.2 trong sách: `6794 → 507 → 340 → 359 → 334 → 528` chu kỳ).
2. **Xử lý phần dư (Cleanup code)**: Khi `N` không chia hết cho hệ số unroll, cần vòng lặp nhỏ phía sau xử lý các phần tử dư.
3. **Thay đổi thứ tự cộng (Floating-point Re-association)**: Phép cộng dấu phẩy động không hoàn toàn có tính kết hợp ($(a+b)+c \neq a+(b+c)$ ở bit cuối). Do đó trình biên dịch C/C++ chuẩn sẽ không tự động tái kết hợp nếu không bật `-ffast-math` / `-Ofast`.

---

## 3. Cách biên dịch & chạy thí nghiệm

File mã nguồn mẫu: [`unroll_test.c`](./unroll_test.c)

```bash
# Biên dịch chuẩn (bảo toàn thứ tự phép cộng dấu phẩy động)
gcc -O2 unroll_test.c -o unroll_test
./unroll_test

# Thử nghiệm với cờ -O3 và -ffast-math để so sánh
gcc -O3 -ffast-math unroll_test.c -o unroll_test_fast
./unroll_test_fast
```

> Trên Windows (MinGW/GCC): thay `./unroll_test` bằng `.\unroll_test.exe`.

---

## 4. Nhiệm vụ mở rộng & Ghi chép kết quả

- [ ] Chạy `unroll_test.c` với `-O1`, `-O2`, `-O3`, `-O3 -ffast-math` và so sánh số chu kỳ.
- [ ] Viết thêm `dot_unroll6`, `dot_unroll8`, `dot_unroll12`, `dot_unroll16` (có thể thử tách biến tạm `temp` như Mục 1.7.2) để tìm **điểm gãy Register Spill** trên CPU của bạn.
- [ ] So sánh giá trị tổng `s` trả về giữa `dot_unroll1` và `dot_unroll4` ở độ chính xác `%.17g` để quan sát sai khác do **Re-association**.

### Kết quả đo trên máy cá nhân

| Cờ biên dịch | Unroll 1 (cycles) | Unroll 2 (cycles) | Unroll 4 (cycles) | Unroll 8 (cycles) | Ghi chú |
| :--- | :---: | :---: | :---: | :---: | :--- |
| `-O2` | — | — | — | — | |
| `-O3` | — | — | — | — | |
| `-O3 -ffast-math` | — | — | — | — | |
