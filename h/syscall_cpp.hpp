#ifndef _syscall_cpp
#define _syscall_cpp

#include "syscall_c.hpp"
#include "tcb.hpp"

#include "BoundedBuffer.hpp"

void* operator new(size_t size);
void operator delete(void* ptr);

class Thread{

public:
    Thread(void (*body)(void*), void* arg);
    virtual ~Thread();

    int start();

    static void dispatch();
    static int sleep(time_t);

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


protected:
    Thread();
    virtual void run() {};

private:
    thread_t myHandle;
    void (*body)(void*) = nullptr;
    void* arg= nullptr;

    static void wrapper(void* thread);
};


class Semaphore{

public:
    Semaphore();
    Semaphore (unsigned init);
    virtual ~Semaphore();

    int wait();
    int signal();
    int timedWait(time_t);
    int tryWait();

private:
    sem_t myHandle;
};

class PeriodicThread : public Thread{

public:
    void terminate(){
        terminated = true;
    };

protected:
    PeriodicThread(time_t p):period(p), terminated(false){}

    virtual void periodicActivation(){};

    void run() override final{
        while (!terminated){
            time_sleep(period);
            periodicActivation();
        }
    };

private:
    time_t period;
    bool terminated;
};

class Console{

    static BoundedBuffer* inputBuffer;
    static BoundedBuffer *outputBuffer;

    static void consoleThreadFunction(void *);
    static tcb * threadHandle;

public:
    static char getc();
    static void putc(char);

    static void consoleHandler();

    static void initConsole();

};

#endif