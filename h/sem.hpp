#ifndef Sem_hpp
#define Sem_hpp

#include "tcb.hpp"
#include "ThreadList.hpp"

#include "../lib/mem.h"

class _sem{
public:

    static int createSem(sem_t* handle, unsigned init);

    int wait();
    int signal();
    int timedWait(time_t t);

    ~_sem();

    void decreaseSleep();

    static void decreaseSleepAll();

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

    unsigned getValue() const{
        return value;
    }

    struct SemNode{
        _sem* sem = nullptr;
        SemNode * next = nullptr;

        SemNode(_sem* s) : sem(s), next(nullptr){}
    };
private:

    static SemNode *head;
    static SemNode *tail;

    _sem(unsigned init):value(init){};

    int value;
    ThreadList blocked;

    void block();
    void unblock();

};

#endif