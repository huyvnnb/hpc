# High-Performance Computing (HPC) — Lộ trình Học & Thực hành (Cơ bản → Nâng cao)

Repository lưu trữ ghi chú lý thuyết, bài lab thực hành độc lập theo từng chuyên đề và kết quả benchmark trong quá trình học tập về **Tính toán hiệu năng cao (High-Performance Computing - HPC)**.

---

## Lộ trình tổng quan (6 Giai đoạn — 25 Labs)

Mỗi giai đoạn và bài lab được tách thành một thư mục riêng để dễ dàng biên dịch, đo đạc hiệu năng và ghi chép kết quả độc lập.

### Cấp độ 1: Cơ bản — Tối ưu trên một máy (Single-Node)

#### [01. Kiến trúc CPU & Tối ưu đơn luồng](./01-single-core-architecture/README.md)
Hiểu phần cứng CPU & bộ nhớ để tối đa hóa hiệu năng một nhân trước khi song song hóa.
- [ ] [`01-pipeline-and-unrolling/`](./01-single-core-architecture/01-pipeline-and-unrolling/README.md) — Đường ống lệnh, $n_{1/2}$, Branch Misprediction, Loop Unrolling & Register Spill *(đã có lý thuyết + code mẫu `unroll_test.c`)*
- [ ] [`02-memory-hierarchy-and-cache/`](./01-single-core-architecture/02-memory-hierarchy-and-cache/) — Memory Wall, L1/L2/L3 Cache, Spatial/Temporal Locality, Cache Blocking (Tiling), TLB
- [ ] [`03-simd-and-vectorization/`](./01-single-core-architecture/03-simd-and-vectorization/) — Auto-vectorization, Memory Alignment, AVX2/AVX-512 Intrinsics, AoS vs SoA
- [ ] [`04-roofline-and-profiling/`](./01-single-core-architecture/04-roofline-and-profiling/) — Arithmetic Intensity, Roofline Model, STREAM Bandwidth, `perf`
- [ ] [`05-floating-point-and-numerical/`](./01-single-core-architecture/05-floating-point-and-numerical/) — IEEE 754, Re-association, Rounding Error, Kahan Summation

#### [02. Lập trình song song bộ nhớ dùng chung (Shared Memory)](./02-shared-memory-parallelism/README.md)
Khai thác toàn bộ các nhân CPU trên cùng một node.
- [ ] [`01-threads-and-false-sharing/`](./02-shared-memory-parallelism/01-threads-and-false-sharing/) — `pthreads`/`std::thread`, Race Condition, Cache Coherence & False Sharing
- [ ] [`02-openmp-basics/`](./02-shared-memory-parallelism/02-openmp-basics/) — OpenMP `parallel`, `for`, `reduction`, Scheduling (`static`/`dynamic`/`guided`)
- [ ] [`03-openmp-tasks-and-sync/`](./02-shared-memory-parallelism/03-openmp-tasks-and-sync/) — Đồng bộ hóa (`critical`/`atomic`/`barrier`) & OpenMP Tasks
- [ ] [`04-numa-and-affinity/`](./02-shared-memory-parallelism/04-numa-and-affinity/) — Kiến trúc NUMA, First-Touch Policy, Thread Pinning

---

### Cấp độ 2: Trung cấp — Đa máy (Cluster) & Tăng tốc GPU

#### [03. Lập trình song song bộ nhớ phân tán (MPI)](./03-distributed-memory-mpi/README.md)
Mở rộng bài toán ra nhiều node kết nối qua mạng.
- [ ] [`01-mpi-basics-and-p2p/`](./03-distributed-memory-mpi/01-mpi-basics-and-p2p/) — Rank/Size, Blocking & Non-blocking Send/Recv, Deadlock, Ping-Pong Latency/Bandwidth
- [ ] [`02-mpi-collectives/`](./03-distributed-memory-mpi/02-mpi-collectives/) — `Bcast`, `Scatter`, `Gather`, `Reduce`, `Allreduce`, `Alltoall`
- [ ] [`03-domain-decomposition-halo/`](./03-distributed-memory-mpi/03-domain-decomposition-halo/) — Phân chia miền 1D/2D, Ghost/Halo Cells, Derived Datatypes, Overlap Comm/Comp
- [ ] [`04-mpi-io-and-rma/`](./03-distributed-memory-mpi/04-mpi-io-and-rma/) — Parallel I/O (`MPI-IO`) & One-Sided Communication (RMA)

