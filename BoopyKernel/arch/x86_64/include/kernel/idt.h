#ifndef IDT_H
#define IDT_H

#include <stdint.h>

// Defines an IDT entry (16 bytes in 64-bit Long Mode)
struct idt_entry {
    uint16_t base_low;   // Bits 0..15 of the handler function address
    uint16_t sel;        // Kernel code segment selector (from your 64-bit GDT)
    uint8_t  ist;        // Bits 0..2: Interrupt Stack Table offset (0 = don't switch), bits 3..7: zero
    uint8_t  flags;      // Gate Type, DPL, and Present bit (e.g., 0x8E)
    uint16_t base_mid;   // Bits 16..31 of the handler function address
    uint32_t base_high;  // Bits 32..63 of the handler function address
    uint32_t reserved;   // Always zero
} __attribute__((packed));

// Pointer structure passed to the `lidt` instruction
struct idt_ptr {
    uint16_t limit;      // Size of IDT in bytes - 1 (4095 for 256 entries)
    uint64_t base;       // 64-bit virtual address of the first idt_entry struct
} __attribute__((packed));

void idt_set_gate(uint8_t num, uint64_t base, uint16_t sel, uint8_t flags, uint8_t ist);
void idt_init(void);

#endif
