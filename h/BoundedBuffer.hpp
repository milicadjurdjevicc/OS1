#ifndef BoundedBuffer_hpp
#define BoundedBuffer_hpp

#include "../lib/hw.h"
#include "../h/sem.hpp"

class BoundedBuffer{

    uint64 head = 0, tail = 0;
    size_t size, occupied;
    char * buffer;
    bool trywait;

    _sem * itemsAvailable;
    _sem * spaceAvailable;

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

    char get();
    int put(char );

    BoundedBuffer(size_t size, bool tw);
    ~BoundedBuffer();

    size_t getSize(){
        return occupied;
    }

};

#endif