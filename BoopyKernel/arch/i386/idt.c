#include "../i386/include/kernel/idt.h"
#include <stdint.h>

static struct idt_entry idt[256];
static struct idt_ptr   idtp;

/* Defined in arch/i386/idt_flush.s */
extern void idt_flush(uint32_t idt_ptr_addr);

void idt_set_gate(uint8_t num, uint32_t base, uint16_t sel, uint8_t flags) {
    idt[num].base_low  = (uint16_t)(base & 0xFFFF);
    idt[num].base_high = (uint16_t)((base >> 16) & 0xFFFF);
    idt[num].sel       = sel;
    idt[num].always0   = 0;
    idt[num].flags     = flags;
}

void idt_init(void) {
    idtp.limit = (uint16_t)(sizeof(idt) - 1);
    idtp.base  = (uint32_t)&idt;

    uint8_t *ptr = (uint8_t *)&idt;
    for (uint32_t i = 0; i < sizeof(idt); i++) {
        ptr[i] = 0;
    }

    idt_flush((uint32_t)&idtp);
}
