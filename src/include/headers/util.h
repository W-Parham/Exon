#pragma once
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
// ==========================================
// 1. Inline Bitmask & Alignment Helpers
//    (Zero function-call overhead)
// ==========================================
static inline uint64_t bit_set(uint64_t val, uint8_t bit) {
    return val | (1ULL << bit);
};

static inline uint64_t bit_clear(uint64_t val, uint8_t bit) {
    return val & ~(1ULL << bit);
}

static inline bool bit_check(uint64_t val, uint8_t bit) {
    return (val & (1ULL << bit)) != 0;
}

static inline uintptr_t align_up(uintptr_t addr, size_t align) {
    return (addr + (align - 1)) & ~(uintptr_t)(align - 1);
}

static inline uintptr_t align_down(uintptr_t addr, size_t align) {
    return addr & ~(uintptr_t)(align - 1);
}

static inline bool is_aligned(uintptr_t addr, size_t align) {
    return (addr & (align - 1)) == 0;
}
// ==========================================
// 2. Freestanding Memory Operations
// ==========================================
void *memcpy(void *restrict dest, const void *restrict src, size_t n);
void *memmove(void *dest, const void *src, size_t n);
void *memset(void *dest, int c, size_t n);
int   memcmp(const void *s1, const void *s2, size_t n);

// ==========================================
// 3. Freestanding String & Formatting Helpers
// ==========================================
size_t strlen(const char *s);
int    strcmp(const char *s1, const char *s2);
int    strncmp(const char *s1, const char *s2, size_t n);
char  *strncpy(char *restrict dest, const char *restrict src, size_t n);

// Converts unsigned 64-bit integer to ASCII (base 10 or base 16 for panic logs)
void   utoa(uint64_t value, char *buf, uint8_t base);
