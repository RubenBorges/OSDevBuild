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
    uint32_t reserved0;
    uint64_t rsp0;       /* Offset 4: Kernel stack loaded on Ring 3 -> Ring 0 */
    uint64_t rsp1;
    uint64_t rsp2;
    uint64_t reserved1;
    uint64_t ist1;       /* Interrupt Stack Table pointers */
    uint64_t ist2;
    uint64_t ist3;
    uint64_t ist4;
    uint64_t ist5;
    uint64_t ist6;
    uint64_t ist7;
    uint64_t reserved2;
    uint16_t reserved3;
    uint16_t iomap_base;
} __attribute__((packed));

void gdt_init(void);
void tss_set_kernel_stack(uint64_t stack);

#endif
