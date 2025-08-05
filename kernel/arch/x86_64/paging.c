/**
 * x86_64 Paging Management
 * Orion OS - High-performance operating system
 */

#include <kernel/arch/x86_64/paging.h>
#include <kernel/memory.h>
#include <kernel/kernel.h>

// Page directory and tables
static page_directory_t kernel_directory;
static uint64_t *page_tables[512]; // Up to 512 page tables

// Initialize paging
void paging_init(void) {
    // For now, set up identity mapping for first 2MB
    // This is a basic implementation
    
    // Clear the page directory
    for (int i = 0; i < 512; i++) {
        kernel_directory.tables[i] = 0;
    }
    
    // Create first page table for first 2MB
    page_tables[0] = (uint64_t*)0x100000; // Use address after kernel
    
    // Identity map first 2MB (512 pages of 4KB each)
    for (int i = 0; i < 512; i++) {
        page_tables[0][i] = (i * 0x1000) | PAGE_PRESENT | PAGE_WRITABLE;
    }
    
    // Set first entry in page directory
    kernel_directory.tables[0] = (uint64_t)page_tables[0] | PAGE_PRESENT | PAGE_WRITABLE;
    
    // Load page directory into CR3
    page_directory_load((uint64_t)&kernel_directory);
    
    // Enable paging
    paging_enable();
}

// Enable paging
void paging_enable(void) {
    uint64_t cr0;
    __asm__ volatile ("mov %%cr0, %0" : "=r" (cr0));
    cr0 |= 0x80000000; // Set PG bit
    __asm__ volatile ("mov %0, %%cr0" : : "r" (cr0));
}

// Disable paging
void paging_disable(void) {
    uint64_t cr0;
    __asm__ volatile ("mov %%cr0, %0" : "=r" (cr0));
    cr0 &= ~0x80000000; // Clear PG bit
    __asm__ volatile ("mov %0, %%cr0" : : "r" (cr0));
}

// Load page directory
void page_directory_load(uint64_t directory) {
    __asm__ volatile ("mov %0, %%cr3" : : "r" (directory));
}

// Map a virtual page to a physical page
void page_map(uint64_t virtual_addr, uint64_t physical_addr, uint64_t flags) {
    uint32_t page_dir_index = (virtual_addr >> 22) & 0x3FF;
    uint32_t page_table_index = (virtual_addr >> 12) & 0x3FF;
    
    // Check if page table exists
    if (!(kernel_directory.tables[page_dir_index] & PAGE_PRESENT)) {
        // Need to create page table
        // For now, just return (would need proper allocation)
        return;
    }
    
    // Get page table
    uint64_t *page_table = (uint64_t*)(kernel_directory.tables[page_dir_index] & ~0xFFF);
    
    // Set page entry
    page_table[page_table_index] = physical_addr | flags;
}

// Unmap a virtual page
void page_unmap(uint64_t virtual_addr) {
    uint32_t page_dir_index = (virtual_addr >> 22) & 0x3FF;
    uint32_t page_table_index = (virtual_addr >> 12) & 0x3FF;
    
    // Check if page table exists
    if (!(kernel_directory.tables[page_dir_index] & PAGE_PRESENT)) {
        return;
    }
    
    // Get page table
    uint64_t *page_table = (uint64_t*)(kernel_directory.tables[page_dir_index] & ~0xFFF);
    
    // Clear page entry
    page_table[page_table_index] = 0;
    
    // Invalidate TLB entry
    __asm__ volatile ("invlpg (%0)" : : "r" (virtual_addr) : "memory");
}
