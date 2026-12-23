# Giai đoạn 4 (Trung cấp): Lập trình tăng tốc phần cứng (GPU / CUDA)

> CPU được thiết kế để giảm độ trễ cho vài luồng phức tạp; **GPU** được thiết kế để tối đa hóa thông lượng cho hàng chục nghìn luồng đơn giản chạy song song (SIMT).

## Danh sách các bài Lab

| Thư mục | Chủ đề | Khái niệm cốt lõi | Bài thực hành mục tiêu |
| :--- | :--- | :--- | :--- |
| [`01-cuda-basics/`](./01-cuda-basics/) | CUDA nền tảng | Host vs Device, Grid/Block/Thread indexing, `cudaMalloc`/`cudaMemcpy`, Error checking, Timing với CUDA Events | Cài đặt Vector Addition & SAXPY trên GPU, đo riêng thời gian truyền dữ liệu và thời gian chạy kernel |
| [`02-gpu-memory-optimization/`](./02-gpu-memory-optimization/) | Tối ưu bộ nhớ GPU | Global Memory Coalescing, Shared Memory (`__shared__`), Bank Conflicts, Constant/Read-only Memory | Chuyển vị ma trận (Matrix Transpose) đạt băng thông gần tối đa; nhân ma trận Tiled bằng Shared Memory |
| [`03-warp-and-reduction/`](./03-warp-and-reduction/) | Tối ưu cấp Warp & Reduction | SIMT, Warp (32 threads), Warp Divergence, Occupancy, Warp Shuffle (`__shfl_down_sync`) | Cải tiến từng bước thuật toán Parallel Reduction (từ Naive → giảm Divergence → giảm Bank Conflict → Warp Shuffle) |
| [`04-streams-and-async/`](./04-streams-and-async/) | Streams & Thực thi bất đồng bộ | Pinned Memory (`cudaMallocHost`), `cudaStream_t`, `cudaMemcpyAsync`, Overlap H2D / Kernel / D2H | Chia nhỏ dữ liệu thành nhiều chunk và pipeline truyền dữ liệu song song với thực thi kernel |

## Tiêu chí hoàn thành giai đoạn 4

- [ ] Tính toán đúng cấu hình `gridDim`, `blockDim` và hiểu cách bộ nhớ GPU ánh xạ vào Warp.
- [ ] Loại bỏ được **Uncoalesced Memory Access**, **Shared Memory Bank Conflicts** và **Warp Divergence**.
- [ ] Sử dụng được NVIDIA Nsight Systems (`nsys`) hoặc Nsight Compute (`ncu`) để đọc Roofline & Occupancy của kernel.
