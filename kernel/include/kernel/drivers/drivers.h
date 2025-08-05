/**
 * Orion OS - Device Drivers Header
 * Common driver interface definitions
 */

#ifndef KERNEL_DRIVERS_DRIVERS_H
#define KERNEL_DRIVERS_DRIVERS_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

// Driver types
typedef enum {
    DRIVER_CHARACTER = 0,
    DRIVER_BLOCK,
    DRIVER_NETWORK,
    DRIVER_GRAPHICS,
    DRIVER_SOUND,
    DRIVER_INPUT,
    DRIVER_OTHER
} driver_type_t;

// Driver structure
struct driver {
    char name[32];
    driver_type_t type;
    uint32_t version;
    bool initialized;
    
    // Driver operations
    int (*init)(struct driver* driver);
    int (*cleanup)(struct driver* driver);
    int (*read)(struct driver* driver, void* buffer, size_t count);
    int (*write)(struct driver* driver, const void* buffer, size_t count);
    int (*ioctl)(struct driver* driver, uint32_t cmd, void* arg);
    
    // Driver-specific data
    void* private_data;
    
    // Linked list
    struct driver* next;
};

// Driver management functions
void drivers_init(void);
int driver_register(struct driver* driver);
int driver_unregister(struct driver* driver);
struct driver* driver_find(const char* name);
int driver_init_all(void);

// Driver helper functions
int driver_alloc_major(void);
int driver_alloc_minor(int major);
void driver_free_major(int major);
void driver_free_minor(int major, int minor);

#endif // KERNEL_DRIVERS_DRIVERS_H
