#ifndef tcb_hpp
#define tcb_hpp

#include "../lib/hw.h"
#include "syscall_c.hpp"
#include "memoryAllocator.hpp"
#include "Scheduler.hpp"

using Body = void (*) (void*);

class tcb {

    friend class Scheduler;

    struct Context {
        uint64 ra;
        uint64 sp;
    };

    Context context;
    uint64 timeSlice;
    void (*body)(void*);
    void* arg;
    void *stack;

    bool finished;
    bool blocked;
    bool system;

    static void contextSwitch(Context *oldContext, Context *runningContext);

    tcb(){};
    ~tcb(){

        memoryAllocator::free(stack);

    };

    static void thread_wrapper();

    tcb(Body body, void * arg, void *stack, bool put, bool system);

    static ThreadList sleeping;


public:

    static void* operator new (size_t size){
        return memoryAllocator::allocate((size+MEM_BLOCK_SIZE-1)/MEM_BLOCK_SIZE);
    }

    static void* operator new[] (size_t size){
        return memoryAllocator::allocate((size+MEM_BLOCK_SIZE-1)/MEM_BLOCK_SIZE);
    }

    static void operator delete(void * ptr){
        memoryAllocator::free(ptr);
    }

    static void operator delete[](void * ptr){
        memoryAllocator::free(ptr);
    }

    static uint64 counter;
    static tcb* running;

    static void dispatch();

    static int createThread(thread_t *handle, Body body, void *arg, void *stack, bool put, bool system);

    uint64 getTimeSlice(){
        return timeSlice;
    }


    void setFinished(bool b) {
        finished = b;
    }

    bool getFinished(){
        return finished;
    }

    void setBlocked(bool b){
        blocked = b;
    }

    bool getBlocked(){
        return blocked;
    }

    static int sleep(time_t time);

    static int decreaseSleep();

    time_t toSleep;
};

#endif