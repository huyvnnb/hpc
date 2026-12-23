#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

/*
 * Lab 1.2C: Xung dot Cache Associativity (assoc.c - Muc 42.4) & TLB Miss (tlb.c - Muc 42.5)
 *
 * Phan 1 (Cache Associativity / Conflict Miss):
 *   - Truy cap dong thoi K = 16 hang trong 1 mang 2D.
 *   - Khi do dai moi hang la LUY THUA CUA 2 (vd 4096 double = 32 KB),
 *     tat ca cac hang bi anh xa vao CUNG 1 CACHE SET -> de len nhau (conflict miss)!
 *   - Chi can dem them +8 double (+64 byte = 1 cache line) vao do dai moi hang,
 *     cac hang roi vao cac cache set khac nhau -> xung dot bien mat!
 *
 * Phan 2 (TLB Miss - Page size 4 KB):
 *   - Moi trang bo nho ao (virtual page) co kich thuoc 4096 byte (4 KB).
 *   - Dung pointer chasing nhay cach dung 4096 byte qua P trang (P = 16 -> 4096 trang).
 *   - Khi P vuot qua suc chua L1 dTLB (~64 trang) va L2 STLB (~1024-1536 trang),
 *     CPU phai tra lai Page Table trong RAM -> do tre tang vot!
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

typedef struct PageNode {
    struct PageNode *next;
} PageNode;

NOINLINE PageNode *chase_pages(PageNode *start, uint64_t steps) {
    PageNode *p = start;
    for (uint64_t i = 0; i < steps; i++) {
        p = p->next;
    }
    return p;
}

/* =========================================================================
 * PHAN 1: CACHE ASSOCIATIVITY (CONFLICT MISS)
 * ========================================================================= */

/*
 * Truy cap vong tron dung K = 24 cache line (= 1.5 KB, cuc nho so voi L1 cache!).
 * - Khi khoang cach giua 2 nut lien tiep la LUY THUA CUA 2 (64 KB),
 *   ca 24 nut bi anh xa vao CUNG 1 CACHE SET (L1/L2 thuong chi co 8-16 way)
 *   -> lien tuc da nhau ra khoi L1 & L2 (conflict miss)!
 * - Chi can dem them +64 byte (+1 cache line = +8 double) vao buoc nhay,
 *   24 nut duoc rai deu ra 24 set khac nhau -> nam gon 100% trong L1 cache!
 */
static double bench_assoc_stride(unsigned char *buf, size_t count, size_t stride_bytes) {
    for (size_t i = 0; i < count; i++) {
        PageNode *cur = (PageNode *)(buf + i * stride_bytes);
        PageNode *nxt = (PageNode *)(buf + ((i + 1) % count) * stride_bytes);
        cur->next = nxt;
    }

    PageNode *start = (PageNode *)buf;
    const uint64_t STEPS = 4000000ULL;
    PageNode *volatile sink = chase_pages(start, count * 10ULL);

    uint64_t t0 = rdtsc();
    sink = chase_pages(sink, STEPS);
    uint64_t t1 = rdtsc();
    (void)sink;
    return (double)(t1 - t0) / (double)STEPS;
}

static void run_associativity_lab(void) {
    printf("========================================================================\n");
    printf("  PHAN 1: XUNG DOT CACHE ASSOCIATIVITY (assoc.c - CONFLICT MISS)\n");
    printf("  Truy cap vong tron chi 24 cache line (= 1.5 KB, nho hon L1 rat nhieu!)\n");
    printf("========================================================================\n\n");

    const size_t K = 24;                    /* > 12-way L1 va > 16-way L2 */
    const size_t BASE_STRIDE = 65536;       /* 64 KB (luy thua cua 2!) */
    const size_t PADDED_STRIDE = 65536 + 64;/* Dem them +64B (+8 double) */

    unsigned char *buf = (unsigned char *)malloc(K * PADDED_STRIDE + 64);
    if (!buf) {
        fprintf(stderr, "Memory allocation failed\n");
        return;
    }
    memset(buf, 0, K * PADDED_STRIDE + 64);

    double cyc_pow2 = bench_assoc_stride(buf, K, BASE_STRIDE);
    double cyc_pad  = bench_assoc_stride(buf, K, PADDED_STRIDE);

    printf("  - Stride = %zu byte (64 KB, luy thua 2)       : %6.2f cyc/access\n",
           BASE_STRIDE, cyc_pow2);
    printf("  - Stride = %zu byte (64 KB + 64B padding)    : %6.2f cyc/access  [%.2fx nhanh hon!]\n",
           PADDED_STRIDE, cyc_pad, cyc_pow2 / (cyc_pad > 0.0 ? cyc_pad : 1.0));
    printf("\n=> Giai thich: Tong du lieu dung chi la 1.5 KB (cuc nho), nhung khi stride\n");
    printf("   la 64 KB, ca 24 nut tranh nhau CUNG 1 set -> bi day khoi L1/L2 (conflict miss)!\n");
    printf("   Dem them +64 byte (+8 double) giup chia deu sang cac set khac -> L1 hit 100%%!\n\n");

    free(buf);
}

