#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include <string.h>

/*
 * Mo phong & Benchmark: Recursive Doubling (Nhan doi de quy)
 *
 * Phan 1: Minh hoa tung buoc (Trace) tren mang nho N = 8:
 *   - 1A: Bien doi tinh cach quang (skip-2) & tach chi so chan/le (he nhi duong cheo)
 *   - 1B: Parallel Prefix Sum (phep toan tien to song song) theo chieu sau O(log2 n)
 *   - 1C: Mo phong chi phi truy cap bo nho khi buoc nhay khac 1 (non-unit stride)
 *         tren cache line 64 byte (8 phan tu double)
 *
 * Phan 2: Thuc nghiem tren CPU that bang rdtsc:
 *   - 2A: So sanh truy hoi x[i+1] = a[i]*x[i] + b[i]:
 *         Sequential vs Skip-2 (2 chuoi doc lap) vs Recursive Doubling (full scan)
 *   - 2B: Do hieu nang truy cap mang voi stride = 1, 2, 4, 8, 16, 32
 *         de thay tac dong cua non-unit stride len cache line.
 */

#if defined(_MSC_VER)
#include <intrin.h>
static inline uint64_t rdtsc(void) {
    return __rdtsc();
}
#elif defined(__x86_64__) || defined(__i386__)
static inline uint64_t rdtsc(void) {
    unsigned lo, hi;
    __asm__ __volatile__ ("rdtsc" : "=a" (lo), "=d" (hi));
    return ((uint64_t)hi << 32) | lo;
}
#else
#include <time.h>
static inline uint64_t rdtsc(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000000000ULL + (uint64_t)ts.tv_nsec;
}
#endif

#if defined(__GNUC__) || defined(__clang__)
#define NOINLINE __attribute__((noinline))
#else
#define NOINLINE
#endif

/* =========================================================================
 * PHAN 1: MINH HOA TUNG BUOC (STEP-BY-STEP SIMULATOR)
 * ========================================================================= */

static void trace_bidiagonal_oddeven(void) {
    printf("======================================================================\n");
    printf("  PHAN 1A: BIEN DOI MA TRAN NHI DUONG CHEO & TACH CHAN/LE (N = 8)\n");
    printf("======================================================================\n");
    printf("Bai toan goc: x[0] = b[0],  x[i] = a[i]*x[i-1] + b[i]  (i = 1..7)\n\n");

    const int N = 8;
    double a[8] = { 0.0, 2.0, 1.0, 0.5, 2.0, 1.0, 0.5, 2.0 };
    double b[8] = { 1.0, 1.0, 2.0, 1.0, 0.0, 3.0, 1.0, 2.0 };
    double x_ref[8];

    x_ref[0] = b[0];
    for (int i = 1; i < N; i++) {
        x_ref[i] = a[i] * x_ref[i - 1] + b[i];
    }

    printf("Nghiem tham chieu (tinh tuan tu 8 buoc):\n  x = [");
    for (int i = 0; i < N; i++) printf("%.2f%s", x_ref[i], (i < N - 1) ? ", " : "");
    printf("]\n\n");

    printf("Buoc 1 (Khu chan -> he chi so LE, giam kich thuoc 8 -> 4):\n");
    printf("  Voi moi i le: x[i] = (a[i]*a[i-1])*x[i-2] + (a[i]*b[i-1] + b[i])\n");
    double a_odd[4], b_odd[4];
    int idx_odd[4] = { 1, 3, 5, 7 };
    for (int k = 0; k < 4; k++) {
        int i = idx_odd[k];
        if (k == 0) {
            a_odd[k] = 0.0;
            b_odd[k] = a[1] * b[0] + b[1];
            printf("  - x[1] = %.2f (tinh truc tiep tu x[0])\n", b_odd[k]);
        } else {
            a_odd[k] = a[i] * a[i - 1];
            b_odd[k] = a[i] * b[i - 1] + b[i];
            printf("  - x[%d] = (%.2f)*x[%d] + %.2f\n", i, a_odd[k], i - 2, b_odd[k]);
        }
    }

    printf("\nBuoc 2 (Giam tiep kich thuoc 4 -> 2, roi 2 -> 1 de quy):\n");
    double a_s2[2], b_s2[2];
    a_s2[0] = 0.0;
    b_s2[0] = a_odd[1] * b_odd[0] + b_odd[1]; /* x[3] */
    a_s2[1] = a_odd[3] * a_odd[2];
    b_s2[1] = a_odd[3] * b_odd[2] + b_odd[3]; /* x[7] theo x[3] */
    double x3 = b_s2[0];
    double x7 = a_s2[1] * x3 + b_s2[1];
    double x1 = b_odd[0];
    double x5 = a_odd[2] * x3 + b_odd[2];
    printf("  - Co x[3] = %.2f  ==> tinh SONG SONG x[7] = %.2f va x[5] = %.2f\n", x3, x7, x5);

    printf("\nBuoc 3 (The nguoc de tinh tat ca phan tu CHAN hoan toan SONG SONG):\n");
    double x_par[8];
    x_par[1] = x1; x_par[3] = x3; x_par[5] = x5; x_par[7] = x7;
    x_par[0] = b[0];
    for (int i = 2; i < N; i += 2) {
        x_par[i] = a[i] * x_par[i - 1] + b[i];
        printf("  - x[%d] = a[%d]*x[%d] + b[%d] = %.2f (chi phu thuoc x[%d]!)\n",
               i, i, i - 1, i, x_par[i], i - 1);
    }

    double max_err = 0.0;
    for (int i = 0; i < N; i++) {
        double err = fabs(x_par[i] - x_ref[i]);
        if (err > max_err) max_err = err;
    }
    printf("Sai so lon nhat so voi tuan tu: %.3e\n\n", max_err);
}

