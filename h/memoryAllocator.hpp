#ifndef memoryAllocator_hpp
#define memoryAllocator_hpp

#include "../lib/hw.h"

class memoryAllocator{

public:

    struct memoryHeader{
        memoryHeader* next = nullptr;
        uint64 size;
        bool free = true;
    };

    static void * allocate(size_t size);

    static int free(void *);

    static void initMemory();

private:

    static memoryHeader * freeMemHead;

};



#endif