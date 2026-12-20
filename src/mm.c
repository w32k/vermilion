#include <platform.h>
#include <mm.h>



bool mm_create_arena(arena_t* arena, size_t amountToReserve){
    (void)arena;
    (void)amountToReserve;
    return false;
}

void* mm_push_memory_from_arena(arena_t* arena, size_t size){
    (void)arena;
    (void)size;
    return NULL;
}

void mm_pop_memory_from_arena(arena_t* arena, size_t size){
    (void)arena;
    (void)size;
}

void mem_reset_arena(arena_t* arena){
    (void)arena;
}

void mm_destroy_arena(arena_t* arena){
    (void)arena;
}
