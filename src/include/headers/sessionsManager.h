#pragma once
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "kernelABI.h"
#include "processManager.h"
#include "channels.h"

typedef struct {
    processControlBlock *Process;
    ChannelTranslationEntry *ChannelLookUpTable;
} Session;





SID  session_create(void *channel_translation_table, const char *tag);
bool session_suspend(SID sid);
bool session_terminate(SID sid);
bool session_resume(SID sid);
