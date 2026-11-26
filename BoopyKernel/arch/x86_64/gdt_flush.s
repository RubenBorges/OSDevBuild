.section .text
.code64
.globl gdt_flush
.type gdt_flush, @function
gdt_flush:
    lgdt (%rdi)             /* 1st argument (gdt_ptr_addr) is in RDI */

    movw $0x10, %ax         /* GDT_KERNEL_DATA_SEL */
    movw %ax, %ds
    movw %ax, %es
    movw %ax, %fs
    movw %ax, %gs
    movw %ax, %ss

    /* Reload CS via far return (lretq) since far ljmp is invalid in 64-bit mode */
    pushq $0x08             /* GDT_KERNEL_CODE_SEL */
    leaq .reload_cs(%rip), %rax
    pushq %rax
    lretq
.reload_cs:
    ret

.globl tss_flush
.type tss_flush, @function
tss_flush:
    movw %di, %ax           /* 1st argument (tss_selector) is in DI */
    ltr %ax
    ret
