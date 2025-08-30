#ifndef ARENA_H
#define ARENA_H

#include "types.h"

#define PushStruct(a, T) ((T*)arena_push_align((a), sizeof(T), _Alignof(T)))

#define PushStructZero(a, T) ((T*)arena_push_align_zero((a), sizeof(T), _Alignof(T)))

#define PushArray(a, T, n) ((T*)arena_push_align((a), (sizeof(T) * (size_t)(n)), _Alignof(T)))

#define PushArrayZero(a, T, n) ((T*)arena_push_align_zero((a), (sizeof(T) * (size_t)(n)), _Alignof(T)))

typedef struct {
    u8 *base;
    usize size;
    usize head;
} Arena;

void arena_clear(Arena *arena);
void arena_init(Arena *arena, usize size);
void * arena_push_align(Arena *arena, usize size, usize align);
void * arena_push_align_zero(Arena *arena, usize size, usize align);
void arena_release(Arena *arena);

#endif
