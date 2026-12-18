#include "heap.h"

extern struct HeapNode *heapBase;
extern unsigned int heapCapacity;

void InitHeap(struct HeapNode *start, unsigned int size)
{
    heapBase = start;
    heapCapacity = size;
    InitArena(start, size);
}

void *Alloc(unsigned int size)
{
    return ArenaAlloc(heapBase, size);
}

void *AllocZeroed(unsigned int size)
{
    return ArenaAllocZeroed(heapBase, size);
}

void Free(void *data)
{
    ArenaFree(heapBase, data);
}

int CheckHeapBlock(void *data)
{
    return ArenaCheck(heapBase, data);
}

int CheckHeap(void)
{
    struct HeapNode *node = heapBase;
    do {
        if (!ArenaCheck(heapBase, node + 1))
            return 0;
        node = node->next;
    } while (node != heapBase);
    return 1;
}
