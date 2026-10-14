
#include "../h/RiscV.hpp"
#include "../h/syscall_c.hpp"
#include "../h/syscall_cpp.hpp"

#include "../test/printing.hpp"
#include "../lib/console.h"


void userMain();

void userMainWrapper(void *arg){
    userMain();

}

int main() {

    // prekidna rutina
    RiscV::w_stvec((uint64) &RiscV::supervisorTrap);

    // inicijalizacija memorije kad je budem ubacila
    memoryAllocator::initMemory();
    Scheduler::initScheduler();
    Console::initConsole();

    thread_t main;
    tcb::createThread(&main, nullptr, nullptr, nullptr, false, true);
    tcb::running = main;

    thread_t user;
    tcb::createThread(&user, &userMainWrapper, nullptr, new uint64[DEFAULT_STACK_SIZE], true, false);

    //omogucavanje prekida
    RiscV::ms_sstatus(RiscV::SSTATUS_SIE);

    while (!user->getFinished()){
        thread_dispatch();
    }

    return 0;
}
