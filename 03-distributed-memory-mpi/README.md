# Giai đoạn 3 (Trung cấp): Lập trình song song bộ nhớ phân tán (MPI)

> Khi bài toán vượt quá RAM hoặc số nhân của một máy đơn lẻ, bạn phải chia nhỏ dữ liệu lên nhiều máy (nodes) và trao đổi thông điệp qua mạng bằng **MPI (Message Passing Interface)**.

## Danh sách các bài Lab

| Thư mục | Chủ đề | Khái niệm cốt lõi | Bài thực hành mục tiêu |
| :--- | :--- | :--- | :--- |
| [`01-mpi-basics-and-p2p/`](./01-mpi-basics-and-p2p/) | MPI cơ bản & Point-to-Point | `MPI_Init/Finalize`, Communicator, Rank, Size, Blocking (`Send/Recv`), Deadlock, Non-blocking (`Isend/Irecv/Wait`) | Đo độ trễ (latency) và băng thông (bandwidth) mạng bằng bài toán Ping-Pong; tạo và sửa lỗi Deadlock |
| [`02-mpi-collectives/`](./02-mpi-collectives/) | Giao tiếp tập thể (Collectives) | `MPI_Bcast`, `MPI_Scatter`, `MPI_Gather`, `MPI_Reduce`, `MPI_Allreduce`, `MPI_Alltoall`, `MPI_Barrier` | Phân tán ma trận/vector để tính tích vô hướng và nhân ma trận-vector song song |
| [`03-domain-decomposition-halo/`](./03-domain-decomposition-halo/) | Phân chia miền & Halo Exchange | 1D/2D Domain Decomposition, Ghost/Halo Cells, `MPI_Cart_create`, Derived Datatypes (`MPI_Type_vector`), Overlap Comm/Comp | Giải phương trình truyền nhiệt 1D/2D trên nhiều tiến trình, gối đầu giao tiếp biên với tính toán phần lõi |
| [`04-mpi-io-and-rma/`](./04-mpi-io-and-rma/) | MPI-IO & Giao tiếp một chiều | Parallel I/O (`MPI_File_open`, `MPI_File_write_at_all`), One-Sided RMA (`MPI_Win_create`, `Put`, `Get`) | Đọc/ghi mảng 2D phân tán song song xuống một file chung duy nhất bằng MPI-IO |

## Tiêu chí hoàn thành giai đoạn 3

- [ ] Thiết kế được sơ đồ trao đổi dữ liệu tránh **Deadlock** và giảm thiểu chi phí đồng bộ hóa.
- [ ] Biết cách che giấu độ trễ mạng (latency hiding) bằng **Non-blocking communication** (`Isend`/`Irecv`) kết hợp tính toán phần bên trong miền.
- [ ] Hiểu sự khác biệt về chi phí giao tiếp giữa phân chia 1D (theo hàng) và 2D (theo khối).
