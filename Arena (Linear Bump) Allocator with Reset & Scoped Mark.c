#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <string.h>

typedef struct {
    uint8_t *buffer;
    size_t capacity;
    size_t offset;
} Arena;

static size_t align_up_size(size_t val, size_t align) {
    size_t mask = align - 1u;
    return (val + mask) & ~mask;
}

Arena* arena_create(size_t capacity) {
    Arena *a = malloc(sizeof(Arena));
    if (!a) return NULL;
    a->buffer = malloc(capacity);
    if (!a->buffer) {
        free(a);
        return NULL;
    }
    a->capacity = capacity;
    a->offset = 0;
    return a;
}

void* arena_alloc_aligned(Arena *a, size_t size, size_t align) {
    if (!a || size == 0) return NULL;
    if (align == 0 || (align & (align - 1u)) != 0) align = sizeof(void*);

    size_t aligned_offset = align_up_size(a->offset, align);
    if (aligned_offset > a->capacity || size > a->capacity - aligned_offset) {
        return NULL; // Out of arena space
    }

    void *ptr = a->buffer + aligned_offset;
    a->offset = aligned_offset + size;
    return ptr;
}

size_t arena_mark(const Arena *a) {
    return a ? a->offset : 0;
}

void arena_restore(Arena *a, size_t mark) {
    if (a && mark <= a->offset) {
        a->offset = mark;
    }
}

void arena_reset(Arena *a) {
    if (a) {
        a->offset = 0;
    }
}

void arena_destroy(Arena *a) {
    if (!a) return;
    free(a->buffer);
    free(a);
}

int main(void) {
    Arena *arena = arena_create(1024);

    printf("--- Linear Arena (Bump) Allocator ---\n");
    int *nums = arena_alloc_aligned(arena, sizeof(int) * 4, _Alignof(int));
    for (int i = 0; i < 4; i++) nums[i] = (i + 1) * 100;
    printf("Allocated 4 ints at %p (offset now: %zu)\n", (void*)nums, arena->offset);

    size_t checkpoint = arena_mark(arena);
    char *temp_str = arena_alloc_aligned(arena, 64, 16);
    snprintf(temp_str, 64, "Scoped scratch buffer data");
    printf("Temp string: '%s' (offset before restore: %zu)\n", temp_str, arena->offset);

    arena_restore(arena, checkpoint);
    printf("Restored to checkpoint -> offset: %zu\n", arena->offset);

    arena_reset(arena);
    printf("Full reset -> offset: %zu\n", arena->offset);

    arena_destroy(arena);
    return 0;
}