static void trace_parallel_prefix_sum(void) {
    printf("======================================================================\n");
    printf("  PHAN 1B: PARALLEL PREFIX SUM BANG RECURSIVE DOUBLING (N = 8)\n");
    printf("======================================================================\n");
    printf("Phep toan ket hop (+). Thay vi 7 buoc tuan tu, chi can log2(8) = 3 buoc!\n\n");

    const int N = 8;
    int buf[8]  = { 3, 1, 7, 0, 4, 1, 6, 3 };
    int next[8];

    printf("  Buoc 0 (goc)        : ");
    for (int i = 0; i < N; i++) printf("%4d", buf[i]);
    printf("   [so phep cong: 0]\n");

    int step = 1;
    int total_ops = 0;
    for (int stride = 1; stride < N; stride *= 2, step++) {
        int ops_this_step = 0;
        for (int i = 0; i < N; i++) {
            if (i >= stride) {
                next[i] = buf[i] + buf[i - stride];
                ops_this_step++;
            } else {
                next[i] = buf[i];
            }
        }
        memcpy(buf, next, sizeof(buf));
        total_ops += ops_this_step;
        printf("  Buoc %d (stride = %d) : ", step, stride);
        for (int i = 0; i < N; i++) printf("%4d", buf[i]);
        printf("   [song song %d phep cong]\n", ops_this_step);
    }

    printf("\nSo sanh do phuc tap voi N = 8:\n");
    printf("  - Tuan tu (Sequential)        : do sau (depth) = %d buoc, tong phep cong = %d\n",
           N - 1, N - 1);
    printf("  - Recursive Doubling (Scan)   : do sau (depth) = %d buoc, tong phep cong = %d\n",
           step - 1, total_ops);
    printf("  => Luu y: Recursive Doubling giam do sau tu O(n) -> O(log2 n)\n");
    printf("     nhung tong cong viec (work) tang tu O(n) -> O(n log2 n)!\n\n");
}

