# Giai đoạn 2 (Cơ bản): Lập trình song song bộ nhớ dùng chung (Shared Memory)

> Khai thác toàn bộ các nhân (cores) trên cùng một máy tính (node) sử dụng chung không gian địa chỉ bộ nhớ (RAM).

## Danh sách các bài Lab

| Thư mục | Chủ đề | Khái niệm cốt lõi | Bài thực hành mục tiêu |
| :--- | :--- | :--- | :--- |
| [`01-threads-and-false-sharing/`](./01-threads-and-false-sharing/) | Đa luồng nền tảng & False Sharing | `pthreads` / `std::thread`, Race Condition, Mutex, Atomic, Cache Coherence (MESI), False Sharing | Tái hiện lỗi False Sharing khi nhiều thread cùng ghi vào mảng liền kề và sửa bằng padding/biến cục bộ |
| [`02-openmp-basics/`](./02-openmp-basics/) | OpenMP cơ bản | `#pragma omp parallel`, `for`, `reduction`, `private`/`shared`, Scheduling (`static`, `dynamic`, `guided`) | Song song hóa tích phân số ($\pi$) và tải không đồng đều (Mandelbrot set) để so sánh các chế độ schedule |
| [`03-openmp-tasks-and-sync/`](./03-openmp-tasks-and-sync/) | Đồng bộ hóa & OpenMP Tasks | `critical`, `atomic`, `barrier`, `nowait`, `single`/`master`, Task-based parallelism (`omp task`, `depend`) | Cài đặt Fibonacci đệ quy / Merge Sort / duyệt đồ thị bằng OpenMP Tasks |
| [`04-numa-and-affinity/`](./04-numa-and-affinity/) | NUMA & Gắn kết luồng | Kiến trúc NUMA, First-Touch Policy, Thread Pinning (`OMP_PROC_BIND`, `OMP_PLACES`) | So sánh băng thông STREAM khi khởi tạo mảng tuần tự (1 luồng) so với khởi tạo song song (First-Touch) |

## Tiêu chí hoàn thành giai đoạn 2

- [ ] Viết được chương trình OpenMP không bị Data Race và không bị False Sharing.
- [ ] Chọn đúng chiến lược `schedule(...)` cho vòng lặp đều và vòng lặp mất cân bằng tải.
- [ ] Biết cách ghim luồng (thread pinning) và áp dụng **First-Touch Policy** trên hệ thống đa socket / NUMA.
