#include "../x86_64/include/kernel/gdt.h"
#include <stdint.h>

struct gdt_entry {
    uint16_t limit_low;
    uint16_t base_low;
    uint8_t  base_mid;
    uint8_t  access;
    uint8_t  granularity;
    uint8_t  base_high;
} __attribute__((packed));

/* 64-bit TSS System Descriptor takes 16 bytes (two 8-byte GDT slots) */
struct tss_descriptor {
    uint16_t limit_low;
    uint16_t base_low;
    uint8_t  base_mid;
    uint8_t  access;
    uint8_t  granularity;
    uint8_t  base_high;
    uint32_t base_upper;
    uint32_t reserved;
} __attribute__((packed));

struct gdt_ptr {
    uint16_t limit;
    uint64_t base;
} __attribute__((packed));

/* Defined in gdt_flush.s (System V AMD64 ABI: 1st arg in RDI) */
extern void gdt_flush(uint64_t gdt_ptr_addr);
extern void tss_flush(uint16_t tss_selector);

/* 5 standard entries (0..4) + 2 entries for 16-byte TSS (5..6) = 7 */
static struct gdt_entry gdt[7];
static struct gdt_ptr   gp;
static struct tss_entry tss;

static void gdt_set_gate(int num, uint32_t base, uint32_t limit, uint8_t access, uint8_t gran) {
    gdt[num].base_low    = (uint16_t)(base & 0xFFFF);
    gdt[num].base_mid    = (uint8_t)((base >> 16) & 0xFF);
    gdt[num].base_high   = (uint8_t)((base >> 24) & 0xFF);

    gdt[num].limit_low   = (uint16_t)(limit & 0xFFFF);
    gdt[num].granularity = (uint8_t)((limit >> 16) & 0x0F);
    gdt[num].granularity |= (uint8_t)(gran & 0xF0);
    gdt[num].access      = access;
}

static void write_tss(int num, uint64_t rsp0) {
    uint64_t base  = (uint64_t)&tss;
    uint32_t limit = sizeof(tss) - 1;

    uint8_t *ptr = (uint8_t *)&tss;
    for (uint32_t i = 0; i < sizeof(tss); i++) {
        ptr[i] = 0;
    }

    tss.rsp0 = rsp0;
    tss.iomap_base = sizeof(tss);

    struct tss_descriptor *desc = (struct tss_descriptor *)&gdt[num];
    desc->limit_low   = (uint16_t)(limit & 0xFFFF);
    desc->base_low    = (uint16_t)(base & 0xFFFF);
    desc->base_mid    = (uint8_t)((base >> 16) & 0xFF);
    desc->access      = 0x89; /* Present | DPL 0 | 64-bit Available TSS (0x9) */
    desc->granularity = (uint8_t)((limit >> 16) & 0x0F);
    desc->base_high   = (uint8_t)((base >> 24) & 0xFF);
    desc->base_upper  = (uint32_t)((base >> 32) & 0xFFFFFFFF);
    desc->reserved    = 0;
}

void gdt_init(void) {
    gp.limit = (uint16_t)(sizeof(gdt) - 1);
    gp.base  = (uint64_t)&gdt;

    /* 0x00: Null descriptor */
    gdt_set_gate(0, 0, 0, 0, 0);

    /* 0x08: Kernel Code (Ring 0, RX, Long Mode L=1 -> gran 0x20) */
    gdt_set_gate(1, 0, 0xFFFFF, 0x9A, 0x20);

    /* 0x10: Kernel Data (Ring 0, RW) */
    gdt_set_gate(2, 0, 0xFFFFF, 0x92, 0x00);

    /* 0x18: User Code (Ring 3, RX, Long Mode L=1 -> gran 0x20) */
    gdt_set_gate(3, 0, 0xFFFFF, 0xFA, 0x20);

    /* 0x20: User Data (Ring 3, RW) */
    gdt_set_gate(4, 0, 0xFFFFF, 0xF2, 0x00);

    /* 0x28: 64-bit TSS (occupies entries 5 and 6) */
    write_tss(5, 0x0);

    gdt_flush((uint64_t)&gp);
    tss_flush(GDT_TSS_SEL);
}

void tss_set_kernel_stack(uint64_t stack) {
    tss.rsp0 = stack;
}
