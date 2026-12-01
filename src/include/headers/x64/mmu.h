#pragma once
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

// Exact x64 hardware page sizes
#define X64_PAGE_4K    0x1000ULL       // 4KB (PT level)
#define X64_PAGE_2M    0x200000ULL     // 2MB (PD level)
#define X64_PAGE_1G    0x40000000ULL   // 1GB (PDPT level)
#define  IA32_PAT_Value    0x0704050006040100ULL // for the configation of the MMU cache

// Generic aliases exposed to the rest of the kernel
#define PAGE_SIZE_BASE   X64_PAGE_4K
#define PAGE_SIZE_LARGE  X64_PAGE_2M
#define PAGE_SIZE_HUGE   X64_PAGE_1G


typedef struct AddressSpace {
    uint64_t kmp_cr3;           // Kernel Map CR3 (KPTI: Kernel + User)
    uint64_t ump_cr3;           // User Map CR3 (KPTI: User + trampoline)
    uint64_t page_table_frames; // 4KB frames allocated by mmu.c
} AddressSpace;