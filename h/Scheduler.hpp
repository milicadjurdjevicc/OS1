#ifndef Scheduler_hpp
#define Scheduler_hpp

#include "ThreadList.hpp"
#include "syscall_c.hpp"

class tcb;
class ThreadList;

class Scheduler{
private:

    static tcb * idle;
    static ThreadList list;

public:

    static void initScheduler();

    static tcb *get();

    static void put(tcb *tcb);

};

#endif
