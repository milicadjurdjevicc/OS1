#include "../h/sem.hpp"
#include "../test/printing.hpp"

_sem::SemNode* _sem::head = nullptr;
_sem::SemNode* _sem::tail = nullptr;

int _sem::createSem(sem_t *handle, unsigned int init) {

    _sem* created = new _sem(init);
    if (!created) return -1;
    *handle = created;
    SemNode * novi = new SemNode(*handle);

    if (!head){
        head = novi;
    }
    else{
        tail->next = novi;
    }
    tail = novi;

    return 0;

}

int _sem::wait() {

    value --;
    if (value<0){
        block();
        if (tcb::running->getBlocked()){
            tcb::running->setBlocked(false);
            return -1;
        }
    }

    return 0;

}

int _sem::signal() {

    value++;
    if (value<=0){
        unblock();
    }
    return 0;

}

void _sem::block() {

    //treba da running stavi u svoj red blokiranih
    //i da pozove dispec (bez da ga stavi u scheduler)

    tcb::running->setBlocked(true);
    blocked.put(tcb::running);
    tcb::dispatch();

}

void _sem::unblock() {

    //dohvati prvu iz liste i stavi u scheduler

    tcb * freed = blocked.get();

    if (freed){
        freed->setBlocked(false);
        Scheduler::put(freed);
    }

}

_sem::~_sem() {

    tcb* cur = blocked.get();

    while (cur){
        Scheduler::put(cur);
        cur = blocked.get();
    }

    SemNode *c = head;
    SemNode *prev = nullptr;

    while (c){
        if (c->sem == this){
            if (prev){
                prev->next = c->next;
            }
            else{
                head = c->next;
            }
            if (tail == c){
                tail = prev;
            }
            delete c;
            break;
        }
        prev = c;
        c = c->next;
    }

}

int _sem::timedWait(time_t t) {

    if (!t) return -2;

    tcb::running->toSleep = t;
    int ret = wait();
    if (ret < 0) return -1;
    if (!tcb::running->toSleep) {
        value++;
        return -2;
    }
    tcb::running->toSleep = 0;
    return 0;
    
}

void _sem::decreaseSleep() {

    ThreadList::ThreadNode * c = blocked.first;
    ThreadList::ThreadNode * prev = nullptr;

    while (c){
        tcb * cur = c->context;
        if (cur->toSleep) {
            cur->toSleep--;
            if (cur->toSleep <= 0) {
                cur->setBlocked(false);
                cur->toSleep = 0;
                Scheduler::put(cur);

                if (c == blocked.first) {
                    blocked.first = blocked.first->next;
                }
                if (c == blocked.last){
                    blocked.last = prev;
                }
                if (prev) {
                    prev->next = c->next;
                }
            }
            else{
                prev = c;
            }
        }
        else{
            prev = c;
        }
        c = c->next;
    }
}

void _sem::decreaseSleepAll() {

    SemNode *cur = head;

    while (cur){
        cur->sem->decreaseSleep();
        cur = cur->next;
    }

}
