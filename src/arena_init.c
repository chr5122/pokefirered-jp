#include "heap.h"

void InitFreeNode(struct HeapNode *node, struct HeapNode *previous,
                  struct HeapNode *next, unsigned int capacity)
{
    node->allocated = 0;
    node->marker = 0xa3a3;
    node->payloadSize = capacity;
    node->previous = previous;
    node->next = next;
}

void InitArena(struct HeapNode *base, unsigned int bytes)
{
    InitFreeNode(base, base, base, bytes - sizeof(*base));
}
