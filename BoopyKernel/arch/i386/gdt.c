#include "../i386/include/kernel/gdt.h"

struct gdt_entry {
    uint16_t limit_low;
    uint16_t base_low;
    uint8_t  base_mid;
    uint8_t  access;
    uint8_t  granularity;
    uint8_t  base_high;
} __attribute__((packed));

struct gdt_ptr {
    uint16_t limit;
    uint32_t base;
} __attribute__((packed));

/* Defined in gdt_flush.S */
extern void gdt_flush(uint32_t gdt_ptr_addr);
extern void tss_flush(uint16_t tss_selector);

static struct gdt_entry gdt[6];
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

static void write_tss(int num, uint16_t ss0, uint32_t esp0) {
    uint32_t base  = (uint32_t)&tss;
    uint32_t limit = sizeof(tss) - 1;

    /* Zero out the TSS structure without needing <string.h> */
    uint8_t *ptr = (uint8_t *)&tss;
    for (uint32_t i = 0; i < sizeof(tss); i++) {
        ptr[i] = 0;
    }

    tss.ss0  = ss0;
    tss.esp0 = esp0;

    /* Setting CS/SS/DS/ES/FS/GS with RPL 3 allows switching to Ring 3 if needed */
    tss.cs = GDT_KERNEL_CODE_SEL | 0x03;
    tss.ss = tss.ds = tss.es = tss.fs = tss.gs = GDT_KERNEL_DATA_SEL | 0x03;
    tss.iomap_base = sizeof(tss);

    /* Access 0x89 = Present (1) | DPL (00) | System (0) | 32-bit Available TSS (1001) */
    /* Granularity 0x00 = Byte granularity (1-byte units, 32-bit) */
    gdt_set_gate(num, base, limit, 0x89, 0x00);
}

void gdt_init(void) {
    gp.limit = (uint16_t)(sizeof(gdt) - 1);
    gp.base  = (uint32_t)&gdt;

    /* 0x00: Null descriptor */
    gdt_set_gate(0, 0, 0, 0, 0);

    /* 0x08: Kernel Code (Ring 0, RX) */
    gdt_set_gate(1, 0, 0xFFFFF, 0x9A, 0xCF);

    /* 0x10: Kernel Data (Ring 0, RW) */
    gdt_set_gate(2, 0, 0xFFFFF, 0x92, 0xCF);

    /* 0x18: User Code (Ring 3, RX) */
    gdt_set_gate(3, 0, 0xFFFFF, 0xFA, 0xCF);

    /* 0x20: User Data (Ring 3, RW) */
    gdt_set_gate(4, 0, 0xFFFFF, 0xF2, 0xCF);

    /* 0x28: Task State Segment (initial esp0 = 0; update during context switch) */
    write_tss(5, GDT_KERNEL_DATA_SEL, 0x0);

    gdt_flush((uint32_t)&gp);
    tss_flush(GDT_TSS_SEL);
}

void tss_set_kernel_stack(uint32_t stack) {
    tss.esp0 = stack;
}
