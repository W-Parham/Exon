#pragma once
#include <stdint.h>
#include <stdbool.h>
#include "kernelABI.h"

#define MAX_EVENT_BINDINGS 256



bool event_register(PID caller, uint64_t event_id, VirtualAddress handler_fn);
bool event_unregister(PID caller, uint64_t event_id);
bool event_trigger(PID caller, uint64_t event_id, uint64_t arg0, uint64_t arg1);
