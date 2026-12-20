#include <platform.h>
#include <windows.h>




void* plat_reserve_memory(size_t size){
    return VirtualAlloc(NULL, size, MEM_RESERVE, PAGE_READWRITE);
}

void* plat_commit_from_reserved_memory(void* reservedMemory, size_t size){
    void* result = VirtualAlloc((void*)((uintptr_t)reservedMemory), size, MEM_COMMIT, PAGE_READWRITE);
    if(result == NULL){
        printf("failed: %lu\n", GetLastError());
    }
    return result;
}

void plat_decommit_memory(void* memory, size_t size){
    VirtualFree(memory, size, MEM_DECOMMIT);
}

void plat_release_memory(void* memory){
    // should we use MEM_DECOMMIT here too? not sure
    // TODO: future me: check if i have to do MEM_DECOMMIT here or if
    // im a sussy baka and stupid and skibdiedoforfnkj
    VirtualFree(memory, 0, MEM_RELEASE);
}


vhandle_t plat_create_thread(threadentry_t thread, void* data){
    (void)thread;
    (void)data;
    return 0;
}

int plat_get_thread_status(vhandle_t thread){
    (void)thread;
    return 0;
}

void plat_set_thread_info(vhandle_t thread, int info){
    (void)thread;
    (void)info;
}

void plat_destroy_thread(vhandle_t thread){
    (void)thread;
}

vhandle_t plat_create_lock(){
    return 0;
}

void plat_lock(vhandle_t lock){
    (void)lock;
}

void plat_unlock(vhandle_t lock){
    (void)lock;
}

void plat_destroy_lock(vhandle_t lock){
    (void)lock;
}
