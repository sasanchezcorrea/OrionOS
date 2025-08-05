/**
 * x86_64 Interrupt Handling
 * Orion OS - High-performance operating system
 */

#include <kernel/arch/x86_64/interrupts.h>
#include <kernel/kernel.h>

// Forward declarations
extern void idt_load(uint64_t idt_ptr);

// Interrupt Descriptor Table
static struct idt_entry idt[256];
static struct idt_ptr idt_pointer;

// Initialize interrupt handling
void interrupts_init(void) {
    // Set up IDT pointer
    idt_pointer.limit = sizeof(idt) - 1;
    idt_pointer.base = (uint64_t)&idt;
    
    // Initialize all IDT entries to default
    for (int i = 0; i < 256; i++) {
        idt_set_gate(i, (uint64_t)default_interrupt_handler, 0x08, 0x8E);
    }
    
    // Load the IDT
    idt_load((uint64_t)&idt_pointer);
}

// Enable interrupts
void interrupts_enable(void) {
    __asm__ volatile ("sti");
}

// Disable interrupts
void interrupts_disable(void) {
    __asm__ volatile ("cli");
}

// Set an IDT gate
void idt_set_gate(uint8_t num, uint64_t base, uint16_t sel, uint8_t flags) {
    idt[num].base_lo = base & 0xFFFF;
    idt[num].base_mid = (base >> 16) & 0xFFFF;
    idt[num].base_hi = (base >> 32) & 0xFFFFFFFF;
    
    idt[num].sel = sel;
    idt[num].always0 = 0;
    idt[num].flags = flags;
    idt[num].reserved = 0;
}

// Default interrupt handler
void default_interrupt_handler(void) {
    // For now, just return
    // In a real implementation, this would handle unexpected interrupts
}

// Assembly stub for IDT loading
__asm__ (
    ".global idt_load\n"
    "idt_load:\n"
    "    lidt (%rdi)\n"
    "    ret\n"
);
