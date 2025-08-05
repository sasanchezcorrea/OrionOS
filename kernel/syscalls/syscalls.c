/**
 * Orion OS - System Call Implementation
 * System call interface and handlers
 */

#include <kernel/syscalls.h>
#include <kernel/kernel.h>
#include <kernel/drivers/vga.h>

// System call table
static syscall_handler_t syscall_table[256];

/**
 * Initialize system call interface
 */
void syscalls_init(void) {
    // Initialize syscall table
    for (int i = 0; i < 256; i++) {
        syscall_table[i] = NULL;
    }
    
    // Register system calls
    syscall_table[SYS_EXIT] = (syscall_handler_t)sys_exit;
    syscall_table[SYS_READ] = (syscall_handler_t)sys_read;
    syscall_table[SYS_WRITE] = (syscall_handler_t)sys_write;
    syscall_table[SYS_OPEN] = (syscall_handler_t)sys_open;
    syscall_table[SYS_CLOSE] = (syscall_handler_t)sys_close;
    syscall_table[SYS_GETPID] = (syscall_handler_t)sys_getpid;
    syscall_table[SYS_YIELD] = (syscall_handler_t)sys_yield;
    
    vga_puts("Syscalls: Initialized\n");
}

/**
 * System call handler
 */
int64_t syscall_handler(uint64_t syscall_num, uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4) {
    if (syscall_num >= 256 || !syscall_table[syscall_num]) {
        return SYSCALL_EINVAL;
    }
    
    return syscall_table[syscall_num](arg1, arg2, arg3, arg4);
}

/**
 * Exit system call
 */
int64_t sys_exit(int exit_code) {
    vga_puts("Process exiting with code: ");
    // Convert exit_code to string (simplified)
    vga_puts("0\n");
    
    // In real implementation, this would clean up the process
    while (1) {
        asm volatile("hlt");
    }
}

/**
 * Read system call
 */
int64_t sys_read(int fd, void* buffer, size_t count) {
    // Stub implementation
    return SYSCALL_OK;
}

/**
 * Write system call
 */
int64_t sys_write(int fd, const void* buffer, size_t count) {
    // Stub implementation - in real implementation, would write to fd
    if (fd == 1 || fd == 2) { // stdout or stderr
        const char* str = (const char*)buffer;
        for (size_t i = 0; i < count; i++) {
            vga_putchar(str[i]);
        }
        return count;
    }
    return SYSCALL_EINVAL;
}

/**
 * Open system call
 */
int64_t sys_open(const char* path, int flags) {
    // Stub implementation
    return SYSCALL_OK;
}

/**
 * Close system call
 */
int64_t sys_close(int fd) {
    // Stub implementation
    return SYSCALL_OK;
}

/**
 * Memory map system call
 */
int64_t sys_mmap(void* addr, size_t length, int prot, int flags) {
    // Stub implementation
    return (int64_t)kmalloc(length);
}

/**
 * Memory unmap system call
 */
int64_t sys_munmap(void* addr, size_t length) {
    // Stub implementation
    kfree(addr);
    return SYSCALL_OK;
}

/**
 * Fork system call
 */
int64_t sys_fork(void) {
    // Stub implementation
    return SYSCALL_OK;
}

/**
 * Exec system call
 */
int64_t sys_exec(const char* path, char* const argv[]) {
    // Stub implementation
    return SYSCALL_OK;
}

/**
 * Wait system call
 */
int64_t sys_wait(int* status) {
    // Stub implementation
    return SYSCALL_OK;
}

/**
 * Get process ID system call
 */
int64_t sys_getpid(void) {
    // Stub implementation
    return 1;
}

/**
 * Kill system call
 */
int64_t sys_kill(int pid, int signal) {
    // Stub implementation
    return SYSCALL_OK;
}

/**
 * Sleep system call
 */
int64_t sys_sleep(uint64_t milliseconds) {
    // Stub implementation
    return SYSCALL_OK;
}

/**
 * Yield system call
 */
int64_t sys_yield(void) {
    // Stub implementation
    return SYSCALL_OK;
}
