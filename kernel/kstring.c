/**
 * Orion OS - Kernel String Functions
 * String manipulation functions for kernel use
 */

#include <kernel/kernel.h>

/**
 * Compare two strings
 */
int kstrcmp(const char* s1, const char* s2) {
    while (*s1 && *s2 && *s1 == *s2) {
        s1++;
        s2++;
    }
    return *s1 - *s2;
}

/**
 * Compare two strings up to n characters
 */
int kstrncmp(const char* s1, const char* s2, size_t n) {
    while (n && *s1 && *s2 && *s1 == *s2) {
        s1++;
        s2++;
        n--;
    }
    if (n == 0) return 0;
    return *s1 - *s2;
}

/**
 * Copy string
 */
char* kstrcpy(char* dest, const char* src) {
    char* original_dest = dest;
    while (*src) {
        *dest++ = *src++;
    }
    *dest = '\0';
    return original_dest;
}

/**
 * Copy string up to n characters
 */
char* kstrncpy(char* dest, const char* src, size_t n) {
    char* original_dest = dest;
    while (n && *src) {
        *dest++ = *src++;
        n--;
    }
    while (n) {
        *dest++ = '\0';
        n--;
    }
    return original_dest;
}

/**
 * Get string length
 */
size_t kstrlen(const char* s) {
    size_t len = 0;
    while (*s++) {
        len++;
    }
    return len;
}
