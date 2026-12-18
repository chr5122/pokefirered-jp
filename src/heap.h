#ifndef JP_HEAP_H
#define JP_HEAP_H

struct HeapNode {
    unsigned short allocated;
    unsigned short marker;
    unsigned int payloadSize;
    struct HeapNode *previous;
    struct HeapNode *next;
};

extern void InitArena(struct HeapNode *, unsigned int);
extern void *ArenaAlloc(struct HeapNode *, unsigned int);
extern void *ArenaAllocZeroed(struct HeapNode *, unsigned int);
extern void ArenaFree(struct HeapNode *, void *);
extern int ArenaCheck(struct HeapNode *, void *);
extern void *Alloc(unsigned int size);
extern void *AllocZeroed(unsigned int size);
extern void Free(void *data);

#endif
