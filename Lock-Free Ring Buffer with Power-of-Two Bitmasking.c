#include <stdio.h>
#include <stdatomic.h>
#include <stdbool.h>
#include <stddef.h>

#define POW2_RING_CAP 16u
#define POW2_RING_MASK (POW2_RING_CAP - 1u)

typedef struct {
    int items[POW2_RING_CAP];
    _Atomic size_t head;
    _Atomic size_t tail;
} Pow2RingBuffer;

void pow2_ring_init(Pow2RingBuffer *rb) {
    atomic_init(&rb->head, 0u);
    atomic_init(&rb->tail, 0u);
}

bool pow2_ring_push(Pow2RingBuffer *rb, int val) {
    size_t tail = atomic_load_explicit(&rb->tail, memory_order_relaxed);
    size_t head = atomic_load_explicit(&rb->head, memory_order_acquire);

    if ((tail - head) >= POW2_RING_CAP) {
        return false; // Ring buffer full
    }

    rb->items[tail & POW2_RING_MASK] = val;
    atomic_store_explicit(&rb->tail, tail + 1u, memory_order_release);
    return true;
}

bool pow2_ring_pop(Pow2RingBuffer *rb, int *out_val) {
    size_t head = atomic_load_explicit(&rb->head, memory_order_relaxed);
    size_t tail = atomic_load_explicit(&rb->tail, memory_order_acquire);

    if (head == tail) {
        return false; // Ring buffer empty
    }

    *out_val = rb->items[head & POW2_RING_MASK];
    atomic_store_explicit(&rb->head, head + 1u, memory_order_release);
    return true;
}

int main(void) {
    Pow2RingBuffer rb;
    pow2_ring_init(&rb);

    printf("--- Power-of-Two Bitmasked Ring Buffer ---\n");
    for (int i = 1; i <= 4; i++) {
        if (pow2_ring_push(&rb, i * 25)) {
            printf("Pushed: %d\n", i * 25);
        }
    }

    int val = 0;
    while (pow2_ring_pop(&rb, &val)) {
        printf("Popped: %d\n", val);
    }

    return 0;
}
