#ifndef GDT_H
#define GDT_H

#include <stdint.h>

/* Segment selectors (byte offsets into GDT; Ring 3 selectors OR'd with RPL 3) */
#define GDT_NULL_SEL        0x00
#define GDT_KERNEL_CODE_SEL 0x08
#define GDT_KERNEL_DATA_SEL 0x10
#define GDT_USER_CODE_SEL   0x1B /* 0x18 | 3 */
#define GDT_USER_DATA_SEL   0x23 /* 0x20 | 3 */
#define GDT_TSS_SEL         0x28

struct tss_entry {
    uint32_t prev_tss;
    uint32_t esp0;       /* Kernel stack pointer loaded on Ring 3 -> Ring 0 interrupt */
    uint32_t ss0;        /* Kernel stack segment loaded on Ring 3 -> Ring 0 interrupt */
    uint32_t esp1;
    uint32_t ss1;
    uint32_t esp2;
    uint32_t ss2;
    uint32_t cr3;
    uint32_t eip;
    uint32_t eflags;
    uint32_t eax, ecx, edx, ebx;
    uint32_t esp, ebp, esi, edi;
    uint32_t es, cs, ss, ds, fs, gs;
    uint32_t ldt;
    uint16_t trap;
    uint16_t iomap_base;
} __attribute__((packed));

void gdt_init(void);
void tss_set_kernel_stack(uint32_t stack);

#endif
