#ifndef PLATFORM_H_INCLUDED
#define PLATFORM_H_INCLUDED




#include <vermilion.h>

typedef struct thrdstatus {
    vhandle_t statusLock;
    int status;
    vhandle_t infoLock;
    int info;
} thrdstatus_t;


typedef bool (*threadentry_t)(void* data, thrdstatus_t* status);

void* plat_reserve_memory(size_t size);
void* plat_commit_from_reserved_memory(void* reservedMemory, size_t size);
void plat_decommit_memory(void* memory, size_t size);
void plat_release_memory(void* memory);

vhandle_t plat_create_thread(threadentry_t thread, void* data);
int plat_get_thread_status(vhandle_t thread);
void plat_set_thread_info(vhandle_t thread, int info);
void plat_destroy_thread(vhandle_t lock);
vhandle_t plat_create_lock();
void plat_lock(vhandle_t lock);
void plat_unlock(vhandle_t lock);
void plat_destroy_lock(vhandle_t lock);









#endif
