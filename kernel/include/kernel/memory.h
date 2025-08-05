/**
 * Orion OS - Memory Management Header
 * Defines memory management structures and functions
 */

#ifndef KERNEL_MEMORY_H
#define KERNEL_MEMORY_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

// Page size constants
#ifndef PAGE_SIZE
#define PAGE_SIZE 4096
#endif
#define PAGE_SHIFT 12
#define PAGE_MASK (PAGE_SIZE - 1)

// Memory layout constants
#define KERNEL_HEAP_START 0xFFFFFFFF80000000UL
#define KERNEL_HEAP_SIZE  (16 * 1024 * 1024)  // 16MB initial heap

// Page flags
#define PAGE_PRESENT    (1 << 0)
#define PAGE_WRITABLE   (1 << 1)
#define PAGE_USER       (1 << 2)
#define PAGE_WRITETHROUGH (1 << 3)
#define PAGE_CACHE_DISABLE (1 << 4)
#define PAGE_ACCESSED   (1 << 5)
#define PAGE_DIRTY      (1 << 6)
#define PAGE_HUGE       (1 << 7)
#define PAGE_GLOBAL     (1 << 8)
#define PAGE_NO_EXECUTE (1UL << 63)

// Memory allocation flags
#define KMALLOC_ZERO    (1 << 0)
#define KMALLOC_ATOMIC  (1 << 1)
#define KMALLOC_DMA     (1 << 2)

// Memory statistics
struct memory_stats {
    uint64_t total_pages;
    uint64_t free_pages;
    uint64_t used_pages;
    uint64_t cached_pages;
    uint64_t heap_size;
    uint64_t heap_used;
    uint64_t heap_free;
};

// Memory region descriptor
struct memory_region {
    uint64_t start;
    uint64_t end;
    uint64_t size;
    uint32_t type;
    uint32_t flags;
};

// Memory region types
enum memory_region_type {
    MEMORY_AVAILABLE = 1,
    MEMORY_RESERVED = 2,
    MEMORY_ACPI_RECLAIMABLE = 3,
    MEMORY_ACPI_NVS = 4,
    MEMORY_BAD = 5,
    MEMORY_KERNEL = 6,
    MEMORY_INITRD = 7,
};

// Page frame allocator
struct page_frame {
    uint64_t address;
    uint32_t ref_count;
    uint32_t flags;
    struct page_frame* next;
};

// Memory management functions
void memory_early_init(void);
void memory_init(void);
void memory_print_map(void);
struct memory_stats memory_get_stats(void);

// Page frame allocation
struct page_frame* alloc_page(void);
struct page_frame* alloc_pages(size_t count);
void free_page(struct page_frame* page);
void free_pages(struct page_frame* page, size_t count);

// Virtual memory management
void* map_page(uint64_t virtual_addr, uint64_t physical_addr, uint64_t flags);
void unmap_page(uint64_t virtual_addr);
uint64_t get_physical_address(uint64_t virtual_addr);
bool is_mapped(uint64_t virtual_addr);

// Kernel heap allocation
void* kmalloc(size_t size);
void* kzalloc(size_t size);
void* krealloc(void* ptr, size_t size);
void kfree(void* ptr);

// Aligned allocation
void* kmalloc_aligned(size_t size, size_t alignment);
void* kzalloc_aligned(size_t size, size_t alignment);

// Memory utility functions
void* kmemcpy(void* dest, const void* src, size_t n);
void* kmemset(void* s, int c, size_t n);
int kmemcmp(const void* s1, const void* s2, size_t n);

// Memory protection
int mprotect(void* addr, size_t len, int prot);
int munmap(void* addr, size_t len);

// Memory debugging
void memory_dump_heap(void);
void memory_check_corruption(void);
bool memory_is_kernel_address(uint64_t addr);
bool memory_is_user_address(uint64_t addr);

#endif // KERNEL_MEMORY_H
