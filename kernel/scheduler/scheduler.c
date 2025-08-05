/**
 * Orion OS - Scheduler Implementation
 * Basic round-robin scheduler for processes and threads
 */

#include <kernel/scheduler.h>
#include <kernel/kernel.h>
#include <kernel/drivers/vga.h>

// Scheduler state
static struct {
    struct process* current_process;
    struct thread* current_thread;
    struct process* process_list;
    struct thread* ready_queue;
    uint32_t next_pid;
    uint32_t next_tid;
    uint32_t quantum_ms;
    bool initialized;
} scheduler_state;

/**
 * Initialize the scheduler
 */
void scheduler_init(void) {
    scheduler_state.current_process = NULL;
    scheduler_state.current_thread = NULL;
    scheduler_state.process_list = NULL;
    scheduler_state.ready_queue = NULL;
    scheduler_state.next_pid = 1;
    scheduler_state.next_tid = 1;
    scheduler_state.quantum_ms = 10; // 10ms quantum
    scheduler_state.initialized = true;
    
    vga_puts("Scheduler: Initialized\n");
}

/**
 * Start the scheduler (should not return)
 */
void scheduler_start(void) {
    vga_puts("Scheduler: Starting...\n");
    
    // For now, just halt - in a real implementation, this would
    // switch to the first process
    while (1) {
        asm volatile("hlt");
    }
}

/**
 * Yield CPU to another process
 */
void scheduler_yield(void) {
    // Stub implementation
}

/**
 * Block current thread
 */
void scheduler_block(void) {
    // Stub implementation
}

/**
 * Unblock a thread
 */
void scheduler_unblock(struct thread* thread) {
    // Stub implementation
}

/**
 * Exit current process
 */
void scheduler_exit(int exit_code) {
    vga_puts("Process exiting with code: ");
    // In real implementation, convert exit_code to string
    vga_puts("0\n");
    
    while (1) {
        asm volatile("hlt");
    }
}

/**
 * Create a new process
 */
struct process* process_create(void) {
    struct process* process = (struct process*)kmalloc(sizeof(struct process));
    if (!process) return NULL;
    
    process->pid = scheduler_state.next_pid++;
    process->state = PROCESS_READY;
    process->priority = PRIORITY_NORMAL;
    process->virtual_memory_base = 0;
    process->virtual_memory_size = 0;
    process->main_thread = NULL;
    process->parent = NULL;
    process->next = NULL;
    process->prev = NULL;
    
    return process;
}

/**
 * Destroy a process
 */
void process_destroy(struct process* process) {
    if (process) {
        kfree(process);
    }
}

/**
 * Get current process
 */
struct process* process_get_current(void) {
    return scheduler_state.current_process;
}

/**
 * Get current process ID
 */
uint32_t process_get_pid(void) {
    if (scheduler_state.current_process) {
        return scheduler_state.current_process->pid;
    }
    return 0;
}

/**
 * Create a new thread
 */
struct thread* thread_create(struct process* process, void* entry_point) {
    struct thread* thread = (struct thread*)kmalloc(sizeof(struct thread));
    if (!thread) return NULL;
    
    thread->tid = scheduler_state.next_tid++;
    thread->state = PROCESS_READY;
    thread->priority = PRIORITY_NORMAL;
    thread->stack_pointer = 0;
    thread->stack_base = 0;
    thread->stack_size = 0;
    thread->process = process;
    thread->next = NULL;
    thread->prev = NULL;
    
    return thread;
}

/**
 * Destroy a thread
 */
void thread_destroy(struct thread* thread) {
    if (thread) {
        kfree(thread);
    }
}

/**
 * Get current thread
 */
struct thread* thread_get_current(void) {
    return scheduler_state.current_thread;
}

/**
 * Get current thread ID
 */
uint32_t thread_get_tid(void) {
    if (scheduler_state.current_thread) {
        return scheduler_state.current_thread->tid;
    }
    return 0;
}

/**
 * Set thread priority
 */
void scheduler_set_priority(struct thread* thread, priority_t priority) {
    if (thread) {
        thread->priority = priority;
    }
}

/**
 * Get thread priority
 */
priority_t scheduler_get_priority(struct thread* thread) {
    if (thread) {
        return thread->priority;
    }
    return PRIORITY_NORMAL;
}

/**
 * Set scheduling quantum
 */
void scheduler_set_quantum(uint32_t quantum_ms) {
    scheduler_state.quantum_ms = quantum_ms;
}
