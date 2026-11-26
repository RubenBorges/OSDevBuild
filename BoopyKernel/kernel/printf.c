#include <stdarg.h>
#include <stddef.h>
#include <kernel/format.h>
#include <kernel/printf.h>
#include <kernel/serial.h>
#include <kernel/vga.h>

static void console_out(char c, void *ctx) {
    (void)ctx;
    if (c == '\n') {
        serial_putchar('\r'); /* Serial consoles need CR+LF */
    }
    serial_putchar(c);
    terminal_putchar(c);
}

int kvprintf(const char *fmt, va_list args) {
    int ret = kvformat(console_out, NULL, fmt, args);
    terminal_update_cursor(); /* Sync cursor once at the end of the string */
    return ret;
}

int kprintf(const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    int ret = kvprintf(fmt, args);
    va_end(args);
    return ret;
}
