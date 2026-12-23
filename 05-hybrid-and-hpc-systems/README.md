# Giai đoạn 5 (Nâng cao): Lập trình lai & Hạ tầng hệ thống HPC

> Trên các siêu máy tính thực tế, mỗi node có nhiều CPU đa nhân và nhiều GPU, nối với nhau qua mạng tốc độ cao (InfiniBand). Giai đoạn này kết nối tất cả các mô hình lập trình và kỹ năng vận hành cluster.

## Danh sách các bài Lab

| Thư mục | Chủ đề | Khái niệm cốt lõi | Bài thực hành mục tiêu |
| :--- | :--- | :--- | :--- |
| [`01-hybrid-mpi-openmp/`](./01-hybrid-mpi-openmp/) | Lập trình lai MPI + OpenMP | `MPI_Init_thread` (`FUNNELED`, `SERIALIZED`, `MULTIPLE`), Giảm bộ nhớ đệm Halo & số lượng rank, Process/Thread Binding | Chuyển bài toán Stencil sang Hybrid MPI+OpenMP và so sánh với Pure MPI trên nhiều tỷ lệ rank/thread |
| [`02-hybrid-mpi-cuda/`](./02-hybrid-mpi-cuda/) | Đa GPU (Multi-GPU) | CUDA-aware MPI, GPUDirect RDMA, NCCL Collectives, Ánh xạ 1 MPI Rank / 1 GPU | Chạy Halo Exchange giữa nhiều GPU hoặc Allreduce bằng MPI / NCCL |
| [`03-scaling-and-modeling/`](./03-scaling-and-modeling/) | Phân tích Scaling & Mô hình hóa | Amdahl's Law, Gustafson's Law, Strong Scaling, Weak Scaling, Parallel Efficiency, Hockney Model ($\alpha + \beta n$) | Viết script tự động benchmark từ 1 đến $P$ nhân/tiến trình và vẽ biểu đồ Speedup & Efficiency bằng Python |
| [`04-slurm-and-containers/`](./04-slurm-and-containers/) | Vận hành Cluster & Containers | Slurm (`sbatch`, `srun`, `squeue`, `sacct`), Environment Modules (`module load`), Apptainer/Singularity | Viết template Slurm job script cho Pure MPI, Hybrid và GPU job; đóng gói môi trường biên dịch bằng container |

## Tiêu chí hoàn thành giai đoạn 5

- [ ] Biết khi nào nên dùng **Hybrid MPI+OpenMP** thay cho Pure MPI.
- [ ] Phân tích được nguyên nhân suy giảm hiệu suất (Parallel Efficiency) trên đồ thị Strong/Weak Scaling.
- [ ] Tự tin viết job script nộp bài lên cluster Slurm với cấu hình pinning chuẩn xác.
