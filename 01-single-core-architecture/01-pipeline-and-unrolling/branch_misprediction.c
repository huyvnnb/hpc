#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

/*
 * Mo phong & Benchmark: Branch Misprediction (Du doan re nhanh sai)
 *
 * Phan 1: Mo phong duong ong (Pipeline Simulator) theo tung chu ky:
 *   - Cho thay co che speculative execution, flush pipeline khi doan sai
 *   - So sanh branch penalty voi cac do sau pipeline khac nhau (L = 5, 12, 20)
 *   - Minh hoa so do ASCII truc quan (Hit vs Misprediction Flush)
 *
 * Phan 2: Thuc nghiem tren CPU that bang rdtsc:
 *   - So sanh mang da sap xep (Sorted) vs ngau nhien (Unsorted) vs khong re nhanh (Branchless)
 *   - Quet xac suat re nhanh p = 0% -> 100% de thay duong cong hinh chu U nguoc
 *     (te nhat tai p = 50% khi du lieu ngau nhien)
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
#define FORCE_BRANCH_BARRIER() __asm__ __volatile__ ("" : : : "memory")
#elif defined(_MSC_VER)
#define NOINLINE __declspec(noinline)
#define FORCE_BRANCH_BARRIER()
#else
#define NOINLINE
#define FORCE_BRANCH_BARRIER()
#endif

/* =========================================================================
 * PHAN 1: MO PHONG DUONG ONG (PIPELINE SIMULATOR)
 * ========================================================================= */

typedef enum {
    PRED_ALWAYS_NOT_TAKEN = 0,
    PRED_ALWAYS_TAKEN     = 1,
    PRED_TWO_BIT          = 2
} PredictorType;

typedef struct {
    int total_cycles;
    int branch_count;
    int mispredictions;
    int flushed_instructions;
    int penalty_cycles;
} SimResult;

/* In so do ASCII cho 1 duong ong 6 cong doan: IF -> ID -> EX -> MEM -> WB -> CM */
static void print_pipeline_diagram(void) {
    printf("\n--- So do ASCII: Duong ong 6 cong doan (IF ID EX MEM WB) ---\n");
    printf("Gia su lenh BR (re nhanh) duoc xac nhan ket qua tai cuoi giai doan EX (chu ky 3).\n\n");

    printf("[Truong hop A: DOAN DUNG - Predict Taken, Thuc te Taken]\n");
    printf("  Lenh            | C1  C2  C3  C4  C5  C6  C7  C8\n");
    printf("  ----------------+--------------------------------\n");
    printf("  BR (if cond)    | IF  ID  EX  MEM WB\n");
    printf("  T1 (nhanh dung) |     IF  ID  EX  MEM WB\n");
    printf("  T2 (nhanh dung) |         IF  ID  EX  MEM WB\n");
    printf("  -> Khong bi xa (flush), thong luong lien tuc (0 chu ky phat)!\n\n");

    printf("[Truong hop B: DOAN SAI - Predict Taken, Thuc te Not-Taken]\n");
    printf("  Lenh            | C1  C2  C3  C4  C5  C6  C7  C8\n");
    printf("  ----------------+--------------------------------\n");
    printf("  BR (if cond)    | IF  ID  EX  MEM WB\n");
    printf("  T1 (doan sai)   |     IF  ID  [X] <-- FLUSH\n");
    printf("  T2 (doan sai)   |         IF  [X] <-- FLUSH\n");
    printf("  N1 (nhanh dung) |             IF  ID  EX  MEM WB\n");
    printf("  N2 (nhanh dung) |                 IF  ID  EX  MEM WB\n");
    printf("  -> Mat 2 chu ky (branch penalty = so lenh bi xa truoc khi nap N1)!\n\n");
}

