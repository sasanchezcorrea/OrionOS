/**
 * Orion OS - VGA Text Mode Driver
 * Provides early kernel output capabilities
 */

#ifndef KERNEL_DRIVERS_VGA_H
#define KERNEL_DRIVERS_VGA_H

#include <stdint.h>
#include <stddef.h>

// VGA text mode constants
#define VGA_WIDTH 80
#define VGA_HEIGHT 25
#define VGA_MEMORY 0xB8000

// VGA color constants
typedef enum {
    VGA_COLOR_BLACK = 0,
    VGA_COLOR_BLUE = 1,
    VGA_COLOR_GREEN = 2,
    VGA_COLOR_CYAN = 3,
    VGA_COLOR_RED = 4,
    VGA_COLOR_MAGENTA = 5,
    VGA_COLOR_BROWN = 6,
    VGA_COLOR_LIGHT_GRAY = 7,
    VGA_COLOR_DARK_GRAY = 8,
    VGA_COLOR_LIGHT_BLUE = 9,
    VGA_COLOR_LIGHT_GREEN = 10,
    VGA_COLOR_LIGHT_CYAN = 11,
    VGA_COLOR_LIGHT_RED = 12,
    VGA_COLOR_LIGHT_MAGENTA = 13,
    VGA_COLOR_LIGHT_BROWN = 14,
    VGA_COLOR_YELLOW = 14,  // Alias for light brown
    VGA_COLOR_WHITE = 15,
} vga_color_t;

// VGA functions
void vga_init(void);
void vga_clear(void);
void vga_set_color(vga_color_t foreground, vga_color_t background);
void vga_putchar(char c);
void vga_puts(const char* str);
void vga_printf(const char* format, ...);
void vga_set_cursor(int x, int y);
void vga_get_cursor(int* x, int* y);
void vga_scroll(void);

#endif // KERNEL_DRIVERS_VGA_H
