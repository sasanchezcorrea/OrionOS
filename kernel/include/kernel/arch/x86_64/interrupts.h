/**
 * Orion OS - x86_64 Interrupts Header
 * Interrupt handling definitions
 */

#ifndef KERNEL_ARCH_X86_64_INTERRUPTS_H
#define KERNEL_ARCH_X86_64_INTERRUPTS_H

#include <stdint.h>
#include <stdbool.h>

// IDT Entry structure
struct idt_entry {
    uint16_t base_lo;   // Lower 16 bits of handler address
    uint16_t sel;       // Kernel segment selector
    uint8_t always0;    // Always 0
    uint8_t flags;      // Flags
    uint16_t base_mid;  // Middle 16 bits of handler address
    uint32_t base_hi;   // Upper 32 bits of handler address
    uint32_t reserved;  // Reserved, must be 0
} __attribute__((packed));

// IDT Pointer structure
struct idt_ptr {
    uint16_t limit;     // Size of IDT - 1
    uint64_t base;      // Address of IDT
} __attribute__((packed));

// Interrupt numbers
#define INT_DIVIDE_ERROR        0
#define INT_DEBUG               1
#define INT_NMI                 2
#define INT_BREAKPOINT          3
#define INT_OVERFLOW            4
#define INT_BOUND_RANGE         5
#define INT_INVALID_OPCODE      6
#define INT_DEVICE_NOT_AVAIL    7
#define INT_DOUBLE_FAULT        8
#define INT_INVALID_TSS         10
#define INT_SEGMENT_NOT_PRESENT 11
#define INT_STACK_FAULT         12
#define INT_GENERAL_PROTECTION  13
#define INT_PAGE_FAULT          14
#define INT_FPU_ERROR           16
#define INT_ALIGNMENT_CHECK     17
#define INT_MACHINE_CHECK       18
#define INT_SIMD_EXCEPTION      19

// Hardware interrupt numbers
#define IRQ_TIMER               0
#define IRQ_KEYBOARD            1
#define IRQ_CASCADE             2
#define IRQ_SERIAL2             3
#define IRQ_SERIAL1             4
#define IRQ_PARALLEL2           5
#define IRQ_FLOPPY              6
#define IRQ_PARALLEL1           7
#define IRQ_RTC                 8
#define IRQ_MOUSE               12
#define IRQ_COPROCESSOR         13
#define IRQ_IDE_PRIMARY         14
#define IRQ_IDE_SECONDARY       15

// Interrupt handler type
typedef void (*interrupt_handler_t)(uint64_t vector, uint64_t error_code);

// Function declarations
void interrupts_init(void);
void interrupts_enable(void);
void interrupts_disable(void);
void idt_set_gate(uint8_t num, uint64_t base, uint16_t sel, uint8_t flags);
void default_interrupt_handler(void);

// Interrupt management
void interrupts_init(void);
void interrupts_enable(void);
void interrupts_disable(void);
bool interrupts_enabled(void);
void interrupt_register_handler(uint8_t vector, interrupt_handler_t handler);
void interrupt_unregister_handler(uint8_t vector);

// IRQ management
void irq_enable(uint8_t irq);
void irq_disable(uint8_t irq);
void irq_mask(uint8_t irq);
void irq_unmask(uint8_t irq);

#endif // KERNEL_ARCH_X86_64_INTERRUPTS_H
