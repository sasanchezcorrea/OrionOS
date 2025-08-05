/**
 * Orion OS Kernel - Main Header
 * Core kernel definitions and declarations
 */

#ifndef KERNEL_KERNEL_H
#define KERNEL_KERNEL_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

// Kernel version
#define ORION_VERSION_MAJOR 0
#define ORION_VERSION_MINOR 1
#define ORION_VERSION_PATCH 0

// Compiler attributes
#define PACKED __attribute__((packed))
#define ALIGNED(x) __attribute__((aligned(x)))
#define NORETURN __attribute__((noreturn))
#define ALWAYS_INLINE __attribute__((always_inline))
#define NEVER_INLINE __attribute__((noinline))
#define UNUSED __attribute__((unused))

// Likely/unlikely branch prediction hints
#define likely(x)   __builtin_expect(!!(x), 1)
#define unlikely(x) __builtin_expect(!!(x), 0)

// Assert macro
#ifdef DEBUG
    #define ASSERT(expr) \
        do { \
            if (unlikely(!(expr))) { \
                kernel_assert_fail(#expr, __FILE__, __LINE__); \
            } \
        } while(0)
#else
    #define ASSERT(expr) ((void)0)
#endif

// Static assert
#define STATIC_ASSERT(condition, message) \
    _Static_assert(condition, message)

// Kernel panic
#define PANIC(msg) kernel_panic(msg)

// Memory barriers
#define mb()  asm volatile("mfence" ::: "memory")
#define rmb() asm volatile("lfence" ::: "memory")
#define wmb() asm volatile("sfence" ::: "memory")

// Atomic operations (simplified)
#define atomic_read(ptr) (*(volatile typeof(*(ptr)) *)(ptr))
#define atomic_set(ptr, val) (*(volatile typeof(*(ptr)) *)(ptr) = (val))

// Kernel address space
#define KERNEL_VIRTUAL_BASE 0xFFFFFFFF80000000UL
#define KERNEL_PHYSICAL_BASE 0x100000UL

// Page size (defined in memory.h)
#define PAGE_SHIFT 12
#define PAGE_MASK (PAGE_SIZE - 1)

// Align macros
#define ALIGN_UP(x, align) (((x) + (align) - 1) & ~((align) - 1))
#define ALIGN_DOWN(x, align) ((x) & ~((align) - 1))
#define IS_ALIGNED(x, align) (((x) & ((align) - 1)) == 0)

// Min/Max macros
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

// Container of macro
#define container_of(ptr, type, member) ({ \
    const typeof(((type *)0)->member) *__mptr = (ptr); \
    (type *)((char *)__mptr - offsetof(type, member)); \
})

// Offset of macro
#ifndef offsetof
#define offsetof(type, member) __builtin_offsetof(type, member)
#endif

// Array size macro
#define ARRAY_SIZE(arr) (sizeof(arr) / sizeof((arr)[0]))

// Kernel result type
typedef enum {
    KERNEL_OK = 0,
    KERNEL_ERROR = -1,
    KERNEL_NOMEM = -2,
    KERNEL_INVALID = -3,
    KERNEL_BUSY = -4,
    KERNEL_TIMEOUT = -5,
    KERNEL_NOTFOUND = -6,
    KERNEL_PERMISSION = -7,
    KERNEL_INTERRUPTED = -8,
} kernel_result_t;

// Forward declarations
struct process;
struct thread;
struct memory_region;

// Core kernel functions
void kernel_main(uint32_t magic, uint32_t addr) NORETURN;
void kernel_panic(const char* message) NORETURN;
void kernel_assert_fail(const char* expr, const char* file, int line) NORETURN;

// Memory management
void* kmalloc(size_t size);
void* kzalloc(size_t size);
void* krealloc(void* ptr, size_t size);
void kfree(void* ptr);

// String functions (kernel versions)
int kstrcmp(const char* s1, const char* s2);
int kstrncmp(const char* s1, const char* s2, size_t n);
char* kstrcpy(char* dest, const char* src);
char* kstrncpy(char* dest, const char* src, size_t n);
size_t kstrlen(const char* s);
void* kmemcpy(void* dest, const void* src, size_t n);
void* kmemset(void* s, int c, size_t n);
int kmemcmp(const void* s1, const void* s2, size_t n);

// Time functions
uint64_t get_ticks(void);
uint64_t get_time_ns(void);
void delay_ms(uint32_t ms);

// Logging functions
void kprintf(const char* format, ...);
void kdebug(const char* format, ...);
void kwarn(const char* format, ...);
void kerror(const char* format, ...);

// Spinlock type
typedef struct {
    volatile uint32_t locked;
} spinlock_t;

// Spinlock functions
void spinlock_init(spinlock_t* lock);
void spinlock_acquire(spinlock_t* lock);
void spinlock_release(spinlock_t* lock);
bool spinlock_try_acquire(spinlock_t* lock);

// Interrupt state
typedef uint64_t irq_state_t;

irq_state_t irq_save(void);
void irq_restore(irq_state_t state);

// Include architecture-specific definitions
#ifdef __x86_64__
    #include <kernel/arch/x86_64/arch.h>
#endif

// Include subsystem headers
#include <kernel/memory.h>
#include <kernel/scheduler.h>
#include <kernel/syscalls.h>
#include <kernel/drivers/drivers.h>

#endif // KERNEL_KERNEL_H
