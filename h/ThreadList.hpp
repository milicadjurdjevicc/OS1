#ifndef Thread_List_hpp
#define Thread_List_hpp

//#include "tcb.hpp"
//#include "../lib/mem.h"
#include "memoryAllocator.hpp"

class tcb;

class ThreadList{

public:
    struct ThreadNode{
        tcb *context;
        ThreadNode* next;

        ThreadNode(tcb * t): context(t), next(nullptr){}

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
    };

    ThreadNode *last = nullptr;

    tcb * get();
    void put(tcb * tcb);

    ThreadNode *first = nullptr;


};

#endif