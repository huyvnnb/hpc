#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

// Đọc bộ đếm chu kỳ CPU (Mục 37.2)
#if defined(_MSC_VER)
#include <intrin.h>
static inline uint64_t rdtsc(void) {
    return __rdtsc();
}
#elif defined(__x86_64__) || defined(__i386__)
static inline uint64_t rdtsc(void) {
    unsigned lo, hi;
    __asm__ __volatile__ (
        "rdtsc"
        : "=a" (lo), "=d" (hi)
    );
    return ((uint64_t)hi << 32) | lo;
}
#else
// Fallback cho ARM / Apple Silicon (đo theo nano giây)
#include <time.h>
static inline uint64_t rdtsc(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000000000ULL + (uint64_t)ts.tv_nsec;
}
#endif

// Chặn trình biên dịch inline để cô lập rõ hiệu ứng từng phiên bản
#if defined(__GNUC__) || defined(__clang__)
#define NOINLINE __attribute__((noinline))
#elif defined(_MSC_VER)
#define NOINLINE __declspec(noinline)
#else
#define NOINLINE
#endif

NOINLINE double dot_unroll1(const double *a, const double *b, int n) {
    double s = 0.0;
    for (int i = 0; i < n; i++) {
        s += a[i] * b[i];
    }
    return s;
}

NOINLINE double dot_unroll2(const double *a, const double *b, int n) {
    double s1 = 0.0, s2 = 0.0;
    int i = 0;
    for (; i <= n - 2; i += 2) {
        s1 += a[i] * b[i];
        s2 += a[i + 1] * b[i + 1];
    }
    for (; i < n; i++) s1 += a[i] * b[i]; // cleanup code
    return s1 + s2;
}

NOINLINE double dot_unroll4(const double *a, const double *b, int n) {
    double s1 = 0.0, s2 = 0.0, s3 = 0.0, s4 = 0.0;
    int i = 0;
    for (; i <= n - 4; i += 4) {
        s1 += a[i] * b[i];
        s2 += a[i + 1] * b[i + 1];
        s3 += a[i + 2] * b[i + 2];
        s4 += a[i + 3] * b[i + 3];
    }
    for (; i < n; i++) s1 += a[i] * b[i]; // cleanup code
    return (s1 + s2) + (s3 + s4);
}

// TODO: Tự viết thêm dot_unroll6, dot_unroll8, dot_unroll16 để tìm ngưỡng register spill trên CPU của bạn!

int main(void) {
    const int N = 10000;    // ~160 KB cho 2 mảng double -> vừa L2 cache để cô lập hiệu ứng pipeline
    const int REPS = 5000;

    double *a = (double *)malloc((size_t)N * sizeof(double));
    double *b = (double *)malloc((size_t)N * sizeof(double));
    if (!a || !b) {
        fprintf(stderr, "Memory allocation failed\n");
        free(a);
        free(b);
        return 1;
    }

    for (int i = 0; i < N; i++) {
        a[i] = 1.0001 + (i % 7) * 1e-5;
        b[i] = 0.9999 - (i % 5) * 1e-5;
    }

    // Warm-up cache & CPU frequency
    volatile double sink = 0.0;
    for (int r = 0; r < 200; r++) sink += dot_unroll1(a, b, N);

    uint64_t t0, t1;
    double res1 = 0.0, res2 = 0.0, res4 = 0.0;

    t0 = rdtsc();
    for (int r = 0; r < REPS; r++) {
        res1 = dot_unroll1(a, b, N);
        sink += res1;
    }
    t1 = rdtsc();
    printf("Unroll 1: %8llu cycles/run | result = %.17g\n",
           (unsigned long long)((t1 - t0) / REPS), res1);

    t0 = rdtsc();
    for (int r = 0; r < REPS; r++) {
        res2 = dot_unroll2(a, b, N);
        sink += res2;
    }
    t1 = rdtsc();
    printf("Unroll 2: %8llu cycles/run | result = %.17g\n",
           (unsigned long long)((t1 - t0) / REPS), res2);

    t0 = rdtsc();
    for (int r = 0; r < REPS; r++) {
        res4 = dot_unroll4(a, b, N);
        sink += res4;
    }
    t1 = rdtsc();
    printf("Unroll 4: %8llu cycles/run | result = %.17g\n",
           (unsigned long long)((t1 - t0) / REPS), res4);

    free(a);
    free(b);
    return 0;
}
