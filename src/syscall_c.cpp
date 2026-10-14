#include "../h/syscall_c.hpp"
#include "../test/printing.hpp"
#include "../h/tcb.hpp"


void* mem_alloc(size_t size){

    __asm__ volatile ("mv a1, %0" :: "r" (size));
    __asm__ volatile ("mv a0, %0" :: "r" (0x01));

    __asm__ volatile ("ecall");

    void * volatile ret;
    __asm__ volatile ("mv %0, a0" : "=r" (ret));

    return ret;

}

int mem_free(void* ptr){

    __asm__ volatile ("mv a1, %0" :: "r" (ptr));
    __asm__ volatile ("mv a0, %0" :: "r" (0x02));

    __asm__ volatile ("ecall");

    int volatile ret;
    __asm__ volatile ("mv %0, a0":"=r"(ret));
    return ret;
}

int thread_create(thread_t* handle,void(*body)(void*),void* arg){

    //treba da alocira stek
    uint64 * stack = nullptr;

    if (body) {
        stack = new uint64[DEFAULT_STACK_SIZE];

        if (!stack) return -1;
    }

    //treba da stavi argumente na stek (vec su tamo, ali treba da ih pomeri da bi stavio kod sistemskog poziva

    __asm__ volatile ("mv a6, %0"::"r"(handle));
    __asm__ volatile ("mv a7, %0" :: "r" (body));
    __asm__ volatile ("mv a2, %0" :: "r" (arg));
    __asm__ volatile ("mv a1, %0" :: "r" (stack));
    __asm__ volatile ("mv a0, %0" :: "r" (0x11));

    __asm__ volatile ("ecall");


    //treba da u handle postavi povratnu vrednost funkcije i proveri da li je uspesno kreirana nit

    if (!handle) return -2;

   return 0;

}

int thread_exit(){

    int volatile ret;

    __asm__ volatile ("mv a0, %0" :: "r" (0x12));

    __asm__ volatile ("ecall");

    __asm__ volatile ("mv %0, a0" : "=r" (ret));

    return ret;
}

void thread_dispatch(){

    __asm__ volatile ("mv a0, %0" :: "r" (0x13));

    __asm__ volatile ("ecall");

}

int sem_open(sem_t* handle,unsigned  init){

    //samo da pozove sistemski poziv
    __asm__ volatile ("mv a2, %0" :: "r" (handle));
    __asm__ volatile ("mv a1, %0" :: "r" (init));
    __asm__ volatile ("mv a0, %0" :: "r" (0x21));

    __asm__ volatile ("ecall");

    //proveripovratnu vrednost
    if (!handle) return -1;

    return 0;
}

int sem_close(sem_t id){

    __asm__ volatile ("mv a1, %0" :: "r" (id));
    __asm__ volatile ("mv a0, %0" :: "r" (0x22));

    __asm__ volatile ("ecall");

    return 0;
}

int sem_wait(sem_t id){

    __asm__ volatile ("mv a1, %0" :: "r" (id));
    __asm__ volatile ("mv a0, %0" :: "r" (0x23));

    __asm__ volatile ("ecall");

    int volatile ret;

    __asm__ volatile("mv %0, a0":"=r"(ret));

    return ret;
}

int sem_signal(sem_t id){

    __asm__ volatile ("mv a1, %0" :: "r" (id));
    __asm__ volatile ("mv a0, %0" :: "r" (0x24));

    __asm__ volatile ("ecall");

    return 0;
}

int sem_timedwait(sem_t id,time_t timeout){

    __asm__ volatile ("mv a2, %0" :: "r" (timeout));
    __asm__ volatile ("mv a1, %0" :: "r" (id));
    __asm__ volatile ("mv a0, %0" :: "r" (0x25));

    __asm__ volatile ("ecall");

    int volatile ret;

    __asm__ volatile("mv %0, a0":"=r"(ret));

    return ret;

}

int sem_trywait(sem_t id){

    __asm__ volatile ("mv a1, %0" :: "r" (id));
    __asm__ volatile ("mv a0, %0" :: "r" (0x26));

    __asm__ volatile ("ecall");

    int volatile ret;

    __asm__ volatile("mv %0, a0":"=r"(ret));

    return ret;
}

int time_sleep(time_t sleep_time){

    __asm__ volatile ("mv a1, %0" :: "r" (sleep_time));
    __asm__ volatile ("mv a0, %0" :: "r" (0x31));

    __asm__ volatile ("ecall");

    int volatile ret;

    __asm__ volatile("mv %0, a0":"=r"(ret));

    return ret;

}

char getc(){
    __asm__ volatile ("mv a0, %0" :: "r" (0x41));

    __asm__ volatile ("ecall");

    char volatile ret;

    __asm__ volatile("mv %0, a0":"=r"(ret));

    return ret;
}

void putc(char c){

    __asm__ volatile ("mv a1, %0"::"r"(c));
    __asm__ volatile ("mv a0, %0" :: "r" (0x42));

    __asm__ volatile ("ecall");
}