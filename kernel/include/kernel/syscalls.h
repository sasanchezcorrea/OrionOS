/**
 * Orion OS - System Calls Header
 * System call interface definitions
 */

#ifndef KERNEL_SYSCALLS_H
#define KERNEL_SYSCALLS_H

#include <stdint.h>
#include <stddef.h>

// System call numbers
#define SYS_EXIT        0
#define SYS_READ        1
#define SYS_WRITE       2
#define SYS_OPEN        3
#define SYS_CLOSE       4
#define SYS_MMAP        5
#define SYS_MUNMAP      6
#define SYS_FORK        7
#define SYS_EXEC        8
#define SYS_WAIT        9
#define SYS_GETPID      10
#define SYS_KILL        11
#define SYS_SLEEP       12
#define SYS_YIELD       13

// System call error codes
#define SYSCALL_OK      0
#define SYSCALL_ERROR   -1
#define SYSCALL_EINVAL  -2
#define SYSCALL_ENOENT  -3
#define SYSCALL_ENOMEM  -4
#define SYSCALL_EPERM   -5

// System call handler type
typedef int64_t (*syscall_handler_t)(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4);

// System call functions
void syscalls_init(void);
int64_t syscall_handler(uint64_t syscall_num, uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4);

// Individual system call implementations
int64_t sys_exit(int exit_code);
int64_t sys_read(int fd, void* buffer, size_t count);
int64_t sys_write(int fd, const void* buffer, size_t count);
int64_t sys_open(const char* path, int flags);
int64_t sys_close(int fd);
int64_t sys_mmap(void* addr, size_t length, int prot, int flags);
int64_t sys_munmap(void* addr, size_t length);
int64_t sys_fork(void);
int64_t sys_exec(const char* path, char* const argv[]);
int64_t sys_wait(int* status);
int64_t sys_getpid(void);
int64_t sys_kill(int pid, int signal);
int64_t sys_sleep(uint64_t milliseconds);
int64_t sys_yield(void);

#endif // KERNEL_SYSCALLS_H
