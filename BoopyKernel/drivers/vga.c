#include <stddef.h>
#include <stdint.h>
#include <kernel/io.h>
#include <kernel/vga.h>

#define VGA_WIDTH 80
#define VGA_HEIGHT 25
#define TAB_WIDTH 4
#define VGA_MEMORY ((volatile uint16_t *)0xB8000)

static size_t terminal_row;
static size_t terminal_column;
static uint8_t terminal_color;
static volatile uint16_t *terminal_buffer = VGA_MEMORY;

static inline uint16_t vga_entry(unsigned char uc, uint8_t color) {
    return (uint16_t)uc | (uint16_t)color << 8;
}

static size_t vga_strlen(const char *str) {
    size_t len = 0;
    while (str[len]) {
        len++;
    }
    return len;
}

void terminal_update_cursor(void) {
    uint16_t pos = terminal_row * VGA_WIDTH + terminal_column;
    outb(0x3D4, 0x0F);
    outb(0x3D5, (uint8_t)(pos & 0xFF));
    outb(0x3D4, 0x0E);
    outb(0x3D5, (uint8_t)((pos >> 8) & 0xFF));
}

void terminal_initialize(void) {
    terminal_row = 0;
    terminal_column = 0;
    terminal_color = vga_entry_color(VGA_COLOR_LIGHT_GREY, VGA_COLOR_BLACK);

    for (size_t y = 0; y < VGA_HEIGHT; y++) {
        for (size_t x = 0; x < VGA_WIDTH; x++) {
            const size_t index = y * VGA_WIDTH + x;
            terminal_buffer[index] = vga_entry(' ', terminal_color);
        }
    }
    terminal_update_cursor();
}

void terminal_setcolor(uint8_t color) {
    terminal_color = color;
}

static void terminal_putentryat(char c, uint8_t color, size_t x, size_t y) {
    const size_t index = y * VGA_WIDTH + x;
    terminal_buffer[index] = vga_entry(c, color);
}

static void terminal_scroll(void) {
    const size_t total_chars = VGA_WIDTH * VGA_HEIGHT;
    for (size_t i = 0; i < total_chars - VGA_WIDTH; i++) {
        terminal_buffer[i] = terminal_buffer[i + VGA_WIDTH];
    }
    for (size_t i = total_chars - VGA_WIDTH; i < total_chars; i++) {
        terminal_buffer[i] = vga_entry(' ', terminal_color);
    }
}

void terminal_putchar(char c) {
    // 1. Handle Backspace
    if (c == '\b') {
        if (terminal_column > 0) {
            --terminal_column;
        } else if (terminal_row > 0) {
            --terminal_row;
            terminal_column = VGA_WIDTH - 1;
        }
        terminal_putentryat(' ', terminal_color, terminal_column, terminal_row);
        return;
    }

    // 2. Handle Newline
    if (c == '\n') {
        terminal_column = 0;
        ++terminal_row;
    }
    // 3. Handle Tab
    else if (c == '\t') {
        size_t spaces_to_add = TAB_WIDTH - (terminal_column % TAB_WIDTH);
        for (size_t i = 0; i < spaces_to_add; i++) {
            if (terminal_column == VGA_WIDTH) {
                terminal_column = 0;
                ++terminal_row;
                if (terminal_row == VGA_HEIGHT) {
                    terminal_scroll();
                    terminal_row = VGA_HEIGHT - 1;
                }
            }
            terminal_putentryat(' ', terminal_color, terminal_column, terminal_row);
            ++terminal_column;
        }
    }
    // 4. Handle Regular Characters
    else {
        if (terminal_column == VGA_WIDTH) {
            terminal_column = 0;
            ++terminal_row;
        }
        if (terminal_row == VGA_HEIGHT) {
            terminal_scroll();
            terminal_row = VGA_HEIGHT - 1;
        }
        terminal_putentryat(c, terminal_color, terminal_column, terminal_row);
        ++terminal_column;
    }

    // Final scroll check for newline or tab row overflows
    if (terminal_row == VGA_HEIGHT) {
        terminal_scroll();
        terminal_row = VGA_HEIGHT - 1;
    }
}

void terminal_write(const char *data, size_t size) {
    for (size_t i = 0; i < size; i++) {
        terminal_putchar(data[i]);
    }
    terminal_update_cursor();
}

void terminal_writestring(const char *data) {
    terminal_write(data, vga_strlen(data));
}
