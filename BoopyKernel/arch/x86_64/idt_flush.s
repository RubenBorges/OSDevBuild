.section .text
.code64
.globl idt_flush
.type idt_flush, @function
idt_flush:
    lidt (%rdi)             /* 1st argument (idt_ptr_addr) is in RDI */
    ret
