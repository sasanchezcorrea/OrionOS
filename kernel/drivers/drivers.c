/**
 * Orion OS - Device Driver Management
 * Common driver infrastructure
 */

#include <kernel/drivers/drivers.h>
#include <kernel/kernel.h>
#include <kernel/drivers/vga.h>

// Driver registry
static struct {
    struct driver* drivers;
    int major_counter;
    bool initialized;
} driver_registry;

/**
 * Initialize driver subsystem
 */
void drivers_init(void) {
    driver_registry.drivers = NULL;
    driver_registry.major_counter = 1;
    driver_registry.initialized = true;
    
    vga_puts("Drivers: Subsystem initialized\n");
}

/**
 * Register a driver
 */
int driver_register(struct driver* driver) {
    if (!driver || !driver_registry.initialized) {
        return -1;
    }
    
    // Add to driver list
    driver->next = driver_registry.drivers;
    driver_registry.drivers = driver;
    
    vga_puts("Driver registered: ");
    vga_puts(driver->name);
    vga_puts("\n");
    
    return 0;
}

/**
 * Unregister a driver
 */
int driver_unregister(struct driver* driver) {
    if (!driver || !driver_registry.initialized) {
        return -1;
    }
    
    // Remove from driver list
    struct driver** current = &driver_registry.drivers;
    while (*current) {
        if (*current == driver) {
            *current = driver->next;
            return 0;
        }
        current = &(*current)->next;
    }
    
    return -1;
}

/**
 * Find a driver by name
 */
struct driver* driver_find(const char* name) {
    if (!name || !driver_registry.initialized) {
        return NULL;
    }
    
    struct driver* current = driver_registry.drivers;
    while (current) {
        if (kstrcmp(current->name, name) == 0) {
            return current;
        }
        current = current->next;
    }
    
    return NULL;
}

/**
 * Initialize all registered drivers
 */
int driver_init_all(void) {
    if (!driver_registry.initialized) {
        return -1;
    }
    
    struct driver* current = driver_registry.drivers;
    int initialized_count = 0;
    
    while (current) {
        if (current->init && current->init(current) == 0) {
            current->initialized = true;
            initialized_count++;
        }
        current = current->next;
    }
    
    vga_puts("Drivers: Initialized ");
    // In real implementation, convert number to string
    vga_puts("N drivers\n");
    
    return initialized_count;
}

/**
 * Allocate a major device number
 */
int driver_alloc_major(void) {
    return driver_registry.major_counter++;
}

/**
 * Allocate a minor device number
 */
int driver_alloc_minor(int major) {
    // Simplified implementation
    return 0;
}

/**
 * Free a major device number
 */
void driver_free_major(int major) {
    // Stub implementation
}

/**
 * Free a minor device number
 */
void driver_free_minor(int major, int minor) {
    // Stub implementation
}