static SimResult simulate_pipeline(const int *outcomes, int num_branches,
                                   int instrs_per_iter, int pipe_depth,
                                   int resolve_stage, PredictorType pred_type) {
    /*
     * resolve_stage: giai doan xac nhan dieu kien re nhanh (1-indexed, vd EX).
     * Khi doan sai, (resolve_stage - 1) chu ky da nap lenh sai se bi xa sach.
     */
    int penalty = resolve_stage - 1;
    if (penalty < 1) penalty = 1;

    int two_bit_state = 2; /* 0,1 = Predict NT; 2,3 = Predict T (bat dau: Weakly Taken) */
    int total_inst = num_branches * instrs_per_iter;
    int mispred = 0;

    for (int i = 0; i < num_branches; i++) {
        int actual = outcomes[i];
        int predicted = 0;

        if (pred_type == PRED_ALWAYS_NOT_TAKEN) {
            predicted = 0;
        } else if (pred_type == PRED_ALWAYS_TAKEN) {
            predicted = 1;
        } else {
            predicted = (two_bit_state >= 2) ? 1 : 0;
            if (actual) {
                if (two_bit_state < 3) two_bit_state++;
            } else {
                if (two_bit_state > 0) two_bit_state--;
            }
        }

        if (predicted != actual) {
            mispred++;
        }
    }

    int penalty_cycles = mispred * penalty;
    /* Thoi gian ly tuong cho pipe sau pipe_depth + tong so lenh + branch penalty */
    int total_cycles = (pipe_depth - 1) + total_inst + penalty_cycles;

    SimResult r;
    r.total_cycles = total_cycles;
    r.branch_count = num_branches;
    r.mispredictions = mispred;
    r.flushed_instructions = mispred * penalty;
    r.penalty_cycles = penalty_cycles;
    return r;
}

static void run_pipeline_simulator(void) {
    printf("======================================================================\n");
    printf("  PHAN 1: MO PHONG DUONG ONG & BRANCH PENALTY (THEORY SIMULATOR)\n");
    printf("======================================================================\n");

    print_pipeline_diagram();

    const int NUM_BR = 1000;
    const int INSTRS_PER_ITER = 4; /* 3 lenh tinh toan + 1 lenh branch */
    int *pattern_sorted = (int *)malloc((size_t)NUM_BR * sizeof(int));
    int *pattern_alt    = (int *)malloc((size_t)NUM_BR * sizeof(int));
    int *pattern_random = (int *)malloc((size_t)NUM_BR * sizeof(int));
    if (!pattern_sorted || !pattern_alt || !pattern_random) {
        fprintf(stderr, "Memory allocation failed\n");
        free(pattern_sorted);
        free(pattern_alt);
        free(pattern_random);
        return;
    }

    uint32_t rng = 123456789u;
    for (int i = 0; i < NUM_BR; i++) {
        pattern_sorted[i] = (i >= NUM_BR / 2) ? 1 : 0; /* 0..0 roi 1..1 */
        pattern_alt[i]    = i % 2;                      /* 0,1,0,1,... */
        rng = rng * 1664525u + 1013904223u;
        pattern_random[i] = (int)((rng >> 31) & 1u);    /* 50% ngau nhien */
    }

    int depths[]   = { 5, 12, 20 };
    int resolves[] = { 3,  9, 15 }; /* pipe cang dai -> giai doan xac nhan cang muon */

    printf("So sanh hieu qua bo du doan tren %d nhanh (moi vong lap co %d lenh):\n\n",
           NUM_BR, INSTRS_PER_ITER);
    printf("%-11s | %-10s | %-14s | %-10s | %-10s | %-8s\n",
           "Pipeline", "Du lieu", "Bo du doan", "Doan sai", "Phat (cyc)", "CPI");
    printf("------------+------------+----------------+------------+------------+---------\n");

    const char *pred_names[] = { "Always NT", "Always T", "2-bit Counter" };
    int total_inst = NUM_BR * INSTRS_PER_ITER;

    for (int d = 0; d < 3; d++) {
        char pipe_label[32];
        snprintf(pipe_label, sizeof(pipe_label), "L=%d (p=%d)", depths[d], resolves[d] - 1);

        SimResult rs = simulate_pipeline(pattern_sorted, NUM_BR, INSTRS_PER_ITER,
                                         depths[d], resolves[d], PRED_TWO_BIT);
        SimResult rr = simulate_pipeline(pattern_random, NUM_BR, INSTRS_PER_ITER,
                                         depths[d], resolves[d], PRED_TWO_BIT);
        SimResult ra = simulate_pipeline(pattern_alt, NUM_BR, INSTRS_PER_ITER,
                                         depths[d], resolves[d], PRED_ALWAYS_TAKEN);

        printf("%-11s | %-10s | %-14s | %4d/%-5d | %10d | %7.2f\n",
               pipe_label, "Sorted", pred_names[2], rs.mispredictions, NUM_BR,
               rs.penalty_cycles, (double)rs.total_cycles / total_inst);
        printf("%-11s | %-10s | %-14s | %4d/%-5d | %10d | %7.2f\n",
               pipe_label, "Alt 0/1", pred_names[1], ra.mispredictions, NUM_BR,
               ra.penalty_cycles, (double)ra.total_cycles / total_inst);
        printf("%-11s | %-10s | %-14s | %4d/%-5d | %10d | %7.2f\n",
               pipe_label, "Random 50%", pred_names[2], rr.mispredictions, NUM_BR,
               rr.penalty_cycles, (double)rr.total_cycles / total_inst);
        printf("------------+------------+----------------+------------+------------+---------\n");
    }

    printf("=> Nhan xet: Khi duong ong sau hon (L=5 -> L=20), cung so lan doan sai ~50%%\n");
    printf("   nhung branch penalty tang manh tu 2 -> 14 chu ky/lan, day CPI tang vot!\n\n");

    free(pattern_sorted);
    free(pattern_alt);
    free(pattern_random);
}

