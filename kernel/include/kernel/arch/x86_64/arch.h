/**
 * Orion OS - x86_64 Architecture Header
 * Architecture-specific definitions and functions
 */

#ifndef KERNEL_ARCH_X86_64_ARCH_H
#define KERNEL_ARCH_X86_64_ARCH_H

#include <stdint.h>
#include <stdbool.h>

// CPU features
#define CPU_FEATURE_FPU     (1 << 0)
#define CPU_FEATURE_TSC     (1 << 4)
#define CPU_FEATURE_MSR     (1 << 5)
#define CPU_FEATURE_PAE     (1 << 6)
#define CPU_FEATURE_APIC    (1 << 9)
#define CPU_FEATURE_SEP     (1 << 11)
#define CPU_FEATURE_PGE     (1 << 13)
#define CPU_FEATURE_CMOV    (1 << 15)
#define CPU_FEATURE_PAT     (1 << 16)
#define CPU_FEATURE_PSE36   (1 << 17)
#define CPU_FEATURE_MMX     (1 << 23)
#define CPU_FEATURE_FXSR    (1 << 24)
#define CPU_FEATURE_SSE     (1 << 25)
#define CPU_FEATURE_SSE2    (1 << 26)

// MSR (Model Specific Register) numbers
#define MSR_EFER            0xC0000080
#define MSR_STAR            0xC0000081
#define MSR_LSTAR           0xC0000082
#define MSR_CSTAR           0xC0000083
#define MSR_FMASK           0xC0000084
#define MSR_FS_BASE         0xC0000100
#define MSR_GS_BASE         0xC0000101
#define MSR_KERNEL_GS_BASE  0xC0000102

// EFER flags
#define EFER_SCE    (1 << 0)  // System Call Extensions
#define EFER_LME    (1 << 8)  // Long Mode Enable
#define EFER_LMA    (1 << 10) // Long Mode Active
#define EFER_NXE    (1 << 11) // No-Execute Enable

// CR0 flags
#define CR0_PE      (1 << 0)  // Protection Enable
#define CR0_MP      (1 << 1)  // Monitor co-Processor
#define CR0_EM      (1 << 2)  // Emulation
#define CR0_TS      (1 << 3)  // Task Switched
#define CR0_ET      (1 << 4)  // Extension Type
#define CR0_NE      (1 << 5)  // Numeric Error
#define CR0_WP      (1 << 16) // Write Protect
#define CR0_AM      (1 << 18) // Alignment Mask
#define CR0_NW      (1 << 29) // Not-Write through
#define CR0_CD      (1 << 30) // Cache Disable
#define CR0_PG      (1 << 31) // Paging

// CR4 flags
#define CR4_VME     (1 << 0)  // Virtual 8086 Mode Extensions
#define CR4_PVI     (1 << 1)  // Protected Mode Virtual Interrupts
#define CR4_TSD     (1 << 2)  // Time Stamp Disable
#define CR4_DE      (1 << 3)  // Debugging Extensions
#define CR4_PSE     (1 << 4)  // Page Size Extensions
#define CR4_PAE     (1 << 5)  // Physical Address Extension
#define CR4_MCE     (1 << 6)  // Machine Check Enable
#define CR4_PGE     (1 << 7)  // Page Global Enabled
#define CR4_PCE     (1 << 8)  // Performance Counter Enable
#define CR4_OSFXSR  (1 << 9)  // OS Support for FXSAVE/FXRSTOR
#define CR4_OSXMMEXCPT (1 << 10) // OS Support for Unmasked SIMD Exceptions
#define CR4_FSGSBASE (1 << 16) // Enable RDFSBASE/RDGSBASE/WRFSBASE/WRGSBASE
#define CR4_SMEP    (1 << 20) // Supervisor Mode Execution Protection
#define CR4_SMAP    (1 << 21) // Supervisor Mode Access Protection

// Inline assembly helpers
static inline uint8_t inb(uint16_t port) {
    uint8_t ret;
    asm volatile ("inb %1, %0" : "=a"(ret) : "dN"(port));
    return ret;
}

static inline void outb(uint16_t port, uint8_t val) {
    asm volatile ("outb %0, %1" : : "a"(val), "dN"(port));
}

static inline uint16_t inw(uint16_t port) {
    uint16_t ret;
    asm volatile ("inw %1, %0" : "=a"(ret) : "dN"(port));
    return ret;
}

