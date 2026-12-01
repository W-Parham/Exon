#pragma once
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "util.h"
// ==========================================
// 1. Memory Operations (With 64-bit Fast Paths)
// ==========================================

void *memcpy(void *restrict dest, const void *restrict src, size_t n) {
    uint8_t *d = (uint8_t *)dest;
    const uint8_t *s = (const uint8_t *)src;

    // Fast path: 8-byte (64-bit) chunks when both pointers are 8-byte aligned
    if (is_aligned((uintptr_t)d, 8) && is_aligned((uintptr_t)s, 8)) {
        uint64_t *d64 = (uint64_t *)d;
        const uint64_t *s64 = (const uint64_t *)s;
        while (n >= 8) {
            *d64++ = *s64++;
            n -= 8;
        }
        d = (uint8_t *)d64;
        s = (const uint8_t *)s64;
    }

    // Copy any remaining trailing bytes
    while (n--) {
        *d++ = *s++;
    }
    return dest;
}

void *memmove(void *dest, const void *src, size_t n) {
    uint8_t *d = (uint8_t *)dest;
    const uint8_t *s = (const uint8_t *)src;

    if (d == s || n == 0) {
        return dest;
    }

    if (d < s) {
        // Non-overlapping forward copy
        return memcpy(dest, src, n);
    } else {
        // Overlapping backward copy to prevent clobbering source bytes
        d += n;
        s += n;
        while (n--) {
            *--d = *--s;
        }
    }
    return dest;
}

void *memset(void *dest, int c, size_t n) {
    uint8_t *d = (uint8_t *)dest;
    uint8_t byte_val = (uint8_t)c;

    // Fast path: 8-byte chunks for zeroing/filling 4KB pages rapidly
    if (is_aligned((uintptr_t)d, 8) && n >= 8) {
        uint64_t pattern = (uint64_t)byte_val;
        pattern |= (pattern << 8);
        pattern |= (pattern << 16);
        pattern |= (pattern << 32);

        uint64_t *d64 = (uint64_t *)d;
        while (n >= 8) {
            *d64++ = pattern;
            n -= 8;
        }
        d = (uint8_t *)d64;
    }

    while (n--) {
        *d++ = byte_val;
    }
    return dest;
}

int memcmp(const void *s1, const void *s2, size_t n) {
    const uint8_t *p1 = (const uint8_t *)s1;
    const uint8_t *p2 = (const uint8_t *)s2;

    while (n--) {
        if (*p1 != *p2) {
            return (int)*p1 - (int)*p2;
        }
        p1++;
        p2++;
    }
    return 0;
}

// ==========================================
// 2. String & Number Formatting Helpers
// ==========================================

size_t strlen(const char *s) {
    size_t len = 0;
    while (s[len] != '\0') {
        len++;
    }
    return len;
}

int strcmp(const char *s1, const char *s2) {
    while (*s1 && (*s1 == *s2)) {
        s1++;
        s2++;
    }
    return (int)(uint8_t)*s1 - (int)(uint8_t)*s2;
}

int strncmp(const char *s1, const char *s2, size_t n) {
    while (n && *s1 && (*s1 == *s2)) {
        s1++;
        s2++;
        n--;
    }
    if (n == 0) {
        return 0;
    }
    return (int)(uint8_t)*s1 - (int)(uint8_t)*s2;
}

char *strncpy(char *restrict dest, const char *restrict src, size_t n) {
    size_t i = 0;
    for (; i < n && src[i] != '\0'; i++) {
        dest[i] = src[i];
    }
    for (; i < n; i++) {
        dest[i] = '\0';
    }
    return dest;
}

void utoa(uint64_t value, char *buf, uint8_t base) {
    const char digits[] = "0123456789ABCDEF";
    char temp[65];
    size_t i = 0;

    if (base < 2 || base > 16) {
        buf[0] = '\0';
        return;
    }

    if (value == 0) {
        buf[0] = '0';
        buf[1] = '\0';
        return;
    }

    while (value > 0) {
        temp[i++] = digits[value % base];
        value /= base;
    }

    // Reverse into output buffer
    size_t j = 0;
    while (i > 0) {
        buf[j++] = temp[--i];
    }
    buf[j] = '\0';
}
