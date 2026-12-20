#ifndef MM_H_INCLUDED
#define MM_H_INCLUDED




#include <vermilion.h>

typedef struct arena {
    size_t reserved;
    size_t committed;
    size_t used;
    void* memory;
} arena_t;


bool mm_create_arena(arena_t* arena, size_t amountToReserve);
void* mm_push_memory_from_arena(arena_t* arena, size_t size);
void mm_pop_memory_from_arena(arena_t* arena, size_t size);
void mem_reset_arena(arena_t* arena);
void mm_destroy_arena(arena_t* arena);











#endif
