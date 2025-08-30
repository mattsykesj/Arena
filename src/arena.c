#define _GNU_SOURCE
#include "arena.h"
#include <sys/mman.h>
#include <string.h>
#include <stdio.h>

static inline usize align_up(usize x, usize a) {
    return (x + (a - 1)) & ~(a - 1);
}

static void *allocate_arena(usize size){
    void *base = mmap(NULL, (size_t)size, PROT_READ | PROT_WRITE,
                      MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    return (base == MAP_FAILED) ? NULL : base;
}

void arena_init(Arena *arena, usize size) {
    arena->size = size;
    arena->base = (u8*)allocate_arena(size);
    arena->head = 0;
    if (!arena->base) {
        fprintf(stderr, "arena_init: mmap failed for %zu bytes\n", (size_t)size);
        arena->size = arena->head = 0;
    }
}

void arena_clear(Arena *arena){
    arena->head = 0;
}

void *arena_push_align(Arena *arena, usize size, usize align){
    if (align == 0 || (align & (align - 1)) != 0) return NULL; // require power of two

    usize aligned_head = align_up(arena->head, align);
    if (aligned_head > arena->size || size > arena->size - aligned_head) return NULL;

    void *p = arena->base + aligned_head;   // u8* + offset
    arena->head = aligned_head + size;
    return p;
}

void *arena_push_align_zero(Arena *arena, usize size, usize align) {
    void *p = arena_push_align(arena, size, align);
    if (p) memset(p, 0, (size_t)size);
    return p;
}

void arena_release(Arena *arena) {
    if (arena->base && arena->size) {
        munmap(arena->base, (size_t)arena->size);
    }
    arena->base = NULL;
    arena->size = 0;
    arena->head = 0;
}
