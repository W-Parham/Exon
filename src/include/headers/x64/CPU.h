#pragma once
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#define CPUID_VENDOR_INTEL 0x756e6547 // "Genu"
#define CPUID_MODEL_AMD    0x6a392d11 // "Auth"

typedef struct CPUIDResult {
    uint32_t eax;
    uint32_t ebx;
    uint32_t ecx;
    uint32_t edx;
} CPUIDResult;

// Useful for storing parsed CPU capabilities for the rest of your kernel
typedef struct CPUInfo {
    char vendor[13];       // e.g., "GenuineIntel" or "AuthenticAMD"
    uint32_t maxLeaf;      // Highest basic CPUID leaf supported
    uint32_t featuresECX;  // SSE3, VMX, AVX, etc. (from leaf 1)
    uint32_t featuresEDX;  // APIC, MSR, PAE, SSE2, etc. (from leaf 1)
    bool hasLongMode;      // From extended leaf 0x80000001
} CPUInfo;


typedef struct CPUContext {
    uint64_t r15, r14, r13, r12, r11, r10, r9, r8;
    uint64_t rdi, rsi, rbp, rdx, rcx, rbx, rax;
    uint64_t rip, cs, rflags, rsp, ss;
} CPUContext;

void tPause(uint64_t tsc_ticks);