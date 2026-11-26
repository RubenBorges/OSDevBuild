#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include <kernel/gdt.h>
#include <kernel/idt.h>
#include <kernel/printf.h>
#include <kernel/serial.h>
#include <kernel/vga.h>

#if defined(__linux__)
#error "You are not using a cross-compiler, you will most certainly run into trouble"
#endif

#if !defined(__i386__) && !defined(__x86_64__)
#error "This needs to be compiled with an i686-elf or x86_64-elf cross-compiler"
#endif

void kernel_main(void) {
    gdt_init();
    idt_init();

    serial_init();
    terminal_initialize();

    kprintf("Hello, BoopyKernel World!\n");
    kprintf("Hex test: %#010x | Signed: %+d | Ptr: %p\n", 0xdeadbeef, -42, (void *)0xB8000);

    terminal_setcolor(vga_entry_color(VGA_COLOR_LIGHT_GREEN, VGA_COLOR_BLACK));
    kprintf("Drivers initialized successfully.\n");
}