static void simulate_cache_line_stride(void) {
    printf("======================================================================\n");
    printf("  PHAN 1C: MO PHONG HIEU QUA CACHE LINE VOI NON-UNIT STRIDE\n");
    printf("======================================================================\n");
    printf("Gia su: sizeof(double) = 8 byte, cache line = 64 byte (chua 8 phan tu).\n");
    printf("Doc 1024 phan tu theo mau: x[i] = y[stride * i]\n\n");

    const int COUNT = 1024;
    const int LINE_ELEMS = 8; /* 64B / 8B */
    int strides[] = { 1, 2, 4, 8, 16, 32 };
    int ns = (int)(sizeof(strides) / sizeof(strides[0]));

    printf("  %-8s | %-15s | %-14s | %-14s | %-12s\n",
           "Stride", "Cache line nap", "Byte tai ve", "Byte huu ich", "Hieu suat");
    printf("  ---------+-----------------+----------------+----------------+-------------\n");

    for (int s = 0; s < ns; s++) {
        int st = strides[s];
        int last_line = -1;
        int lines_fetched = 0;

        for (int i = 0; i < COUNT; i++) {
            int idx = i * st;
            int line = idx / LINE_ELEMS;
            if (line != last_line) {
                lines_fetched++;
                last_line = line;
            }
        }

        long bytes_fetched = (long)lines_fetched * 64L;
        long bytes_useful  = (long)COUNT * 8L;
        double util = 100.0 * (double)bytes_useful / (double)bytes_fetched;

        printf("  %-8d | %15d | %14ld | %14ld | %10.1f%%\n",
               st, lines_fetched, bytes_fetched, bytes_useful, util);
    }

    printf("\n=> Nhan xet: Voi stride >= 8, moi phan tu nam tren 1 cache line rieng,\n");
    printf("   phai tai 64 byte chi de dung dung 8 byte (lang phi 87.5%% bang thong!).\n\n");
}

/* =========================================================================
 * PHAN 2: THUC NGHIEM TREN CPU THAT (HARDWARE BENCHMARK)
 * ========================================================================= */

/* 2A-1: Truy hoi tuan tu goc: x[i] = a[i]*x[i-1] + b[i] */
NOINLINE void recurrence_sequential(const double *a, const double *b,
                                    double *x, int n, double x0) {
    x[0] = x0;
    for (int i = 1; i < n; i++) {
        x[i] = a[i] * x[i - 1] + b[i];
    }
}

/*
 * 2A-2: Bien doi tinh cach quang (Skip-2):
 *   x[i]   = a[i] * x[i-1] + b[i]
 *   x[i+1] = (a[i+1]*a[i]) * x[i-1] + (a[i+1]*b[i] + b[i+1])
 * Tach thanh 2 chuoi chan/le doc lap -> tang ILP trong CPU pipeline!
 */
NOINLINE void recurrence_skip2(const double *a, const double *b,
                               double *x, int n, double x0) {
    if (n <= 0) return;
    x[0] = x0;
    if (n == 1) return;
    x[1] = a[1] * x[0] + b[1];

    double prev_even = x[0];
    double prev_odd  = x[1];
    int i = 2;
    for (; i + 1 < n; i += 2) {
        /* He so buoc nhay 2 (tinh doc lap, khong cho prev) */
        double A_even = a[i] * a[i - 1];
        double B_even = a[i] * b[i - 1] + b[i];
        double A_odd  = a[i + 1] * a[i];
        double B_odd  = a[i + 1] * b[i] + b[i + 1];

        /* 2 chuoi chan & le cap nhat song song tren pipeline */
        double cur_even = A_even * prev_even + B_even;
        double cur_odd  = A_odd  * prev_odd  + B_odd;

        x[i]     = cur_even;
        x[i + 1] = cur_odd;
        prev_even = cur_even;
        prev_odd  = cur_odd;
    }
    for (; i < n; i++) {
        x[i] = a[i] * x[i - 1] + b[i];
    }
}

/*
 * 2A-3: Recursive Doubling day du (don luong de do chi phi cong viec O(n log n)):
 *   Bieu dien moi buoc nhu ham affine f_i(x) = a_i * x + b_i.
 *   Phep hop thanh co tinh ket hop:
 *     (a2, b2) o (a1, b1) = (a2 * a1, a2 * b1 + b2)
 */
NOINLINE void recurrence_recursive_doubling(const double *a, const double *b,
                                            double *x, int n, double x0,
                                            double *pa, double *pb,
                                            double *na, double *nb) {
    /* Khoi tao ham affine cho tung vi tri */
    pa[0] = 0.0;
    pb[0] = x0;
    for (int i = 1; i < n; i++) {
        pa[i] = a[i];
        pb[i] = b[i];
    }

    double *src_a = pa, *src_b = pb;
    double *dst_a = na, *dst_b = nb;

    for (int stride = 1; stride < n; stride *= 2) {
        for (int i = 0; i < stride && i < n; i++) {
            dst_a[i] = src_a[i];
            dst_b[i] = src_b[i];
        }
        /* Vong lap nay hoan toan khong co phu thuoc du lieu giua cac i! */
        for (int i = stride; i < n; i++) {
            double ai = src_a[i];
            dst_a[i] = ai * src_a[i - stride];
            dst_b[i] = ai * src_b[i - stride] + src_b[i];
        }
        double *ta = src_a; src_a = dst_a; dst_a = ta;
        double *tb = src_b; src_b = dst_b; dst_b = tb;
    }

    for (int i = 0; i < n; i++) {
        x[i] = src_b[i];
    }
}

