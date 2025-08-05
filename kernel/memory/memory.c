/**
 * Orion OS - Memory Management Implementation
 * High-performance memory management for cloud workloads
 */

#include <kernel/memory.h>
#include <kernel/kernel.h>
#include <kernel/drivers/vga.h>
#include <kernel/arch/x86_64/arch.h>

// Memory management state
static struct {
    struct page_frame* free_pages;
    uint64_t total_pages;
    uint64_t free_page_count;
    uint64_t used_page_count;
    
    // Heap management
    void* heap_start;
    void* heap_end;
    size_t heap_size;
    
    // Statistics
    struct memory_stats stats;
    
    bool initialized;
} mem_state;

// Simple heap block structure
struct heap_block {
    size_t size;
    bool free;
    struct heap_block* next;
    struct heap_block* prev;
};

static struct heap_block* heap_head = NULL;

// External symbols from linker script
extern char __kernel_start[];
extern char __kernel_end[];
extern char __heap_start[];
extern char __heap_end[];

/**
 * Early memory initialization
 * Sets up basic memory management before paging is enabled
 */
void memory_early_init(void) {
    // Initialize heap pointers
    mem_state.heap_start = __heap_start;
    mem_state.heap_end = __heap_end;
    mem_state.heap_size = (char*)mem_state.heap_end - (char*)mem_state.heap_start;
    
    // Initialize heap with a single large block
    heap_head = (struct heap_block*)mem_state.heap_start;
    heap_head->size = mem_state.heap_size - sizeof(struct heap_block);
    heap_head->free = true;
    heap_head->next = NULL;
    heap_head->prev = NULL;
    
    // Initialize statistics
    mem_state.stats.heap_size = mem_state.heap_size;
    mem_state.stats.heap_free = heap_head->size;
    mem_state.stats.heap_used = 0;
    
    vga_puts("Memory: Early initialization complete\n");
}

/**
 * Full memory initialization
 * Sets up complete memory management after paging is enabled
 */
void memory_init(void) {
    // Detect available memory (simplified - in real implementation,
    // this would parse memory map from bootloader)
    mem_state.total_pages = 128 * 1024; // Assume 512MB for now
    mem_state.free_page_count = mem_state.total_pages - 256; // Reserve some pages
    mem_state.used_page_count = 256;
    
    // Update statistics
    mem_state.stats.total_pages = mem_state.total_pages;
    mem_state.stats.free_pages = mem_state.free_page_count;
    mem_state.stats.used_pages = mem_state.used_page_count;
    
    mem_state.initialized = true;
    
    vga_puts("Memory: Full initialization complete\n");
    vga_puts("Memory: Total pages: ");
    // Simple number printing (in real implementation, use proper printf)
    vga_puts("131072\n");
}

/**
 * Allocate a single page
 */
struct page_frame* alloc_page(void) {
    if (!mem_state.initialized || mem_state.free_page_count == 0) {
        return NULL;
    }
    
    // Simplified allocation - in real implementation, this would
    // manage a proper free list
    mem_state.free_page_count--;
    mem_state.used_page_count++;
    mem_state.stats.free_pages--;
    mem_state.stats.used_pages++;
    
    return (struct page_frame*)kmalloc(sizeof(struct page_frame));
}

/**
 * Free a page
 */
void free_page(struct page_frame* page) {
    if (!page) return;
    
    kfree(page);
    
    mem_state.free_page_count++;
    mem_state.used_page_count--;
    mem_state.stats.free_pages++;
    mem_state.stats.used_pages--;
}

/**
 * Kernel malloc implementation
 * Simple first-fit allocator
 */
void* kmalloc(size_t size) {
    if (size == 0) return NULL;
    
    // Align size to 8-byte boundary
    size = ALIGN_UP(size, 8);
    
    // Find a suitable free block
    struct heap_block* current = heap_head;
    while (current) {
        if (current->free && current->size >= size) {
            // Split block if necessary
            if (current->size > size + sizeof(struct heap_block)) {
                struct heap_block* new_block = (struct heap_block*)((char*)current + sizeof(struct heap_block) + size);
                new_block->size = current->size - size - sizeof(struct heap_block);
                new_block->free = true;
                new_block->next = current->next;
                new_block->prev = current;
                
                if (current->next) {
                    current->next->prev = new_block;
                }
                current->next = new_block;
                current->size = size;
            }
            
            current->free = false;
            mem_state.stats.heap_used += current->size;
            mem_state.stats.heap_free -= current->size;
            
            return (char*)current + sizeof(struct heap_block);
        }
        current = current->next;
    }
    
    return NULL; // Out of memory
}

/**
 * Kernel malloc with zero initialization
 */
void* kzalloc(size_t size) {
    void* ptr = kmalloc(size);
    if (ptr) {
        kmemset(ptr, 0, size);
    }
    return ptr;
}

/**
 * Kernel free implementation
 */
void kfree(void* ptr) {
    if (!ptr) return;
    
    struct heap_block* block = (struct heap_block*)((char*)ptr - sizeof(struct heap_block));
    block->free = true;
    
    mem_state.stats.heap_used -= block->size;
    mem_state.stats.heap_free += block->size;
    
    // Coalesce with next block if free
    if (block->next && block->next->free) {
        block->size += block->next->size + sizeof(struct heap_block);
        if (block->next->next) {
            block->next->next->prev = block;
        }
        block->next = block->next->next;
    }
    
    // Coalesce with previous block if free
    if (block->prev && block->prev->free) {
        block->prev->size += block->size + sizeof(struct heap_block);
        if (block->next) {
            block->next->prev = block->prev;
        }
        block->prev->next = block->next;
    }
}

/**
 * Memory copy function
 */
void* kmemcpy(void* dest, const void* src, size_t n) {
    char* d = (char*)dest;
    const char* s = (const char*)src;
    
    while (n--) {
        *d++ = *s++;
    }
    
    return dest;
}

/**
 * Memory set function
 */
void* kmemset(void* s, int c, size_t n) {
    char* p = (char*)s;
    
    while (n--) {
        *p++ = (char)c;
    }
    
    return s;
}

/**
 * Memory compare function
 */
int kmemcmp(const void* s1, const void* s2, size_t n) {
    const char* p1 = (const char*)s1;
    const char* p2 = (const char*)s2;
    
    while (n--) {
        if (*p1 != *p2) {
            return *p1 - *p2;
        }
        p1++;
        p2++;
    }
    
    return 0;
}

/**
 * Get memory statistics
 */
struct memory_stats memory_get_stats(void) {
    return mem_state.stats;
}

/**
 * Check if address is a kernel address
 */
bool memory_is_kernel_address(uint64_t addr) {
    return addr >= KERNEL_VIRTUAL_BASE;
}

/**
 * Check if address is a user address
 */
bool memory_is_user_address(uint64_t addr) {
    return addr < KERNEL_VIRTUAL_BASE;
}

/**
 * Print memory map (for debugging)
 */
void memory_print_map(void) {
    vga_puts("Memory Map:\n");
    vga_puts("  Kernel: ");
    vga_puts("0x100000\n");
    vga_puts("  Heap: ");
    vga_puts("0x200000\n");
    vga_puts("  Free pages: ");
    // In real implementation, convert numbers to strings
    vga_puts("Available\n");
}
