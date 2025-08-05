/**
 * Orion OS - x86_64 CPU Header
 * CPU-specific function declarations
 */

#ifndef KERNEL_ARCH_X86_64_CPU_H
#define KERNEL_ARCH_X86_64_CPU_H

#include <stdint.h>
#include <stdbool.h>

// CPU feature detection
void cpu_init(void);
void cpu_detect_features(void);
uint32_t cpu_get_features(void);
const char* cpu_get_vendor(void);
const char* cpu_get_model(void);

#endif // KERNEL_ARCH_X86_64_CPU_H
