/**
 * Orion OS Kernel - Main Entry Point
 * High-performance kernel for cloud and infrastructure workloads
 */

#include <stdint.h>
#include <kernel/kernel.h>
#include <kernel/memory.h>
#include <kernel/scheduler.h>
#include <kernel/drivers/vga.h>
#include <kernel/arch/x86_64/cpu.h>
#include <kernel/arch/x86_64/interrupts.h>
#include <kernel/arch/x86_64/paging.h>

// Kernel version and build info
#define ORION_VERSION_MAJOR 0
#define ORION_VERSION_MINOR 1
#define ORION_VERSION_PATCH 0
#define ORION_VERSION_STRING "0.1.0-alpha"

// Kernel configuration
static const char* KERNEL_NAME = "Orion OS";
static const char* KERNEL_VERSION = ORION_VERSION_STRING;
static const char* BUILD_DATE = __DATE__ " " __TIME__;

// Forward declarations
static void kernel_early_init(void);
static void kernel_main_init(void);
static void kernel_subsystem_init(void);
static void kernel_welcome(void);

/**
 * Kernel entry point called by the bootloader
 * This is where the kernel starts execution
 * 
 * @param magic Multiboot2 magic number
 * @param addr  Address of multiboot2 info structure
 */
void kernel_main(uint32_t magic, uint32_t addr) {
    // Verify multiboot2 magic number
    if (magic != 0x36d76289) {
        kernel_panic("Invalid multiboot2 magic number");
    }
    
    // Early initialization - minimal setup to get basic functionality
    kernel_early_init();
    
    // Display welcome message
    kernel_welcome();
    
    // Main kernel initialization
    kernel_main_init();
    
    // Initialize subsystems
    kernel_subsystem_init();
    
    // Start the scheduler and enter userspace
    scheduler_start();
    
    // Should never reach here
    kernel_panic("Kernel main returned unexpectedly");
}

/**
 * Early kernel initialization
 * Sets up the most basic functionality needed for kernel operation
 */
static void kernel_early_init(void) {
    // Initialize VGA text mode for early output
    vga_init();
    
    // Initialize CPU state
    cpu_init();
    
    // Set up interrupt descriptor table
    interrupts_init();
    
    // Initialize memory management
    memory_early_init();
    
    // Enable interrupts
    interrupts_enable();
}

/**
 * Main kernel initialization
 * Sets up core kernel subsystems
 */
static void kernel_main_init(void) {
    // Complete memory management initialization
    memory_init();
    
    // Initialize paging
    paging_init();
    
    // Initialize process scheduler
    scheduler_init();
    
    // Initialize system call handler
    syscalls_init();
}

/**
 * Subsystem initialization
 * Initialize device drivers and other subsystems
 */
static void kernel_subsystem_init(void) {
    // Initialize device drivers
    drivers_init();
    
    // Initialize networking stack (future)
    // network_init();
    
    // Initialize filesystem support (future)
    // filesystem_init();
    
    // Initialize container support (future)
    // container_init();
}

/**
 * Display kernel welcome message
 */
static void kernel_welcome(void) {
    vga_clear();
    vga_set_color(VGA_COLOR_LIGHT_CYAN, VGA_COLOR_BLACK);
    
    vga_puts("=====================================\n");
    vga_puts("    ");
    vga_set_color(VGA_COLOR_WHITE, VGA_COLOR_BLACK);
    vga_puts(KERNEL_NAME);
    vga_set_color(VGA_COLOR_LIGHT_CYAN, VGA_COLOR_BLACK);
    vga_puts(" v");
    vga_puts(KERNEL_VERSION);
    vga_puts("\n");
    vga_puts("=====================================\n");
    
    vga_set_color(VGA_COLOR_LIGHT_GRAY, VGA_COLOR_BLACK);
    vga_puts("High-performance OS for cloud workloads\n");
    vga_puts("Built on: ");
    vga_puts(BUILD_DATE);
    vga_puts("\n");
    vga_puts("Architecture: x86_64\n");
    vga_puts("Kernel type: Hybrid (microkernel core)\n\n");
    
    vga_set_color(VGA_COLOR_LIGHT_GREEN, VGA_COLOR_BLACK);
    vga_puts("Initializing kernel subsystems...\n");
    vga_set_color(VGA_COLOR_LIGHT_GRAY, VGA_COLOR_BLACK);
}

/**
 * Kernel panic handler
 * Called when an unrecoverable error occurs
 */
void kernel_panic(const char* message) {
    // Disable interrupts to prevent further issues
    interrupts_disable();
    
    // Display panic message
    vga_set_color(VGA_COLOR_WHITE, VGA_COLOR_RED);
    vga_puts("\n\n=== KERNEL PANIC ===\n");
    vga_puts(message);
    vga_puts("\n");
    vga_puts("System halted.\n");
    
    // Halt the system
    for (;;) {
        asm volatile("hlt");
    }
}

/**
 * Assert failure handler
 */
void kernel_assert_fail(const char* expr, const char* file, int line) {
    vga_set_color(VGA_COLOR_YELLOW, VGA_COLOR_RED);
    vga_puts("\n=== ASSERTION FAILED ===\n");
    vga_puts("Expression: ");
    vga_puts(expr);
    vga_puts("\n");
    vga_puts("File: ");
    vga_puts(file);
    vga_puts("\n");
    vga_puts("Line: ");
    // Convert line number to string (simple implementation)
    char line_str[16];
    int i = 0;
    int temp = line;
    do {
        line_str[i++] = '0' + (temp % 10);
        temp /= 10;
    } while (temp > 0);
    line_str[i] = '\0';
    
    // Reverse the string
    for (int j = 0; j < i / 2; j++) {
        char tmp = line_str[j];
        line_str[j] = line_str[i - 1 - j];
        line_str[i - 1 - j] = tmp;
    }
    
    vga_puts(line_str);
    vga_puts("\n");
    
    kernel_panic("Assertion failed");
}
