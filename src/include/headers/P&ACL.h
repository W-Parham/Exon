#pragma once
#include <stdint.h>
#include <stdbool.h>
#include "kernelABI.h"
#include "util.h"
typedef struct processControlBlock processControlBlock; // Process control block

typedef struct {
    bitmask64 permissions;
    processControlBlock *process;
} topicEntry;

typedef struct {
    topicEntry *acl_topics;
    uint32_t   topic_count;
} PACL;

TPID perm_create_topic(PID owner_pid);
bool perm_set_permission(PID caller, PID target_pid, TPID tpid, int64_t bitmask);
bool perm_check_permission(PID caller, PID target_pid, const CheckForm *form);
