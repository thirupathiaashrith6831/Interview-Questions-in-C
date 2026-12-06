#include <stdio.h>
#include <stdatomic.h>
#include <stdbool.h>
#include <stdint.h>

typedef struct {
    _Atomic uint64_t seq;
    uint64_t metric_a;
    uint64_t metric_b;
} SeqLockMetrics;

void seqlock_init(SeqLockMetrics *sl) {
    atomic_init(&sl->seq, 0ULL);
    sl->metric_a = 0ULL;
    sl->metric_b = 0ULL;
}

void seqlock_write(SeqLockMetrics *sl, uint64_t a, uint64_t b) {
    uint64_t s = atomic_load_explicit(&sl->seq, memory_order_relaxed);
    // Odd sequence number marks an in-progress write
    atomic_store_explicit(&sl->seq, s + 1ULL, memory_order_release);

    sl->metric_a = a;
    sl->metric_b = b;

    // Even sequence number publishes a consistent snapshot
    atomic_store_explicit(&sl->seq, s + 2ULL, memory_order_release);
}

void seqlock_read(const SeqLockMetrics *sl, uint64_t *out_a, uint64_t *out_b, int *retries) {
    uint64_t s1, s2;
    int attempts = 0;

    do {
        attempts++;
        s1 = atomic_load_explicit(&sl->seq, memory_order_acquire);
        if (s1 & 1ULL) {
            continue; // Writer active; spin until even
        }

        uint64_t a = sl->metric_a;
        uint64_t b = sl->metric_b;

        atomic_thread_fence(memory_order_acquire);
        s2 = atomic_load_explicit(&sl->seq, memory_order_acquire);

        if (s1 == s2) {
            *out_a = a;
            *out_b = b;
            if (retries) *retries = attempts - 1;
            return;
        }
    } while (true);
}

int main(void) {
    SeqLockMetrics metrics;
    seqlock_init(&metrics);

    printf("--- Sequence Lock (Seqlock) Snapshot Engine ---\n");
    seqlock_write(&metrics, 1024ULL, 2048ULL);

    uint64_t a = 0, b = 0;
    int retries = 0;
    seqlock_read(&metrics, &a, &b, &retries);
    printf("Snapshot 1 -> A: %llu, B: %llu (Retries: %d)\n",
           (unsigned long long)a, (unsigned long long)b, retries);

    seqlock_write(&metrics, 4096ULL, 8192ULL);
    seqlock_read(&metrics, &a, &b, &retries);
    printf("Snapshot 2 -> A: %llu, B: %llu (Retries: %d)\n",
           (unsigned long long)a, (unsigned long long)b, retries);

    return 0;
}
