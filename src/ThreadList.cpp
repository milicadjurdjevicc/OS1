#include "../h/ThreadList.hpp"

tcb *ThreadList::get() {
    if (first){
        ThreadNode *removed = first;
        tcb* ret = first->context;
        first = first->next;
        if (!first) last = nullptr;
        delete removed;
        return ret;
    }
    return nullptr;
}

void ThreadList::put(tcb *tcb) {
    ThreadNode* tn = new ThreadNode(tcb);

    if (first){
        last->next = tn;
    }
    else{
        first =  tn;
    }
    last = tn;
}
