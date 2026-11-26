/* Multiboot 1 Constants */
.set ALIGN,    1 PDPT, PDPT[0] -> PD (Present + Writable = 0x03) */
    movl $pdpt_table, %eax
    orl  $0x03, %eax
    movl %eax, pml4_table

    movl $pd_table, %eax
    orl  $0x03, %eax
    movl %eax, pdpt_table

    /* Map 512 x 2 MiB huge pages (1 GiB total) in PD */
    movl $0, %ecx
.map_pd:
    movl $0x200000, %eax              /* 2 MiB */
    mull %ecx                         /* EDX:EAX = 2 MiB * ECX */
    orl  $0x83, %eax                  /* Present (1) | Writable (2) | Huge Page 2MiB (0x80) */
    movl %eax, pd_table(,%ecx,8)
    movl %edx, pd_table+4(,%ecx,8)
    incl %ecx
    cmpl $512, %ecx
    jne  .map_pd

    /* Load PML4 physical address into CR3 */
    movl $pml4_table, %eax
    movl %eax, %cr3

    /* Enable PAE (CR4 bit 5) */
    movl %cr4, %eax
    orl  $(1 << 5), %eax
    movl %eax, %cr4

    /* Enable Long Mode in IA32_EFER MSR (0xC0000080, bit 8) */
    movl $0xC0000080, %ecx
    rdmsr
    orl  $(1 << 8), %eax
    wrmsr

    /* Enable Paging (CR0 bit 31) */
    movl %cr0, %eax
    orl  $(1 << 31), %eax
    movl %eax, %cr0

    /* Load temporary 64-bit GDT and far-jump to 64-bit code segment */
    lgdt boot_gdt_ptr
    ljmp $0x08, $_start64

/* ========================================================================= */
/* 64-BIT LONG MODE ENTRY                                                    */
/* ========================================================================= */
.code64
_start64:
    movw $0x10, %ax
    movw %ax, %ds
    movw %ax, %es
    movw %ax, %fs
    movw %ax, %gs
    movw %ax, %ss

    /* Ensure 16-byte stack alignment per System V AMD64 ABI */
    movq $stack_top, %rsp
    andq $-16, %rsp

    /* Zero-extend saved Multiboot arguments in RDI (magic) and RSI (info ptr) */
    movl %edi, %edi
    movl %esi, %esi

    call kernel_main

    cli
1:  hlt
    jmp 1b
