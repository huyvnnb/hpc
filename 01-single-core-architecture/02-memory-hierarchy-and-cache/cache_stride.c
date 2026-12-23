#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

/*
 * Lab 1.2B: Stride, Cache Line (line.c - Muc 1.7.4 & 42.3) & Ma tran Hang vs Cot
 *
 * Phan 1: Quet mang voi stride = 1..16 (co dinh so phan tu doc duoc)
 *   - Cho thay khi stride tang, so cache line 64B phai tai tang tuyen tinh
 *     cho den stride = 8 (voi double 8 byte -> moi phan tu nam rieng 1 cache line).
 *
 * Phan 2: Duyet ma tran 2D (N x N) theo HANG (Row-major) vs theo COT (Col-major)
 *   - Cung tinh tong tat ca phan tu ma tran, chi doi thu tu 2 vong lap i va j!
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

/* Phan 1: Doc dung 'count' phan tu voi buoc nhay 'stride' */
NOINLINE double sum_stride(const double *a, size_t count, size_t stride) {
    double s = 0.0;
    for (size_t i = 0; i < count; i++) {
        s += a[i * stride];
    }
    return s;
}

/* Phan 2A: Duyet theo HANG (Row-major) -> doc lien tiep trong RAM (stride = 1) */
NOINLINE double sum_row_major(const double *mat, int n) {
    double s = 0.0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            s += mat[(size_t)i * (size_t)n + (size_t)j];
        }
    }
    return s;
}

/* Phan 2B: Duyet theo COT (Col-major) -> nhay coc N phan tu moi buoc (stride = N) */
NOINLINE double sum_col_major(const double *mat, int n) {
    double s = 0.0;
    for (int j = 0; j < n; j++) {
        for (int i = 0; i < n; i++) {
            s += mat[(size_t)i * (size_t)n + (size_t)j];
        }
    }
    return s;
}

int main(void) {
    /* =====================================================================
     * PHAN 1: STRIDE 1 -> 16 (tuong ung line.c trong Eijkhout)
     * ===================================================================== */
    const size_t COUNT = 262144;       /* 262K phan tu double = 2 MB huu ich */
    const size_t MAX_STRIDE = 16;
    const size_t BUF_LEN = COUNT * MAX_STRIDE; /* 32 MB -> vuot xa L3 cache */
    const int REPS = 15;

    double *a = (double *)malloc(BUF_LEN * sizeof(double));
    if (!a) {
        fprintf(stderr, "Memory allocation failed\n");
        return 1;
    }
    for (size_t i = 0; i < BUF_LEN; i++) {
        a[i] = (double)(i & 15) * 0.1;
    }

    printf("========================================================================\n");
    printf("  PHAN 1: DO ANH HUONG CUA STRIDE LEN CACHE LINE 64 BYTE (line.c)\n");
    printf("  Doc co dinh %zu so double (2 MB huu ich) tu mang 32 MB\n", COUNT);
    printf("========================================================================\n\n");
    printf("  %-7s | %-11s | %-10s | %-10s | %s\n",
           "Stride", "Hieu suat*", "Cyc/elem", "So voi s=1", "Bieu do");
    printf("  --------+-------------+------------+------------+------------------------------\n");

    volatile double sink = 0.0;
    double cyc_per_elem[17];
    double max_c = 1.0;

    for (size_t st = 1; st <= MAX_STRIDE; st++) {
        sink += sum_stride(a, COUNT, st); /* warm-up */
        uint64_t t0 = rdtsc();
        for (int r = 0; r < REPS; r++) {
            sink += sum_stride(a, COUNT, st);
        }
        uint64_t t1 = rdtsc();
        cyc_per_elem[st] = (double)(t1 - t0) / (double)(REPS * COUNT);
        if (cyc_per_elem[st] > max_c) max_c = cyc_per_elem[st];
    }

    for (size_t st = 1; st <= MAX_STRIDE; st++) {
        double util = (st <= 8) ? (100.0 / (double)st) : 12.5;
        int bar_len = (int)(cyc_per_elem[st] / max_c * 30.0);
        if (bar_len < 1) bar_len = 1;
        char bar[32];
        memset(bar, '#', (size_t)bar_len);
        bar[bar_len] = '\0';
        printf("  %-7zu | %9.1f%%  | %10.2f | %9.2fx | %s\n",
               st, util, cyc_per_elem[st], cyc_per_elem[st] / cyc_per_elem[1], bar);
    }
    printf("  (*Hieu suat ly thuyet cua cache line 64 byte = 8 so double)\n\n");

    free(a);

    /* =====================================================================
     * PHAN 2: DUYET MA TRAN 2D THEO HANG VS THEO COT
     * ===================================================================== */
    const int N = 4096; /* 4096 x 4096 x 8B = 128 MB */
    const int MAT_REPS = 5;

    double *mat = (double *)malloc((size_t)N * (size_t)N * sizeof(double));
    if (!mat) {
        fprintf(stderr, "Matrix allocation failed\n");
        return 1;
    }
    for (size_t i = 0; i < (size_t)N * (size_t)N; i++) {
        mat[i] = 1.0;
    }

    /* Warm-up */
    sink += sum_row_major(mat, N);

    uint64_t t0, t1;
    double res_row = 0.0, res_col = 0.0;

    t0 = rdtsc();
    for (int r = 0; r < MAT_REPS; r++) {
        res_row = sum_row_major(mat, N);
        sink += res_row;
    }
    t1 = rdtsc();
    double cyc_row = (double)(t1 - t0) / (double)MAT_REPS;

    t0 = rdtsc();
    for (int r = 0; r < MAT_REPS; r++) {
        res_col = sum_col_major(mat, N);
        sink += res_col;
    }
    t1 = rdtsc();
    double cyc_col = (double)(t1 - t0) / (double)MAT_REPS;

    printf("========================================================================\n");
    printf("  PHAN 2: DUYET MA TRAN 2D %d x %d (128 MB) - HANG vs COT\n", N, N);
    printf("========================================================================\n\n");
    printf("  - Theo HANG (Row-major, stride = 1)    : %12.0f cyc (%.2f cyc/elem) | sum = %.0f\n",
           cyc_row, cyc_row / ((double)N * N), res_row);
    printf("  - Theo COT  (Col-major, stride = %4d) : %12.0f cyc (%.2f cyc/elem) | sum = %.0f  [%.2fx cham hon!]\n",
           N, cyc_col, cyc_col / ((double)N * N), res_col, cyc_col / cyc_row);
    printf("\n=> Chi doi cho 2 dong for(i) va for(j), toc do chenh lech manh vi\n");
    printf("   duyet theo hang an tron 8/8 phan tu trong cache line va kich hoat prefetcher!\n");

    free(mat);
    return 0;
}
