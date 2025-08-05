/**
 * Orion OS - x86_64 Paging Header
 * Virtual memory management definitions
 */

#ifndef KERNEL_ARCH_X86_64_PAGING_H
#define KERNEL_ARCH_X86_64_PAGING_H

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <kernel/memory.h>

// Additional x86_64-specific page table entry flags
#define PTE_WRITE_THROUGH (1UL << 3)
#define PTE_CACHE_DISABLE (1UL << 4)
#define PTE_ACCESSED    (1UL << 5)
#define PTE_DIRTY       (1UL << 6)
#define PTE_HUGE        (1UL << 7)
#define PTE_GLOBAL      (1UL << 8)
#define PTE_NO_EXECUTE  (1UL << 63)

// Use flags from memory.h
#define PAGE_WRITE      PAGE_WRITABLE

// Page directory structure
typedef struct {
    uint64_t tables[512]; // Page directory entries
} page_directory_t;

// Virtual memory layout
#define KERNEL_VMA_BASE     0xFFFFFFFF80000000UL
#define USER_VMA_BASE       0x0000000000400000UL
#define USER_VMA_END        0x0000800000000000UL

// Page size constants
#define PAGE_SIZE_4K    0x1000
#define PAGE_SIZE_2M    0x200000
#define PAGE_SIZE_1G    0x40000000

// Paging functions
void paging_init(void);
void paging_enable(void);
void paging_disable(void);
void page_directory_load(uint64_t directory);
void page_map(uint64_t virtual_addr, uint64_t physical_addr, uint64_t flags);
void page_unmap(uint64_t virtual_addr);

// Legacy function names for compatibility
#define paging_map_page page_map
#define paging_unmap_page page_unmap
uint64_t paging_get_physical(uint64_t virtual_addr);
bool paging_is_mapped(uint64_t virtual_addr);

// Page table management
uint64_t* paging_get_page_table(void);
void paging_set_page_table(uint64_t* page_table);
void paging_flush_tlb(void);
void paging_flush_page(uint64_t virtual_addr);

// Memory protection
int paging_protect(uint64_t virtual_addr, size_t size, uint64_t flags);
int paging_unprotect(uint64_t virtual_addr, size_t size);

#endif // KERNEL_ARCH_X86_64_PAGING_H
