# Giai đoạn 6 (Nâng cao): Các bài toán kinh điển tổng hợp (Capstone Projects)

> Áp dụng toàn bộ kiến thức từ Giai đoạn 1 đến 5 vào các bài toán tính toán khoa học cốt lõi — đây là nơi thể hiện năng lực tối ưu toàn diện từ kiến trúc đơn luồng đến đa node / GPU.

## Danh sách Project

| Thư mục | Bài toán | Trọng tâm kỹ thuật | Mục tiêu hiệu năng |
| :--- | :--- | :--- | :--- |
| [`01-gemm-optimization/`](./01-gemm-optimization/) | Nhân ma trận dày đặc (GEMM) | Loop Ordering → Cache Blocking → Micro-kernel (Register Blocking + AVX2) → OpenMP → CUDA Shared Memory | Đạt ≥ 70–85% hiệu năng của OpenBLAS / cuBLAS |
| [`02-heat-equation-stencil/`](./02-heat-equation-stencil/) | Phương trình truyền nhiệt 2D/3D (Stencil) | Spatial & Temporal Blocking, OpenMP, 2D MPI Domain Decomposition, Non-blocking Halo Overlap | Đánh giá Memory Bandwidth (GB/s) và Weak Scaling trên nhiều rank |
| [`03-nbody-simulation/`](./03-nbody-simulation/) | Mô phỏng N-Body (Tương tác hấp dẫn) | SoA Layout, SIMD, Newton's 3rd Law symmetry, OpenMP, CUDA Tiled Shared Memory (nâng cao: Barnes-Hut Tree) | So sánh GFLOP/s & Interactions/sec giữa CPU và GPU |
| [`04-sparse-linear-solvers/`](./04-sparse-linear-solvers/) | Giải hệ tuyến tính thưa (SpMV & CG) | Định dạng CSR/ELLPACK, Memory-bound SpMV, Thuật toán Jacobi & Conjugate Gradient song song (OpenMP / MPI) | Phân tích Roofline cho SpMV (Arithmetic Intensity thấp) và nút cổ chai Allreduce trong CG |

## Quy trình khuyến nghị cho mỗi Project

1. **Baseline**: Viết phiên bản tuần tự chuẩn xác và kiểm tra kết quả (unit test / so sánh sai số).
2. **Profile**: Đo thời gian chạy, GFLOP/s, GB/s và xác định vị trí trên đồ thị Roofline.
3. **Iterate**: Mỗi phiên bản tối ưu đặt tên rõ ràng (`v0_naive`, `v1_tiled`, `v2_simd`, `v3_omp`, `v4_mpi`, `v5_cuda`).
4. **Report**: Ghi lại kết quả đo đạc và bài học rút ra vào `README.md` của project đó.
