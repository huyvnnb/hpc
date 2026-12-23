---
description: Quy tắc học tập & tạo tài liệu trực quan cho từng file code HPC trong repo này.
---

# Quy tắc làm việc trong repo HPC

1. **Mỗi file code nguồn phải có 1 file `.md` trực quan đi kèm:**
   - Khi tạo mới hoặc sửa đáng kể bất kỳ file `.c`, `.cpp`, hoặc `.cu` nào (ví dụ `foo.c`), **luôn tạo hoặc cập nhật** file `foo.md` cùng thư mục.
   - Đọc và tuân theo quy trình của skill `hpc-visual-guide` tại `.agents/skills/hpc-visual-guide/SKILL.md`.

2. **Phong cách giải thích dễ tiếp cận (Experiment-First):**
   - Giải thích bằng tiếng Việt, ưu tiên hình vẽ trực quan (sơ đồ Mermaid + hình ASCII minh họa pipeline/cache/bộ nhớ) và ví dụ đời thường trước công thức toán.
   - Luôn chỉ rõ **5–15 dòng code cốt lõi (kernel)** mà người học cần đọc, và liệt kê rõ **phần boilerplate nào có thể bỏ qua** (như `rdtsc`, `malloc`, macro `NOINLINE`, in bảng/biểu đồ).
   - Nếu có số đo benchmark, giải thích ngắn gọn *tại sao con số lại chênh lệch như vậy*.