static inline void outw(uint16_t port, uint16_t val) {
    asm volatile ("outw %0, %1" : : "a"(val), "dN"(port));
}

static inline uint32_t inl(uint16_t port) {
    uint32_t ret;
    asm volatile ("inl %1, %0" : "=a"(ret) : "dN"(port));
    return ret;
}

static inline void outl(uint16_t port, uint32_t val) {
    asm volatile ("outl %0, %1" : : "a"(val), "dN"(port));
}

// CPU control registers
static inline uint64_t read_cr0(void) {
    uint64_t val;
    asm volatile ("mov %%cr0, %0" : "=r"(val));
    return val;
}

static inline void write_cr0(uint64_t val) {
    asm volatile ("mov %0, %%cr0" : : "r"(val));
}

static inline uint64_t read_cr2(void) {
    uint64_t val;
    asm volatile ("mov %%cr2, %0" : "=r"(val));
    return val;
}

static inline uint64_t read_cr3(void) {
    uint64_t val;
    asm volatile ("mov %%cr3, %0" : "=r"(val));
    return val;
}

static inline void write_cr3(uint64_t val) {
    asm volatile ("mov %0, %%cr3" : : "r"(val));
}

static inline uint64_t read_cr4(void) {
    uint64_t val;
    asm volatile ("mov %%cr4, %0" : "=r"(val));
    return val;
}

static inline void write_cr4(uint64_t val) {
    asm volatile ("mov %0, %%cr4" : : "r"(val));
}

// MSR operations
static inline uint64_t read_msr(uint32_t msr) {
    uint32_t low, high;
    asm volatile ("rdmsr" : "=a"(low), "=d"(high) : "c"(msr));
    return ((uint64_t)high << 32) | low;
}

static inline void write_msr(uint32_t msr, uint64_t value) {
    uint32_t low = value & 0xFFFFFFFF;
    uint32_t high = value >> 32;
    asm volatile ("wrmsr" : : "a"(low), "d"(high), "c"(msr));
}

// CPU identification
static inline void cpuid(uint32_t leaf, uint32_t* eax, uint32_t* ebx, uint32_t* ecx, uint32_t* edx) {
    asm volatile ("cpuid" : "=a"(*eax), "=b"(*ebx), "=c"(*ecx), "=d"(*edx) : "a"(leaf));
}

// Interrupt control
static inline void cli(void) {
    asm volatile ("cli");
}

static inline void sti(void) {
    asm volatile ("sti");
}

static inline uint64_t read_rflags(void) {
    uint64_t flags;
    asm volatile ("pushfq; popq %0" : "=r"(flags));
    return flags;
}

static inline void write_rflags(uint64_t flags) {
    asm volatile ("pushq %0; popfq" : : "r"(flags));
}

// Memory barriers
static inline void mfence(void) {
    asm volatile ("mfence" ::: "memory");
}

static inline void lfence(void) {
    asm volatile ("lfence" ::: "memory");
}

static inline void sfence(void) {
    asm volatile ("sfence" ::: "memory");
}

// TLB operations
static inline void invlpg(void* addr) {
    asm volatile ("invlpg (%0)" : : "r"(addr) : "memory");
}

static inline void flush_tlb(void) {
    uint64_t cr3 = read_cr3();
    write_cr3(cr3);
}

// Time stamp counter
static inline uint64_t rdtsc(void) {
    uint32_t low, high;
    asm volatile ("rdtsc" : "=a"(low), "=d"(high));
    return ((uint64_t)high << 32) | low;
}

// Halt instruction
static inline void hlt(void) {
    asm volatile ("hlt");
}

// Pause instruction (for spinlocks)
static inline void pause(void) {
    asm volatile ("pause");
}

// Function declarations
void cpu_init(void);
void cpu_detect_features(void);
uint32_t cpu_get_features(void);
const char* cpu_get_vendor(void);
const char* cpu_get_model(void);

// Interrupt functions
void interrupts_init(void);
void interrupts_enable(void);
void interrupts_disable(void);
bool interrupts_enabled(void);

// Paging functions
void paging_init(void);
void paging_map_page(uint64_t virtual_addr, uint64_t physical_addr, uint64_t flags);
void paging_unmap_page(uint64_t virtual_addr);
uint64_t paging_get_physical(uint64_t virtual_addr);

// System call functions
void syscalls_init(void);

#endif // KERNEL_ARCH_X86_64_ARCH_H
