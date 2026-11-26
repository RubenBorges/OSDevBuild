.section .text
.globl gdt_flush
.type gdt_flush, @function
gdt_flush:
    movl 4(%esp), %eax
    lgdt (%eax)

    movw $0x10, %ax         /* GDT_KERNEL_DATA_SEL */
    movw %ax, %ds
    movw %ax, %es
    movw %ax, %fs
    movw %ax, %gs
    movw %ax, %ss

    ljmp $0x08, $.reload_cs /* Far jump loads GDT_KERNEL_CODE_SEL into CS */
.reload_cs:
    ret

.globl tss_flush
.type tss_flush, @function
tss_flush:
    movw 4(%esp), %ax
    ltr %ax                 /* Load Task Register with 0x28 */
    ret
