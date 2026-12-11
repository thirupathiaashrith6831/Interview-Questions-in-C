#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdatomic.h>

typedef struct TaggedNode {
    int value;
    _Atomic(struct TaggedNode*) next;
} TaggedNode;

typedef struct {
    TaggedNode *ptr;
    uintptr_t tag;
} TaggedPtr;

typedef struct {
    _Atomic TaggedPtr top;
} ABASafeStack;

void aba_stack_init(ABASafeStack *s) {
    TaggedPtr init_val = { .ptr = NULL, .tag = 0 };
    atomic_init(&s->top, init_val);
}

void aba_stack_push(ABASafeStack *s, int value) {
    TaggedNode *node = malloc(sizeof(TaggedNode));
    if (!node) return;
    node->value = value;
    atomic_init(&node->next, NULL);

    TaggedPtr old_top = atomic_load_explicit(&s->top, memory_order_acquire);
    TaggedPtr new_top;

    do {
        atomic_store_explicit(&node->next, old_top.ptr, memory_order_relaxed);
        new_top.ptr = node;
        new_top.tag = old_top.tag + 1u;
    } while (!atomic_compare_exchange_weak_explicit(
        &s->top, &old_top, new_top,
        memory_order_release, memory_order_acquire));
}

bool aba_stack_pop(ABASafeStack *s, int *out_value) {
    TaggedPtr old_top = atomic_load_explicit(&s->top, memory_order_acquire);
    TaggedPtr new_top;

    do {
        if (old_top.ptr == NULL) {
            return false;
        }
        TaggedNode *next_node = atomic_load_explicit(&old_top.ptr->next, memory_order_acquire);
        new_top.ptr = next_node;
        new_top.tag = old_top.tag + 1u;
    } while (!atomic_compare_exchange_weak_explicit(
        &s->top, &old_top, new_top,
        memory_order_acq_rel, memory_order_acquire));

    *out_value = old_top.ptr->value;
    free(old_top.ptr);
    return true;
}

int main(void) {
    ABASafeStack stack;
    aba_stack_init(&stack);

    printf("--- ABA-Safe Tagged Pointer Lock-Free Stack ---\n");
    aba_stack_push(&stack, 11);
    aba_stack_push(&stack, 22);
    aba_stack_push(&stack, 33);

    int val = 0;
    while (aba_stack_pop(&stack, &val)) {
        TaggedPtr cur = atomic_load_explicit(&stack.top, memory_order_acquire);
        printf("Popped: %d | Current Tag Version: %zu\n", val, (size_t)cur.tag);
    }

    return 0;
}