/* 2B: Copy / Gather voi non-unit stride: x[i] = y[stride * i] */
NOINLINE double gather_stride(const double *y, double *x, int count, int stride) {
    double acc = 0.0;
    for (int i = 0; i < count; i++) {
        double v = y[(size_t)i * (size_t)stride];
        x[i] = v;
        acc += v;
    }
    return acc;
}

static void run_hardware_benchmarks(void) {
    printf("======================================================================\n");
    printf("  PHAN 2A: BENCHMARK TRUY HOI x[i] = a[i]*x[i-1] + b[i] (DON LUONG)\n");
    printf("======================================================================\n");

    const int N = 4096;
    const int REPS = 500;
    const double X0 = 1.0;

    double *a  = (double *)malloc((size_t)N * sizeof(double));
    double *b  = (double *)malloc((size_t)N * sizeof(double));
    double *xs = (double *)malloc((size_t)N * sizeof(double));
    double *x2 = (double *)malloc((size_t)N * sizeof(double));
    double *xd = (double *)malloc((size_t)N * sizeof(double));
    double *pa = (double *)malloc((size_t)N * sizeof(double));
    double *pb = (double *)malloc((size_t)N * sizeof(double));
    double *na = (double *)malloc((size_t)N * sizeof(double));
    double *nb = (double *)malloc((size_t)N * sizeof(double));
    if (!a || !b || !xs || !x2 || !xd || !pa || !pb || !na || !nb) {
        fprintf(stderr, "Memory allocation failed\n");
        free(a); free(b); free(xs); free(x2); free(xd);
        free(pa); free(pb); free(na); free(nb);
        return;
    }

    /* Chon a[i] gan 1.0 de tranh overflow/underflow khi N lon */
    for (int i = 0; i < N; i++) {
        a[i] = 0.999 + ((i % 13) - 6) * 0.0001;
        b[i] = 0.001 * ((i % 7) + 1);
    }

    /* Warm-up */
    volatile double sink = 0.0;
    for (int r = 0; r < 50; r++) {
        recurrence_sequential(a, b, xs, N, X0);
        recurrence_skip2(a, b, x2, N, X0);
        recurrence_recursive_doubling(a, b, xd, N, X0, pa, pb, na, nb);
        sink += xs[N - 1] + x2[N - 1] + xd[N - 1];
    }

    uint64_t t0, t1;

    t0 = rdtsc();
    for (int r = 0; r < REPS; r++) {
        recurrence_sequential(a, b, xs, N, X0);
        sink += xs[N - 1];
    }
    t1 = rdtsc();
    uint64_t cyc_seq = (t1 - t0) / REPS;

    t0 = rdtsc();
    for (int r = 0; r < REPS; r++) {
        recurrence_skip2(a, b, x2, N, X0);
        sink += x2[N - 1];
    }
    t1 = rdtsc();
    uint64_t cyc_skip2 = (t1 - t0) / REPS;

    t0 = rdtsc();
    for (int r = 0; r < REPS; r++) {
        recurrence_recursive_doubling(a, b, xd, N, X0, pa, pb, na, nb);
        sink += xd[N - 1];
    }
    t1 = rdtsc();
    uint64_t cyc_rd = (t1 - t0) / REPS;

    double err_skip2 = 0.0, err_rd = 0.0;
    for (int i = 0; i < N; i++) {
        double e2 = fabs(x2[i] - xs[i]);
        double ed = fabs(xd[i] - xs[i]);
        if (e2 > err_skip2) err_skip2 = e2;
        if (ed > err_rd)    err_rd    = ed;
    }

    printf("\nN = %d (don luong, do tong thoi gian bang rdtsc):\n", N);
    printf("  - Sequential       : %8llu cyc/run (%5.2f cyc/elem) | x[N-1] = %.8f\n",
           (unsigned long long)cyc_seq, (double)cyc_seq / N, xs[N - 1]);
    printf("  - Skip-2 (chan/le) : %8llu cyc/run (%5.2f cyc/elem) | max err = %.3e  [%.2fx vs seq]\n",
           (unsigned long long)cyc_skip2, (double)cyc_skip2 / N, err_skip2,
           (double)cyc_seq / (double)(cyc_skip2 ? cyc_skip2 : 1));
    printf("  - Rec. Doubling    : %8llu cyc/run (%5.2f cyc/elem) | max err = %.3e  [%.2fx vs seq]\n",
           (unsigned long long)cyc_rd, (double)cyc_rd / N, err_rd,
           (double)cyc_seq / (double)(cyc_rd ? cyc_rd : 1));
    printf("\n=> Giai thich: Skip-2 thuong NHANH hon tren 1 core nho tang ILP cho pipeline.\n");
    printf("   Recursive Doubling chay 1 luong se CHAM hon vi tong phep tinh la O(n log n),\n");
    printf("   nhung no chi toa sang tren GPU / da nhan (nhieu core chay dong thoi O(log n) buoc)!\n\n");

    free(a); free(b); free(xs); free(x2); free(xd);
    free(pa); free(pb); free(na); free(nb);

    /* 2B: Benchmark non-unit stride tren mang lon vuot L3 cache */
    printf("======================================================================\n");
    printf("  PHAN 2B: BENCHMARK NON-UNIT STRIDE x[i] = y[stride * i] TREN RAM\n");
    printf("======================================================================\n");

    const int COUNT = 131072;   /* 131K phan tu double = 1 MB output */
    const int MAX_STRIDE = 32;
    const size_t Y_LEN = (size_t)COUNT * (size_t)MAX_STRIDE; /* 32 MB -> vuot xa L1/L2/L3 */
    const int STRIDE_REPS = 25;

    double *y = (double *)malloc(Y_LEN * sizeof(double));
    double *x = (double *)malloc((size_t)COUNT * sizeof(double));
    if (!y || !x) {
        fprintf(stderr, "Memory allocation failed\n");
        free(y);
        free(x);
        return;
    }
    for (size_t i = 0; i < Y_LEN; i++) {
        y[i] = (double)(i & 255) * 0.01;
    }

    int strides[] = { 1, 2, 4, 8, 16, 32 };
    int ns = (int)(sizeof(strides) / sizeof(strides[0]));

    printf("\nDoc %d phan tu tu mang y kich thuoc %.1f MB (vuot cache):\n\n",
           COUNT, (double)(Y_LEN * sizeof(double)) / (1024.0 * 1024.0));
    printf("  %-8s | %-12s | %-10s | %-10s | %s\n",
           "Stride", "Cycles/run", "Cyc/elem", "So voi s=1", "Bieu do");
    printf("  ---------+--------------+------------+------------+------------------------------\n");

    uint64_t scyc[6];
    uint64_t smax = 1;
    for (int s = 0; s < ns; s++) {
        /* Warm-up */
        sink += gather_stride(y, x, COUNT, strides[s]);
        t0 = rdtsc();
        for (int r = 0; r < STRIDE_REPS; r++) {
            sink += gather_stride(y, x, COUNT, strides[s]);
        }
        t1 = rdtsc();
        scyc[s] = (t1 - t0) / STRIDE_REPS;
        if (scyc[s] > smax) smax = scyc[s];
    }

    for (int s = 0; s < ns; s++) {
        int bar_len = (int)((double)scyc[s] / (double)smax * 30.0);
        char bar[32];
        memset(bar, '#', (size_t)bar_len);
        bar[bar_len] = '\0';
        printf("  %-8d | %12llu | %10.2f | %9.2fx | %s\n",
               strides[s], (unsigned long long)scyc[s],
               (double)scyc[s] / COUNT,
               (double)scyc[s] / (double)(scyc[0] ? scyc[0] : 1),
               bar);
    }

    printf("\n=> Nhan xet: Stride tang dan lam moi cache line 64 byte chi dung duoc it\n");
    printf("   phan tu hon (tu 8/8 -> 1/8) va lam giam hieu qua hardware prefetcher!\n");

    free(y);
    free(x);
}

int main(void) {
    trace_bidiagonal_oddeven();
    trace_parallel_prefix_sum();
    simulate_cache_line_stride();
    run_hardware_benchmarks();
    return 0;
}
