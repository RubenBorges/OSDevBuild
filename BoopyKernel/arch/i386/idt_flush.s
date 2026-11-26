.section .text
.globl idt_flush
.type idt_flush, @function
idt_flush:
    movl 4(%esp), %eax      /* Get the pointer to the IDT passed from C */
    lidt (%eax)             /* Load the IDT pointer into the IDTR register */
    ret
