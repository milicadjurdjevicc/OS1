#include "../h/BoundedBuffer.hpp"
#include "../h/memoryAllocator.hpp"

BoundedBuffer::BoundedBuffer(size_t size, bool tw){

    this->size = size;
    occupied = 0;
    trywait = tw;
    buffer =(char*) memoryAllocator::allocate((size+MEM_BLOCK_SIZE-1)/MEM_BLOCK_SIZE);
    _sem::createSem(&itemsAvailable, 0);
    _sem::createSem(&spaceAvailable, size);

}

char BoundedBuffer::get(){

    int ret = itemsAvailable->wait();
    if (ret < 0) return EOF;
    char c = buffer[head];
    head = (head+1)%size;
    occupied--;
    spaceAvailable->signal();
    return c;

}

int BoundedBuffer::put(char c){

    if (trywait){
        int val = spaceAvailable->getValue();
        int ret = 1;
        if (val>=0) ret = spaceAvailable->wait();
        if (ret) return -1;
    }
    else{
        int ret = spaceAvailable->wait();
        if (ret) return -1;
    }
    buffer[tail] = c;
    tail = (tail+1) %size;
    occupied++;
    itemsAvailable -> signal();
    return 0;

}

BoundedBuffer::~BoundedBuffer(){

    memoryAllocator::free(buffer);
    delete spaceAvailable;
    delete itemsAvailable;

}