/* =========================================================================
 * PHAN 2: THUC NGHIEM TREN CPU THAT (HARDWARE BENCHMARK)
 * ========================================================================= */

static int cmp_uint8(const void *a, const void *b) {
    int va = *(const unsigned char *)a;
    int vb = *(const unsigned char *)b;
    return va - vb;
}

/*
 * FORCE_BRANCH_BARRIER() ngan GCC chuyen nhanh if thanh lenh cmov (branchless),
 * dam bao CPU that su phai thuc hien du doan re nhanh (conditional jump).
 */
NOINLINE int64_t sum_branchy(const unsigned char *data, int n, int threshold) {
    int64_t sum = 0;
    for (int i = 0; i < n; i++) {
        if (data[i] >= threshold) {
            sum += data[i];
            FORCE_BRANCH_BARRIER();
        }
    }
    return sum;
}

NOINLINE int64_t sum_branchless(const unsigned char *data, int n, int threshold) {
    int64_t sum = 0;
    for (int i = 0; i < n; i++) {
        /* Khong co lenh nhay: dung mat na bit (-(cond) la all-1s hoac 0) */
        int mask = -((int)data[i] >= threshold);
        sum += (data[i] & mask);
    }
    return sum;
}

static void run_hardware_benchmark(void) {
    printf("======================================================================\n");
    printf("  PHAN 2: THUC NGHIEM TREN CPU THAT (HARDWARE BENCHMARK VOI RDTSC)\n");
    printf("======================================================================\n");

    const int N = 32768;   /* 32 KB -> nam gon trong L1 data cache, co lap hieu ung branch */
    const int REPS = 2000;

    unsigned char *unsorted = (unsigned char *)malloc((size_t)N);
    unsigned char *sorted   = (unsigned char *)malloc((size_t)N);
    if (!unsorted || !sorted) {
        fprintf(stderr, "Memory allocation failed\n");
        free(unsorted);
        free(sorted);
        return;
    }

    uint32_t rng = 0xC0FFEE42u;
    for (int i = 0; i < N; i++) {
        rng = rng * 1664525u + 1013904223u;
        unsorted[i] = (unsigned char)(rng >> 24); /* deu trong [0, 255] */
        sorted[i] = unsorted[i];
    }
    qsort(sorted, (size_t)N, sizeof(unsigned char), cmp_uint8);

    /* Warm-up */
    volatile int64_t sink = 0;
    for (int r = 0; r < 100; r++) {
        sink += sum_branchy(sorted, N, 128);
        sink += sum_branchless(unsorted, N, 128);
    }

    /* 2A: So sanh truc tiep tai threshold = 128 (~50% phan tu thoa man) */
    uint64_t t0, t1;
    int64_t s_sorted = 0, s_unsorted = 0, s_branchless = 0;

    t0 = rdtsc();
    for (int r = 0; r < REPS; r++) {
        s_sorted = sum_branchy(sorted, N, 128);
        sink += s_sorted;
    }
    t1 = rdtsc();
    uint64_t cyc_sorted = (t1 - t0) / REPS;

    t0 = rdtsc();
    for (int r = 0; r < REPS; r++) {
        s_unsorted = sum_branchy(unsorted, N, 128);
        sink += s_unsorted;
    }
    t1 = rdtsc();
    uint64_t cyc_unsorted = (t1 - t0) / REPS;

    t0 = rdtsc();
    for (int r = 0; r < REPS; r++) {
        s_branchless = sum_branchless(unsorted, N, 128);
        sink += s_branchless;
    }
    t1 = rdtsc();
    uint64_t cyc_branchless = (t1 - t0) / REPS;

    printf("\n[2A] N = %d phan tu (32 KB, vua L1 cache), threshold = 128 (~50%% taken):\n", N);
    printf("  - Branchy (Sorted)    : %8llu cycles/run (%.2f cyc/elem) | sum = %lld\n",
           (unsigned long long)cyc_sorted, (double)cyc_sorted / N, (long long)s_sorted);
    printf("  - Branchy (Unsorted)  : %8llu cycles/run (%.2f cyc/elem) | sum = %lld  [%.2fx cham hon]\n",
           (unsigned long long)cyc_unsorted, (double)cyc_unsorted / N, (long long)s_unsorted,
           (double)cyc_unsorted / (double)(cyc_sorted ? cyc_sorted : 1));
    printf("  - Branchless (Unsort) : %8llu cycles/run (%.2f cyc/elem) | sum = %lld  [%.2fx nhanh hon branchy]\n",
           (unsigned long long)cyc_branchless, (double)cyc_branchless / N, (long long)s_branchless,
           (double)cyc_unsorted / (double)(cyc_branchless ? cyc_branchless : 1));

    if (s_sorted != s_unsorted || s_unsorted != s_branchless) {
        fprintf(stderr, "CANH BAO: Ket qua khong khop!\n");
    }

    /* 2B: Quet xac suat nhanh dung (taken probability) tren mang Unsorted */
    int thresholds[] = { 256, 243, 230, 192, 128, 64, 26, 13, 0 };
    const char *labels[] = { "~0%", "~5%", "~10%", "~25%", "~50%", "~75%", "~90%", "~95%", "100%" };
    int num_t = (int)(sizeof(thresholds) / sizeof(thresholds[0]));

    printf("\n[2B] Quet xac suat re nhanh tren mang NGAU NHIEN (Unsorted):\n");
    printf("  %-8s | %-9s | %-12s | %-10s | %s\n",
           "Ti le T", "Threshold", "Cycles/run", "Cyc/elem", "Bieu do");
    printf("  ---------+-----------+--------------+------------+------------------------------\n");

    uint64_t times[9];
    uint64_t max_cyc = 1;
    for (int k = 0; k < num_t; k++) {
        t0 = rdtsc();
        for (int r = 0; r < REPS; r++) {
            sink += sum_branchy(unsorted, N, thresholds[k]);
        }
        t1 = rdtsc();
        times[k] = (t1 - t0) / REPS;
        if (times[k] > max_cyc) max_cyc = times[k];
    }

    for (int k = 0; k < num_t; k++) {
        int bar_len = (int)((double)times[k] / (double)max_cyc * 30.0);
        char bar[32];
        memset(bar, '#', (size_t)bar_len);
        bar[bar_len] = '\0';
        printf("  %-8s | %9d | %12llu | %10.2f | %s\n",
               labels[k], thresholds[k], (unsigned long long)times[k],
               (double)times[k] / N, bar);
    }

    printf("\n=> Nhan xet: Khi xac suat re nhanh gan 0%% hoac 100%%, CPU doan dung gan nhu tuyet doi.\n");
    printf("   Dinh thoi gian nam tai ~50%% vi CPU khong the doan duoc quy luat ngau nhien.\n");

    free(unsorted);
    free(sorted);
}

int main(void) {
    run_pipeline_simulator();
    run_hardware_benchmark();
    return 0;
}
