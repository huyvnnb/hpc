#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

/*
 * Lab 1.2A: Do nguong kich thuoc L1 / L2 / L3 Cache & RAM (Memory Wall)
 * Khong can thu vien PAPI - chi dung rdtsc cua CPU.
 *
 * Ky thuat cot loi: Pointer Chasing (duoi con tro ngau nhien)
 *   - Moi nut la 1 cache line (64 byte), tro den 1 nut ngau nhien khac tao thanh
 *     1 chu trinh don (Sattolo's algorithm) di qua dung M nut.
 *   - Do p = next[p] phu thuoc du lieu tuyet doi vao buoc truoc, CPU KHONG THE
 *     doan truoc (prefetch) hay chay goi dau -> lo ro DO TRE (latency) that su
 *     cua tung tang: L1 -> L2 -> L3 -> RAM!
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

/* Moi Node dung bang 1 Cache Line = 64 byte */
typedef struct Node {
    struct Node *next;
    uint64_t pad[7];
} Node;

/* Tao chu trinh ngau nhien duy nhat di qua dung n nut (Sattolo shuffle) */
static void build_random_cycle(Node *nodes, size_t n) {
    size_t *perm = (size_t *)malloc(n * sizeof(size_t));
    if (!perm) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
    for (size_t i = 0; i < n; i++) perm[i] = i;

    uint64_t rng = 0x9E3779B97F4A7C15ULL;
    for (size_t i = n - 1; i > 0; i--) {
        rng ^= rng >> 12;
        rng ^= rng << 25;
        rng ^= rng >> 27;
        size_t j = (size_t)((rng * 2685821657736338717ULL) % i); /* 0 <= j < i */
        size_t tmp = perm[i];
        perm[i] = perm[j];
        perm[j] = tmp;
    }

    for (size_t i = 0; i < n; i++) {
        nodes[i].next = &nodes[perm[i]];
    }
    free(perm);
}

/* Kernel cot loi: duoi con tro, khong the prefetch hay chay song song */
NOINLINE Node *chase_pointers(Node *start, uint64_t steps) {
    Node *p = start;
    /* Unroll 8 buoc de giam chi phi vong lap, nhung van giu phu thuoc p = p->next */
    uint64_t i = 0;
    for (; i + 8 <= steps; i += 8) {
        p = p->next;
        p = p->next;
        p = p->next;
        p = p->next;
        p = p->next;
        p = p->next;
        p = p->next;
        p = p->next;
    }
    for (; i < steps; i++) {
        p = p->next;
    }
    return p;
}

int main(void) {
    /* Cac kich thuoc lam viec (KB): tu 4 KB (L1) den 64 MB (RAM) */
    const size_t sizes_kb[] = {
        4, 8, 16, 32, 48, 64, 128, 256, 512, 1024,
        2048, 4096, 8192, 16384, 32768, 65536
    };
    const int num_sizes = (int)(sizeof(sizes_kb) / sizeof(sizes_kb[0]));
    const size_t max_bytes = sizes_kb[num_sizes - 1] * 1024ULL;
    const size_t max_nodes = max_bytes / sizeof(Node);

    Node *pool = (Node *)malloc(max_nodes * sizeof(Node));
    if (!pool) {
        fprintf(stderr, "Memory allocation failed (need %zu MB)\n", max_bytes / (1024 * 1024));
        return 1;
    }

    printf("========================================================================\n");
    printf("  LAB 1.2A: DO DO TRE L1 / L2 / L3 CACHE & RAM (POINTER CHASING)\n");
    printf("  sizeof(Node) = %zu byte (1 cache line)\n", sizeof(Node));
    printf("========================================================================\n\n");
    printf("  %-10s | %-12s | %-12s | %s\n",
           "Kich thuoc", "So nut (64B)", "Cyc / access", "Bieu do do tre (nhin bac thang!)");
    printf("  -----------+--------------+--------------+------------------------------\n");

    double results[16];
    double max_cyc = 1.0;

    for (int s = 0; s < num_sizes; s++) {
        size_t bytes = sizes_kb[s] * 1024ULL;
        size_t n_nodes = bytes / sizeof(Node);

        build_random_cycle(pool, n_nodes);

        /* So buoc duoi du lon de on dinh nhung van chay nhanh */
        uint64_t steps = (bytes <= 1024ULL * 1024ULL) ? 4000000ULL : 1000000ULL;

        /* Warm-up cache voi dung working set nay */
        Node *volatile sink = chase_pointers(&pool[0], n_nodes * 4ULL);

        uint64_t t0 = rdtsc();
        sink = chase_pointers(sink, steps);
        uint64_t t1 = rdtsc();

        results[s] = (double)(t1 - t0) / (double)steps;
        if (results[s] > max_cyc) max_cyc = results[s];
        (void)sink;
    }

    for (int s = 0; s < num_sizes; s++) {
        char label[32];
        if (sizes_kb[s] < 1024) {
            snprintf(label, sizeof(label), "%zu KB", sizes_kb[s]);
        } else {
            snprintf(label, sizeof(label), "%zu MB", sizes_kb[s] / 1024);
        }
        size_t n_nodes = (sizes_kb[s] * 1024ULL) / sizeof(Node);
        int bar_len = (int)(results[s] / max_cyc * 30.0);
        if (bar_len < 1) bar_len = 1;
        char bar[32];
        memset(bar, '#', (size_t)bar_len);
        bar[bar_len] = '\0';

        printf("  %-10s | %12zu | %12.2f | %s\n",
               label, n_nodes, results[s], bar);
    }

    printf("\n=> Cach doc ket qua: Moi lan so 'Cyc / access' nhay vot thanh 1 bac thang moi,\n");
    printf("   do chinh la nguong kich thuoc tran qua L1 -> L2 -> L3 -> RAM tren CPU cua ban!\n");

    free(pool);
    return 0;
}
