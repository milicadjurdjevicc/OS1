#include "../h/tcb.hpp"
#include "../h/RiscV.hpp"

uint64 tcb::counter = 0;
tcb * tcb::running = nullptr;
ThreadList tcb::sleeping;

void tcb::dispatch() {

    //treba da sacuva kontekst registara,
    RiscV::pushRegisters();
    uint64 sepc = RiscV::r_sepc();
    uint64 status = RiscV::r_sstatus();

    //stavi tekuci tcb u Scheduler (ako nije zavrsena),
    tcb * old = running;

    if (!(running->finished)&&!(running->blocked)){
        Scheduler::put(running);
    }

    else if (running->finished){
        delete running;
    }

    //dohvati novi tcb iz Scheduler-a,
    running = Scheduler::get();

    tcb* neww  = running;

    //promena konteksta
    contextSwitch(&old->context, &neww->context);


    //ucita nove registre
    RiscV::w_sstatus(status);
    RiscV::w_sepc(sepc);
    RiscV::popRegisters();

}

int tcb::createThread(thread_t *handle, Body body, void *arg, void *stack, bool put, bool system) {

    thread_t created = new tcb(body, arg, stack, put, system);

    if (!created) return -1;

    *handle = created;

    return 0;
}

void tcb::thread_wrapper() {

    RiscV::initThreadContext(running->system);

    running->body(running->arg);

    running->finished = true;

    thread_dispatch();
}

tcb::tcb(Body body, void *arg, void *stack, bool put, bool system) {

    if (put){
        context.ra = (uint64) &thread_wrapper;
        context.sp = (uint64)stack + DEFAULT_STACK_SIZE-1;
        this->stack = stack;
        Scheduler::put(this);
    }

    timeSlice = DEFAULT_TIME_SLICE;
    this->body = body;
    this->arg = arg;
    this->system = system;
    this->finished = false;
    this->blocked = false;

}

int tcb::sleep(time_t time) {
    if (time<=0) return 0;
    running->toSleep = time;
    sleeping.put(running);
    running->blocked = true;
    dispatch();
    return 0;
}

int tcb::decreaseSleep() {

    ThreadList::ThreadNode * c = sleeping.first;
    ThreadList::ThreadNode * prev = nullptr;

    while (c){
        tcb * cur = c->context;
        cur->toSleep--;
        if (cur->toSleep<=0){
            cur->blocked = false;
            cur->toSleep = 0;
            Scheduler::put(cur);

            if (c==sleeping.first){
                sleeping.first = sleeping.first->next;
            }
            if (c == sleeping.last){
                sleeping.last = prev;
            }
            if (prev){
                prev->next = c->next;
            }
        }
        else{
            prev = c;
        }
        c = c->next;
    }

    return 0;

}



