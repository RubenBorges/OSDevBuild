#include "../x86_64/include/kernel/idt.h"

static struct idt_entry idt[256];
static struct idt_ptr   idtp;

/* Defined in idt_flush.s (System V AMD64 ABI: 1st arg in RDI) */
extern void idt_flush(uint64_t idt_ptr_addr);

void idt_set_gate(uint8_t num, uint64_t base, uint16_t sel, uint8_t flags, uint8_t ist) {
    idt[num].base_low  = (uint16_t)(base & 0xFFFF);
    idt[num].base_mid  = (uint16_t)((base >> 16) & 0xFFFF);
    idt[num].base_high = (uint32_t)((base >> 32) & 0xFFFFFFFF);
    idt[num].sel       = sel;
    idt[num].ist       = ist & 0x07;
    idt[num].flags     = flags;
    idt[num].reserved  = 0;
}

void idt_init(void) {
    idtp.limit = (uint16_t)(sizeof(idt) - 1);
    idtp.base  = (uint64_t)&idt;

    uint8_t *ptr = (uint8_t *)&idt;
    for (uint32_t i = 0; i < sizeof(idt); i++) {
        ptr[i] = 0;
    }

    idt_flush((uint64_t)&idtp);
}