#### [04. Lập trình GPU (CUDA)](./04-gpu-computing-cuda/README.md)
Tăng tốc tính toán với hàng nghìn luồng song song trên GPU.
- [ ] [`01-cuda-basics/`](./04-gpu-computing-cuda/01-cuda-basics/) — Grid/Block/Thread, Memory Copy, Vector Add / SAXPY, CUDA Events
- [ ] [`02-gpu-memory-optimization/`](./04-gpu-computing-cuda/02-gpu-memory-optimization/) — Global Memory Coalescing, Shared Memory & Bank Conflicts
- [ ] [`03-warp-and-reduction/`](./04-gpu-computing-cuda/03-warp-and-reduction/) — SIMT, Warp Divergence, Occupancy, Warp Shuffle & Parallel Reduction
- [ ] [`04-streams-and-async/`](./04-gpu-computing-cuda/04-streams-and-async/) — Pinned Memory, CUDA Streams & Overlap Copy/Compute

---

### Cấp độ 3: Nâng cao — Hệ thống Lai, Hạ tầng Cluster & Capstone Projects

#### [05. Lập trình lai & Hạ tầng hệ thống HPC](./05-hybrid-and-hpc-systems/README.md)
Kết hợp nhiều tầng song song và vận hành trên môi trường cluster thực tế.
- [ ] [`01-hybrid-mpi-openmp/`](./05-hybrid-and-hpc-systems/01-hybrid-mpi-openmp/) — Hybrid MPI + OpenMP, Thread Support Levels, Pinning
- [ ] [`02-hybrid-mpi-cuda/`](./05-hybrid-and-hpc-systems/02-hybrid-mpi-cuda/) — Multi-GPU với CUDA-aware MPI / NCCL
- [ ] [`03-scaling-and-modeling/`](./05-hybrid-and-hpc-systems/03-scaling-and-modeling/) — Amdahl/Gustafson, Strong & Weak Scaling, Mô hình truyền thông Hockney
- [ ] [`04-slurm-and-containers/`](./05-hybrid-and-hpc-systems/04-slurm-and-containers/) — Slurm Job Scripts, Environment Modules, Apptainer/Singularity

#### [06. Bài toán kinh điển tổng hợp (Capstone Projects)](./06-capstone-projects/README.md)
Dự án tối ưu đầu-cuối (End-to-End) kết hợp kiến thức toàn lộ trình.
- [ ] [`01-gemm-optimization/`](./06-capstone-projects/01-gemm-optimization/) — Nhân ma trận dày đặc (Naive → Tiling → AVX2 → OpenMP → CUDA)
- [ ] [`02-heat-equation-stencil/`](./06-capstone-projects/02-heat-equation-stencil/) — Stencil 2D/3D (Spatial/Temporal Blocking + MPI/OpenMP)
- [ ] [`03-nbody-simulation/`](./06-capstone-projects/03-nbody-simulation/) — Mô phỏng N-Body (SoA + SIMD + OpenMP + CUDA)
- [ ] [`04-sparse-linear-solvers/`](./06-capstone-projects/04-sparse-linear-solvers/) — Ma trận thưa SpMV (CSR) & Conjugate Gradient song song

---

## Cấu trúc thư mục

