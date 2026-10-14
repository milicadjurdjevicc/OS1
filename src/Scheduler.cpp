#include "../h/Scheduler.hpp"
#include "../h/tcb.hpp"
#include "../h/RiscV.hpp"
#include "../test/printing.hpp"

void idleBody(void*){
    while (true){
        RiscV::ms_sstatus(RiscV::SSTATUS_SIE);
        thread_dispatch();
    }
}

ThreadList Scheduler::list;
tcb * Scheduler::idle = nullptr;


void Scheduler::initScheduler(){
    idle = new tcb(&idleBody, nullptr, new uint64[DEFAULT_STACK_SIZE], true, true);
}

tcb *Scheduler::get(){
    return list.get();
}

void Scheduler::put(tcb *tcb){
    list.put(tcb);
}