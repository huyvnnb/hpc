---
name: hpc-visual-guide
description: >-
  Tạo file Markdown hướng dẫn trực quan (<ten_file>.md) đi kèm mỗi file code C/C++/CUDA
  trong repo HPC, gồm sơ đồ luồng Mermaid, hình vẽ minh họa phần cứng (pipeline/cache/bộ nhớ),
  chỉ rõ đoạn code cốt lõi cần đọc và phần boilerplate có thể bỏ qua. Dùng mỗi khi tạo mới,
  chỉnh sửa, hoặc giải thích file .c/.cpp/.cu trong dự án HPC.
---

# HPC Visual Guide (`<basename>.md`)

Tạo file `<basename>.md` nằm cùng thư mục với `<basename>.c` (hoặc `.cpp`, `.cu`) để người học hiểu nhanh luồng chạy và bản chất phần cứng mà không phải đọc từng dòng code.

## Cấu trúc chuẩn của file `<basename>.md`

1. **Mục tiêu trong 1 câu:** File này chứng minh hiện tượng phần cứng/thuật toán nào?
2. **Tổng quan luồng chạy (Mermaid flowchart):** Vẽ sơ đồ `flowchart TD` hoặc `flowchart LR` thể hiện chương trình làm gì từ đầu đến cuối (tạo dữ liệu → warm-up → chạy các phiên bản → so sánh kết quả).
   - Lưu ý cú pháp Mermaid: đặt ngoặc kép cho nhãn có ký tự đặc biệt như dấu ngoặc đơn/vuông, ví dụ `A["Nhãn (chi tiết)"]`.
3. **Hình vẽ trực quan cơ chế bên trong:**
   - Dùng sơ đồ Mermaid hoặc hình ASCII hộp/mũi tên để minh họa rõ cơ chế (ví dụ: pipeline bị flush, cache line 64 byte, các chuỗi cộng song song, hay tách chẵn/lẻ).
4. **Chỉ cần đọc đúng mấy dòng này (Code cốt lõi):**
   - Trích dẫn 1–3 đoạn code ngắn nhất (5–15 dòng) tạo nên sự khác biệt hiệu năng, kèm chú thích tiếng Việt dễ hiểu.
5. **Những phần trong file `.c` có thể bỏ qua:**
   - Liệt kê ngắn gọn các đoạn boilerplate (`rdtsc`, `malloc`, warm-up, `NOINLINE`, in biểu đồ...) để người học không mất thời gian đọc.
6. **Cách đọc kết quả khi chạy:**
   - Nêu ngắn gọn con số cần chú ý và lệnh biên dịch/chạy lại.

## Nguyên tắc viết
- Ngắn gọn, trực quan, ưu tiên hình ảnh và bảng so sánh hơn đoạn văn dài.
- Giữ liên kết tương đối tới file code gốc (ví dụ `[branch_misprediction.c](./branch_misprediction.c)`).
- Kiểm tra lại tất cả khối `mermaid` chỉ dùng các loại biểu đồ chuẩn (`flowchart`, `sequenceDiagram`, `stateDiagram-v2`) và không có lỗi cú pháp.