/* =========================================================================
 * PHAN 2: TLB MISS (NHAY TRANG NHO AO 4 KB)
 * ========================================================================= */

static void build_page_cycle(unsigned char *mem, size_t num_pages, size_t page_size) {
    size_t *perm = (size_t *)malloc(num_pages * sizeof(size_t));
    if (!perm) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
    for (size_t i = 0; i < num_pages; i++) perm[i] = i;

    uint64_t rng = 0xD1B54A32D192ED03ULL;
    for (size_t i = num_pages - 1; i > 0; i--) {
        rng ^= rng >> 12;
        rng ^= rng << 25;
        rng ^= rng >> 27;
        size_t j = (size_t)((rng * 2685821657736338717ULL) % i);
        size_t tmp = perm[i];
        perm[i] = perm[j];
        perm[j] = tmp;
    }

    /*
     * Dat moi nut o 1 offset lech 64B theo chi so trang (i % 64)*64
     * de tranh cache conflict miss, chi co lap hieu ung TLB miss!
     */
    for (size_t i = 0; i < num_pages; i++) {
        size_t off_cur = (i & 63) * 64;
        size_t off_nxt = (perm[i] & 63) * 64;
        PageNode *cur = (PageNode *)(mem + i * page_size + off_cur);
        PageNode *nxt = (PageNode *)(mem + perm[i] * page_size + off_nxt);
        cur->next = nxt;
    }
    free(perm);
}

static void run_tlb_lab(void) {
    printf("========================================================================\n");
    printf("  PHAN 2: DO NGUONG TLB MISS (tlb.c - MOI BUOC NHAY 1 TRANG 4 KB)\n");
    printf("  Moi trang chi dung 1 cache line (64B) -> tong du lieu rat nho,\n");
    printf("  nhung so TRANG ao (4 KB) tang dan se lam tran L1 dTLB va L2 STLB!\n");
    printf("========================================================================\n\n");

    const size_t PAGE_SIZE = 4096;
    const size_t page_counts[] = { 16, 32, 64, 96, 128, 256, 512, 1024, 1536, 2048, 4096 };
    const int num_tests = (int)(sizeof(page_counts) / sizeof(page_counts[0]));
    const size_t max_pages = page_counts[num_tests - 1];

    unsigned char *mem = (unsigned char *)malloc(max_pages * PAGE_SIZE);
    if (!mem) {
        fprintf(stderr, "Memory allocation failed\n");
        return;
    }
    memset(mem, 0, max_pages * PAGE_SIZE); /* cham tat ca trang de OS cap phat RAM that */

    double results[11];
    double max_c = 1.0;

    for (int t = 0; t < num_tests; t++) {
        size_t pages = page_counts[t];
        build_page_cycle(mem, pages, PAGE_SIZE);

        PageNode *start = (PageNode *)(mem + 0);
        uint64_t steps = 2000000ULL;

        PageNode *volatile sink = chase_pages(start, pages * 4ULL);
        uint64_t t0 = rdtsc();
        sink = chase_pages(sink, steps);
        uint64_t t1 = rdtsc();

        results[t] = (double)(t1 - t0) / (double)steps;
        if (results[t] > max_c) max_c = results[t];
        (void)sink;
    }

    printf("  %-10s | %-13s | %-12s | %s\n",
           "So trang", "Du lieu dung", "Cyc / access", "Bieu do do tre");
    printf("  -----------+---------------+--------------+------------------------------\n");

    for (int t = 0; t < num_tests; t++) {
        size_t pages = page_counts[t];
        size_t used_kb = (pages * 64) / 1024;
        int bar_len = (int)(results[t] / max_c * 30.0);
        if (bar_len < 1) bar_len = 1;
        char bar[32];
        memset(bar, '#', (size_t)bar_len);
        bar[bar_len] = '\0';

        printf("  %-10zu | %9zu KB  | %12.2f | %s\n",
               pages, used_kb, results[t], bar);
    }

    printf("\n=> Nhan xet: Du tong du lieu su dung chi tu 1 KB -> 256 KB (rat nho),\n");
    printf("   nhung khi so trang vuot qua L1 dTLB (~64 trang) va L2 STLB (~1024-1536 trang),\n");
    printf("   do tre nhay bac vi CPU phai tra lai bang trang (Page Table Walk)!\n");

    free(mem);
}

int main(void) {
    run_associativity_lab();
    run_tlb_lab();
    return 0;
}
