/**
 * Orion OS - Scheduler Header
 * Process and thread scheduling definitions
 */

#ifndef KERNEL_SCHEDULER_H
#define KERNEL_SCHEDULER_H

#include <stdint.h>
#include <stdbool.h>

// Process states
typedef enum {
    PROCESS_RUNNING = 0,
    PROCESS_READY,
    PROCESS_BLOCKED,
    PROCESS_ZOMBIE,
    PROCESS_TERMINATED
} process_state_t;

// Process priority levels
typedef enum {
    PRIORITY_IDLE = 0,
    PRIORITY_LOW = 1,
    PRIORITY_NORMAL = 2,
    PRIORITY_HIGH = 3,
    PRIORITY_REALTIME = 4
} priority_t;

// Forward declarations
struct process;
struct thread;

// Process structure
struct process {
    uint32_t pid;
    process_state_t state;
    priority_t priority;
    uint64_t virtual_memory_base;
    uint64_t virtual_memory_size;
    struct thread* main_thread;
    struct process* parent;
    struct process* next;
    struct process* prev;
};

// Thread structure
struct thread {
    uint32_t tid;
    process_state_t state;
    priority_t priority;
    uint64_t stack_pointer;
    uint64_t stack_base;
    uint64_t stack_size;
    struct process* process;
    struct thread* next;
    struct thread* prev;
};

// Scheduler functions
void scheduler_init(void);
void scheduler_start(void) __attribute__((noreturn));
void scheduler_yield(void);
void scheduler_block(void);
void scheduler_unblock(struct thread* thread);
void scheduler_exit(int exit_code) __attribute__((noreturn));

// Process management
struct process* process_create(void);
void process_destroy(struct process* process);
struct process* process_get_current(void);
uint32_t process_get_pid(void);

// Thread management
struct thread* thread_create(struct process* process, void* entry_point);
void thread_destroy(struct thread* thread);
struct thread* thread_get_current(void);
uint32_t thread_get_tid(void);

// Scheduling policy
void scheduler_set_priority(struct thread* thread, priority_t priority);
priority_t scheduler_get_priority(struct thread* thread);
void scheduler_set_quantum(uint32_t quantum_ms);

#endif // KERNEL_SCHEDULER_H
