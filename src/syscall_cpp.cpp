#include "../lib/hw.h"
#include "../h/syscall_c.hpp"
#include "../h/syscall_cpp.hpp"
#include "../lib/console.h"
#include "../test/printing.hpp"


void* operator new (size_t size){
    return mem_alloc(size);
}

void* operator new[] (size_t size){
    return mem_alloc(size);
}

void operator delete (void* ptr){
    mem_free(ptr);
}

void operator delete[] (void* ptr){
    mem_free(ptr);
}


Thread::Thread(void (*body)(void *), void *arg) {

    this->body = body;
    this->arg = arg;

}

Thread::~Thread() {

    myHandle->setFinished(true);

}

int Thread::start() {

    thread_create(&myHandle, &wrapper, this);

    if (!myHandle) return -1;

    return 0;
}

void Thread::dispatch() {

    thread_dispatch();

}

int Thread::sleep(time_t time) {

    return time_sleep(time);

}

Thread::Thread() {

}

void Thread::wrapper(void *thread) {

    Thread* running = (Thread*)thread;

    if (running->body){
        running->body(running->arg);
    }
    else{
        running->run();
    }

}

Semaphore::~Semaphore() {

    sem_close(myHandle);

}

int Semaphore::wait() {

    return sem_wait(myHandle);

}

int Semaphore::signal() {

    return sem_signal(myHandle);

}

int Semaphore::timedWait(time_t t) {

    return sem_timedwait(myHandle, t);

}

int Semaphore::tryWait() {

    return sem_trywait(myHandle);
}

Semaphore::Semaphore(unsigned int init) {

    sem_open(&myHandle, init);

}

Semaphore::Semaphore() {

    sem_open(&myHandle, 1);

}

BoundedBuffer * Console:: inputBuffer = nullptr;
BoundedBuffer * Console:: outputBuffer = nullptr;
tcb * Console:: threadHandle = nullptr;

char Console::getc() {

    //ovde se uzima iz input bafera

    if (!inputBuffer) return EOF;

    return inputBuffer->get();
}

void Console::putc(char c) {

    //ovde se stavlja u output bafer

    if (outputBuffer) outputBuffer->put(c);

}

void Console::consoleHandler() {

    //ovo se poziva iz prekidne rutine kad stigne prekid od tastature
    //pa treba da se  prebaci iz periferije u input bafer

    if (((CONSOLE_RX_STATUS_BIT & *(char*)CONSOLE_STATUS)) ){
        if (inputBuffer) {
            inputBuffer->put(*((char*)CONSOLE_RX_DATA));
        }
    }

    plic_complete(CONSOLE_IRQ);

}

void Console::initConsole() {

    inputBuffer = new BoundedBuffer(30, true);
    outputBuffer = new BoundedBuffer(30, false);

    tcb::createThread(&threadHandle, &consoleThreadFunction, nullptr, new uint64[DEFAULT_STACK_SIZE], true, true);


}

void Console::consoleThreadFunction(void *){

    //treba da vadi iz autput bafera, stavlja u registar periferije dok proziva periferiju

    while (true){

        while ((CONSOLE_TX_STATUS_BIT & *(char*)CONSOLE_STATUS)&&outputBuffer->getSize()){
            char c = outputBuffer->get();
            *(char*)CONSOLE_TX_DATA = c;

        }
        Thread::dispatch();
    }

}