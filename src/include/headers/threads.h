#pragma once
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "kernelABI.h"
#include "CPU.h"
#include "memorySegment.h"

typedef struct processControlBlock processControlBlock;

typedef enum ThreadState {
    THREAD_READY = 0,
    THREAD_RUNNING,
    THREAD_SUSPENDED,
    THREAD_BLOCKED,
} ThreadState;

typedef struct ThreadControlBlock {
    TID                  tid;
    processControlBlock *parent;
    ThreadState          state;
    CPUContext           *context;
    SegmentID            stack;
    uint64_t             age;
    uint64_t             relative_priority_percent;
} ThreadControlBlock;



// Thread Prototypes
TID  thread_create(processControlBlock *parent, VirtualAddress entry_fn, SGID stack_sgid);
bool thread_terminate(TID tid);
bool thread_suspend(TID tid);
bool thread_resume(TID tid);
void thread_yield(uint64_t nsec);
