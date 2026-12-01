#pragma once
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "kernelABI.h"
#include "CPU.h"
#include "mmu.h"

// Fixed forward declarations (must repeat the name at the end!)
typedef struct SegmentLookUPTable SegmentLookUPTable;
typedef struct PageLookUpTable PageLookUpTable;


typedef struct SegmentID {
	uint64_t virtual_Base;
	uint64_t virtual_max;
	uint64_t *physcalFramesUsed;
	uint16_t bitmask_flags;
} SegmentID;

typedef struct {
	SGID ssid;
    uint32_t  pin;
} SharedSegment;


