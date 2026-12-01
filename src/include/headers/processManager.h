#pragma once
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "kernelABI.h"
#include "memorySegment.h"
#include "mmu.h"
#include "channels.h"

typedef struct PACL PACL;
typedef struct ThreadControlBlock ThreadControlBlock;

typedef struct processControlBlock {
    PID                  pid;
    SID                  session_id;
    AddressSpace         addr_space;
    SegmentMap           segments;
    PACL                *p_acl_topics;
    ThreadControlBlock **threads;
    uint32_t             max_threads;
    uint32_t             current_thread_count;
    int64_t              priority;
    int64_t              max_core_time;
    int64_t              max_segments;
    Channel              channel_out;        // Outbound KPTI staging/flushing buffer (when Meltdown isolation is active)
} processControlBlock;


// Process Management Prototypes
PID  proc_create(SID sid, const ProcessControlForm *form);
bool proc_terminate(PID pid);
bool proc_suspend(PID pid);
bool proc_resume(PID pid);
void proc_exit(int64_t code);
bool proc_check_permission(PID pid, const CheckForm *form);
