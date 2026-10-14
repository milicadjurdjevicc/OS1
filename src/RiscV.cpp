#include "../h/RiscV.hpp"
#include "../h/tcb.hpp"
#include "../lib/console.h"
#include "../h/syscall_cpp.hpp"
#include "../test/printing.hpp"
#include "../h/memoryAllocator.hpp"
#include "../h/sem.hpp"


void RiscV::initThreadContext(bool set){
    if (set){
        RiscV::ms_sstatus(RiscV::SSTATUS_SPP);
    }
    else{
        RiscV::mc_sstatus(RiscV::SSTATUS_SPP);
    }
    __asm__ volatile("csrw sepc, ra");
    __asm__ volatile ("sret");
}

void RiscV::handleSupervisorTrap(){

    uint64 volatile scause = r_scause();
    uint64 volatile sepc = r_sepc();

    if (scause == 0x0000000000000008UL || scause == 0x0000000000000009UL){
        // Interrupt: NO
        // Cause: environment call from USER-mode(8) or SUPERVISOR-mode(9)

        uint64 code, arg1, arg2, arg3, arg4;
        __asm__ volatile ("mv %0, a0" : "=r" (code));
        __asm__ volatile ("mv %0, a1" :  "=r" (arg1));
        __asm__ volatile ("mv %0, a2" : "=r" (arg2));
        __asm__ volatile ("mv %0, a7" : "=r" (arg3));
        __asm__ volatile ("mv %0, a6" : "=r" (arg4));

        uint64 volatile sstatus = r_sstatus();

        switch (code) {
            case 0x01: {

                //alocate

                size_t size = (size_t) arg1;
                memoryAllocator::allocate((size+MEM_BLOCK_SIZE-1)/MEM_BLOCK_SIZE);

                __asm__ volatile ("sd x10, 80(s0)");
                break;
            }
            case 0x02: {

                //free

                void * ptr  = (void*) arg1;
                memoryAllocator::free(ptr);

                __asm__ volatile ("sd x10, 80(s0)");
                break;
            }
            case 0x11:{

                //thread create

                thread_t *handle = (thread_t*) arg4;
                Body body = (Body) arg3;
                void* args = (void*) arg2;
                uint64* stack = (uint64*) arg1;

                tcb::createThread(handle, body, args, stack, true, false);

                __asm__ volatile ("sd x10, 80(s0)");
                break;
            }
            case 0x12: {

                //thread exit

                tcb::running->setFinished(true);
                tcb::dispatch();

                __asm__ volatile ("mv x10, %0"::  "r"(0));
                __asm__ volatile ("sd x10, 80(s0)");
                break;
            }
            case 0x13: {

                //thread dispatch

                tcb::dispatch();
                w_sstatus(sstatus);

                break;
            }
            case 0x21: {

                //sem open

                sem_t *handle = (sem_t *) arg2;
                unsigned init = (unsigned) arg1;

                _sem::createSem(handle, init);

                __asm__ volatile ("sd x10, 80(s0)");
                break;
            }
            case 0x22: {

                //sem close

                _sem* id = (_sem*) arg1;
                delete id;

                __asm__ volatile ("sd x10, 80(s0)");
                break;
            }
            case 0x23: {

                //sem wait
                _sem* id = (_sem*) arg1;
                int ret =0;

                if (!id){
                    ret = -1;
                }
                else{
                    ret = id->wait();
                }

                __asm__ volatile("mv %0, a0":"=r"(ret));
                __asm__ volatile ("sd x10, 80(s0)");
                break;
            }
            case 0x24: {

                //sem signal
                int ret = 0;
                _sem* id = (_sem*) arg1;
                if (!id){
                    ret = -1;
                }
                else{
                    id->signal();
                }

                __asm__ volatile("mv %0, a0":"=r"(ret));
                __asm__ volatile ("sd x10, 80(s0)");
                break;
            }
            case 0x25: {

                //sem timed wait

                int ret = 0;
                _sem* id = (_sem*) arg1;
                time_t time = (time_t) arg2;

                if (!id){
                    ret = -1;
                }
                else{
                    id->timedWait(time);
                }

                __asm__ volatile("mv %0, a0":"=r"(ret));
                __asm__ volatile ("sd x10, 80(s0)");
                break;
            }
            case 0x26: {

                //sem try wait

                _sem* id = (_sem*) arg1;
                int ret = 0;

                if (!id){
                    ret = -1;
                }
                else{
                    unsigned val = id->getValue();

                    if (val>0){
                        id->wait();
                    }
                }


                __asm__ volatile("mv %0, a0":"=r"(ret));


                __asm__ volatile ("sd x10, 80(s0)");
                break;
            }
            case 0x31: {

                //timed sleep

                time_t time = (time_t) arg1;
                tcb::sleep(time);

                __asm__ volatile ("sd x10, 80(s0)");
                break;
            }
            case 0x41: {

                //getc

                Console::getc();
                __asm__ volatile ("sd x10, 80(s0)");
                break;
            }
            case 0x42: {

                //putc

                Console::putc((char)arg1);
                break;
            }
        }
        RiscV::w_sepc(sepc + 4);
        return;
    }
    else if (scause == 0x8000000000000001UL){
        // Interrupt: YES;
        // Cause: supervisor software interrupt (CLINT; machine timer interrupt)
        mc_sip(SIP_SSIP);
        tcb::decreaseSleep();
        _sem::decreaseSleepAll();
        tcb::counter++;
        if (tcb::counter >= tcb::running->getTimeSlice()){
            uint64 volatile sepc = r_sepc();
            uint64 volatile sstatus = r_sstatus();
            tcb::counter = 0;
            tcb::dispatch();
            w_sstatus(sstatus);
            w_sepc(sepc);
        }
    }
    else if (scause == 0x8000000000000009UL){
        // Interrupt: yes;
        // Cause: supervisor external interrupt (PLIC; could be keyboard)

        if (plic_claim() == CONSOLE_IRQ) {
            Console::consoleHandler();
        }

    }
    else {
        // Exception
        printString ("Exception code: ");
        printInt(scause);
        printString("\n");
    }

}

