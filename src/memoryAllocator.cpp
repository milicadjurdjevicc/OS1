#include "../h/memoryAllocator.hpp"

memoryAllocator:: memoryHeader * memoryAllocator::freeMemHead = nullptr;

void *memoryAllocator::allocate(size_t size) {
    if (size == 0) return nullptr;
    size = size*MEM_BLOCK_SIZE;
    size_t left = -1U;
    memoryHeader * temp = freeMemHead, *chosen = nullptr, *prev = nullptr;

    //trazenje odgovarajuceg odsecka best fit-om
    while (temp){
        if (temp->size >= size && temp->size-size<left){
            left = temp->size-size;
            chosen = temp;
        }
        temp = temp->next;
    }
    if (!chosen) return nullptr;

    //nadji prethodnika ako postoji
    temp = freeMemHead;
    while (temp){
        if (temp->next == chosen) {
            prev = temp;
            break;
        }
        temp = temp->next;
    }

    temp = (memoryHeader*) ((size_t)chosen+ sizeof(memoryHeader) + size);
    if (chosen->size - size < sizeof(memoryHeader)) {
        size = 0;
        temp->size = 0;
        if (prev) prev->next = chosen->next;
        else freeMemHead = freeMemHead->next;
    }
    else {
        temp->size = chosen->size - size - sizeof(memoryHeader);
        chosen->size = size;

        temp->free = true;
        if (chosen == freeMemHead) freeMemHead = temp;

        if (prev) prev->next = temp;
        temp->next = chosen->next;
    }
    chosen->next = nullptr;
    chosen -> free = false;

    return (void *) ((size_t)chosen + sizeof(memoryHeader));

}

int memoryAllocator::free(void * allocated) {
    //prvo proveri da li ti prosledjeni heder zapravo predstavlja nesto zauzeto sa allocate
    //onda vidi gde treba da se ulanca taj deo i da li moze da se spoji ikako

    if (!allocated) return 0;
    memoryHeader * taken = (memoryHeader*) ((size_t)allocated - sizeof(memoryHeader));
    if (taken->free) return -1;

    taken -> free = true;
    memoryHeader * temp = freeMemHead, *prev = nullptr;
    while ((size_t)temp + temp->size +sizeof (memoryHeader) < (size_t)taken){
        prev = temp;
        temp = temp->next;
    }

    //da li treba da se ulanca sa prethodnim
    if (prev){
        //da li moze da se spoji sa prethodnim
        if ((size_t)prev + prev->size + sizeof(memoryHeader) == (size_t)taken){
            prev->size+=taken->size + sizeof(memoryHeader);
        }
        else{
            prev -> next = taken;
            taken -> next = temp;
        }
    }
    //ako nije zadnji, ako jeste, sredio se u prethodnom ifu sigurno
    if (temp){
        //ako moze da se spoji sa sledecim
        if ((size_t)taken + taken->size + sizeof(memoryHeader) == (size_t) temp){
            taken->size += temp->size + sizeof(memoryHeader);
            taken->next = temp->next;
            if (temp == freeMemHead){
                freeMemHead = taken;
            }
            temp = taken;
        }
        else{
            taken -> next = temp;
            if (temp == freeMemHead){
                freeMemHead = taken;
            }
        }

    }
    return 0;
}

void memoryAllocator::initMemory() {

    freeMemHead = (memoryHeader *) HEAP_START_ADDR;
    freeMemHead->size = (uint64) HEAP_END_ADDR - (uint64) HEAP_START_ADDR-sizeof(memoryHeader);
    freeMemHead->free = true;

}


