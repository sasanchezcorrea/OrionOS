/**
 * Orion OS - VGA Text Mode Driver Implementation
 * Provides early kernel output capabilities
 */

#include <kernel/drivers/vga.h>
#include <kernel/kernel.h>

// VGA state
static struct {
    uint16_t* buffer;
    int cursor_x;
    int cursor_y;
    uint8_t color;
    bool initialized;
} vga_state;

// Create VGA entry
static inline uint16_t vga_entry(unsigned char uc, uint8_t color) {
    return (uint16_t)uc | (uint16_t)color << 8;
}

// Create VGA color
static inline uint8_t vga_entry_color(vga_color_t fg, vga_color_t bg) {
    return fg | bg << 4;
}

/**
 * Initialize VGA driver
 */
void vga_init(void) {
    vga_state.buffer = (uint16_t*)VGA_MEMORY;
    vga_state.cursor_x = 0;
    vga_state.cursor_y = 0;
    vga_state.color = vga_entry_color(VGA_COLOR_LIGHT_GRAY, VGA_COLOR_BLACK);
    vga_state.initialized = true;
    
    vga_clear();
}

/**
 * Clear the screen
 */
void vga_clear(void) {
    if (!vga_state.initialized) return;
    
    for (size_t y = 0; y < VGA_HEIGHT; y++) {
        for (size_t x = 0; x < VGA_WIDTH; x++) {
            const size_t index = y * VGA_WIDTH + x;
            vga_state.buffer[index] = vga_entry(' ', vga_state.color);
        }
    }
    
    vga_state.cursor_x = 0;
    vga_state.cursor_y = 0;
}

/**
 * Set text color
 */
void vga_set_color(vga_color_t foreground, vga_color_t background) {
    vga_state.color = vga_entry_color(foreground, background);
}

/**
 * Set cursor position
 */
void vga_set_cursor(int x, int y) {
    if (x >= 0 && x < VGA_WIDTH && y >= 0 && y < VGA_HEIGHT) {
        vga_state.cursor_x = x;
        vga_state.cursor_y = y;
    }
}

/**
 * Get cursor position
 */
void vga_get_cursor(int* x, int* y) {
    if (x) *x = vga_state.cursor_x;
    if (y) *y = vga_state.cursor_y;
}

/**
 * Scroll screen up by one line
 */
void vga_scroll(void) {
    if (!vga_state.initialized) return;
    
    // Move all lines up
    for (size_t y = 0; y < VGA_HEIGHT - 1; y++) {
        for (size_t x = 0; x < VGA_WIDTH; x++) {
            const size_t dest_index = y * VGA_WIDTH + x;
            const size_t src_index = (y + 1) * VGA_WIDTH + x;
            vga_state.buffer[dest_index] = vga_state.buffer[src_index];
        }
    }
    
    // Clear bottom line
    for (size_t x = 0; x < VGA_WIDTH; x++) {
        const size_t index = (VGA_HEIGHT - 1) * VGA_WIDTH + x;
        vga_state.buffer[index] = vga_entry(' ', vga_state.color);
    }
    
    // Move cursor up
    if (vga_state.cursor_y > 0) {
        vga_state.cursor_y--;
    }
}

/**
 * Put a character at the current cursor position
 */
void vga_putchar(char c) {
    if (!vga_state.initialized) return;
    
    if (c == '\n') {
        vga_state.cursor_x = 0;
        vga_state.cursor_y++;
    } else if (c == '\r') {
        vga_state.cursor_x = 0;
    } else if (c == '\t') {
        vga_state.cursor_x = (vga_state.cursor_x + 8) & ~7;
    } else if (c == '\b') {
        if (vga_state.cursor_x > 0) {
            vga_state.cursor_x--;
        }
    } else {
        const size_t index = vga_state.cursor_y * VGA_WIDTH + vga_state.cursor_x;
        vga_state.buffer[index] = vga_entry(c, vga_state.color);
        vga_state.cursor_x++;
    }
    
    // Handle line wrap
    if (vga_state.cursor_x >= VGA_WIDTH) {
        vga_state.cursor_x = 0;
        vga_state.cursor_y++;
    }
    
    // Handle screen scroll
    if (vga_state.cursor_y >= VGA_HEIGHT) {
        vga_scroll();
    }
}

/**
 * Print a string
 */
void vga_puts(const char* str) {
    if (!str) return;
    
    while (*str) {
        vga_putchar(*str);
        str++;
    }
}

/**
 * Simple printf implementation for VGA
 */
void vga_printf(const char* format, ...) {
    if (!format) return;
    
    // Simple implementation - just handle %s, %d, %x for now
    // Full printf implementation would be much more complex
    
    const char* p = format;
    while (*p) {
        if (*p == '%' && *(p + 1)) {
            p++;
            switch (*p) {
                case '%':
                    vga_putchar('%');
                    break;
                case 's': {
                    // String argument - would need va_args for full implementation
                    vga_puts("(string)");
                    break;
                }
                case 'd':
                case 'x':
                    // Integer arguments - would need va_args for full implementation
                    vga_puts("(int)");
                    break;
                default:
                    vga_putchar('%');
                    vga_putchar(*p);
                    break;
            }
        } else {
            vga_putchar(*p);
        }
        p++;
    }
}