```text
hpc/
├── 01-single-core-architecture/
│   ├── 01-pipeline-and-unrolling/
│   ├── 02-memory-hierarchy-and-cache/
│   ├── 03-simd-and-vectorization/
│   ├── 04-roofline-and-profiling/
│   └── 05-floating-point-and-numerical/
├── 02-shared-memory-parallelism/
│   ├── 01-threads-and-false-sharing/
│   ├── 02-openmp-basics/
│   ├── 03-openmp-tasks-and-sync/
│   └── 04-numa-and-affinity/
├── 03-distributed-memory-mpi/
│   ├── 01-mpi-basics-and-p2p/
│   ├── 02-mpi-collectives/
│   ├── 03-domain-decomposition-halo/
│   └── 04-mpi-io-and-rma/
├── 04-gpu-computing-cuda/
│   ├── 01-cuda-basics/
│   ├── 02-gpu-memory-optimization/
│   ├── 03-warp-and-reduction/
│   └── 04-streams-and-async/
├── 05-hybrid-and-hpc-systems/
│   ├── 01-hybrid-mpi-openmp/
│   ├── 02-hybrid-mpi-cuda/
│   ├── 03-scaling-and-modeling/
│   └── 04-slurm-and-containers/
├── 06-capstone-projects/
│   ├── 01-gemm-optimization/
│   ├── 02-heat-equation-stencil/
│   ├── 03-nbody-simulation/
│   └── 04-sparse-linear-solvers/
└── README.md
```

---

## Môi trường & Công cụ

Khuyến nghị thực hành trên **Linux** (hoặc **WSL2** nếu sử dụng Windows) để thuận tiện với hệ sinh thái biên dịch và profiling của HPC.

| Thành phần | Công cụ khuyến nghị |
| :--- | :--- |
| **Ngôn ngữ chính** | C / C++ (C11 / C++17+), Python (vẽ đồ thị scaling & phân tích dữ liệu) |
| **Trình biên dịch** | `gcc` / `g++`, `clang`, `nvcc` (CUDA Toolkit) |
| **Thư viện song song** | OpenMP, OpenMPI / MPICH, CUDA |
| **Build System** | `Make`, `CMake` |
| **Profiling** | `perf`, `likwid`, NVIDIA Nsight (`nsys`, `ncu`), Intel VTune |

### Lệnh biên dịch & chạy nhanh

```bash
# 1. C/C++ đơn luồng (ví dụ Lab 1.1)
gcc -O2 01-single-core-architecture/01-pipeline-and-unrolling/unroll_test.c -o unroll_test
./unroll_test

# 2. OpenMP
g++ -O3 -fopenmp main_omp.cpp -o main_omp
OMP_NUM_THREADS=4 ./main_omp

# 3. MPI
mpic++ -O3 main_mpi.cpp -o main_mpi
mpirun -np 4 ./main_mpi

# 4. CUDA
nvcc -O3 main.cu -o main_cuda
./main_cuda
```

---

## Quy tắc thực hành cho từng Lab

Trong mỗi thư mục lab, nên giữ cấu trúc gọn gàng gồm:
1. `README.md` — Tóm tắt lý thuyết, công thức, câu hỏi trọng tâm và bảng kết quả đo trên máy thật.
2. Mã nguồn (`*.c` / `*.cpp` / `*.cu`) — Mỗi kỹ thuật tối ưu nên có thể so sánh trực tiếp với phiên bản baseline.
3. Ghi chú quan sát — So sánh lý thuyết (sách) với thực nghiệm thực tế trên phần cứng của bạn (ví dụ: cờ `-O2` vs `-O3 -ffast-math`, điểm gãy register spill, ngưỡng kích thước L1/L2/L3).

---

## Tài liệu tham khảo chính

- **Sách**:
  - *Introduction to High-Performance Scientific Computing* — Victor Eijkhout *(tài liệu chính xuyên suốt lộ trình)*
  - *Introduction to High Performance Computing for Scientists and Engineers* — Georg Hager & Gerhard Wellein
  - *Programming Massively Parallel Processors: A Hands-on Approach* — Wen-mei W. Hwu, David B. Kirk, Izzat El Hajj
- **Tài liệu trực tuyến**:
  - [Algorithms for Modern Hardware — Sergey Slotin](https://en.algorithmica.org/hpc/)
  - [LLNL HPC Tutorials](https://hpc.llnl.gov/documentation/tutorials)
  - [NVIDIA CUDA C++ Programming Guide](https://docs.nvidia.com/cuda/cuda-c-programming-guide/)
  - [OpenMP Specifications](https://www.openmp.org/specifications/) & [MPI Forum Documentation](https://www.mpi-forum.org/docs/)
