# Giai đoạn 1 (Cơ bản): Kiến trúc CPU & Tối ưu đơn luồng

> Trước khi viết code song song chạy trên hàng trăm nhân, bạn cần hiểu cách **một nhân CPU đơn lẻ** thực thi lệnh và truy cập bộ nhớ. Code đơn luồng kém tối ưu thường chỉ khai thác được 5–10% sức mạnh thực sự của phần cứng.

## Danh sách các bài Lab

| Thư mục | Chủ đề | Khái niệm cốt lõi | Bài thực hành mục tiêu |
| :--- | :--- | :--- | :--- |
| [`01-pipeline-and-unrolling/`](./01-pipeline-and-unrolling/) | Đường ống lệnh & Mở vòng lặp | Instruction Pipeline, $n_{1/2}$, Branch Misprediction, ILP, Loop Unrolling, Register Spill | Đo chu kỳ CPU (`rdtsc`) cho tích vô hướng với các mức unroll 1, 2, 4, 6, 8 |
| [`02-memory-hierarchy-and-cache/`](./02-memory-hierarchy-and-cache/) | Phân cấp bộ nhớ & Cache | Memory Wall, L1/L2/L3 Cache, Cache Line, Spatial/Temporal Locality, Cache Blocking (Tiling), TLB | Đo kích thước & độ trễ L1/L2/L3 cache (Pointer Chasing / Stride access); tối ưu duyệt mảng 2D & chuyển vị ma trận |
| [`03-simd-and-vectorization/`](./03-simd-and-vectorization/) | Vector hóa (SIMD) | Data-level Parallelism, Auto-vectorization, Memory Alignment, AVX2 / AVX-512 Intrinsics, AoS vs SoA | Kiểm tra báo cáo vector hóa của compiler (`-fopt-info-vec`), viết SAXPY / Dot Product bằng AVX2 intrinsics |
| [`04-roofline-and-profiling/`](./04-roofline-and-profiling/) | Mô hình hiệu năng & Profiling | Arithmetic Intensity (FLOP/Byte), Memory-bound vs Compute-bound, Roofline Model | Đo băng thông bộ nhớ (STREAM Triad), dùng `perf stat` để đọc IPC, Cache Miss, Branch Miss |
| [`05-floating-point-and-numerical/`](./05-floating-point-and-numerical/) | Số học dấu phẩy động | IEEE 754, Rounding Error, Re-association, Catastrophic Cancellation, Kahan Summation | Quan sát sai số giữa `-O2` và `-Ofast` (`-ffast-math`), so sánh tổng ngây thơ với Kahan Summation |

## Tiêu chí hoàn thành giai đoạn 1

- [ ] Giải thích được sự khác nhau giữa **Latency** (độ trễ) và **Throughput** (thông lượng).
- [ ] Nhận diện được một đoạn code đang bị nghẽn bởi **Compute (CPU)** hay **Memory Bandwidth**.
- [ ] Biết đọc các chỉ số cơ bản từ bộ đếm phần cứng (cycles, instructions, IPC, L1/LLC cache misses, branch misses).
