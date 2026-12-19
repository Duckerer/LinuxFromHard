.code32
.section .text
.global _start
.global lfh32_jump_kernel
.global lfh64_boot

_start:
    movl $0x10,%eax
    movw %ax,%ds
    movw %ax,%es
    movw %ax,%fs
    movw %ax,%gs
    movw %ax,%ss
    movl $0x80000,%esp
    cld
    call lfh32_main
1:  hlt
    jmp 1b

lfh32_jump_kernel:
    movl 4(%esp),%eax
    cli
    cld
    movl $0x10,%edx
    movw %dx,%ds
    movw %dx,%es
    movw %dx,%fs
    movw %dx,%gs
    movw %dx,%ss
    movl $0x90000,%esp
    xorl %ebp,%ebp
    xorl %ebx,%ebx
    xorl %edi,%edi
    movl $0x90000,%esi
    jmp *%eax


lfh64_boot:
    movl 4(%esp),%eax
    addl $0x200,%eax
    movl %eax,%ebx
    movl $0x90000,%esi
    xorl %ebp,%ebp
    xorl %edi,%edi
    cli
    cld

    movl $0x03F00000,%edi
    xorl %eax,%eax
    movl $69632,%ecx
    rep stosl

    movl $0x03F01003,%eax
    movl %eax,0x03F00000
    movl $0x03F02003,%eax
    movl %eax,0x03F01000

    movl $0x03F02000,%edi
    movl $64,%ecx
    movl $0x03F03003,%eax
1:
    movl %eax,(%edi)
    addl $0x1000,%eax
    addl $8,%edi
    loop 1b

    movl $0x03F03000,%edi
    movl $32768,%ecx
    movl $3,%eax
2:
    movl %eax,(%edi)
    addl $0x1000,%eax
    addl $8,%edi
    loop 2b

    movl $0x0000FFFF,%eax
    movl %eax,0x03F43010
    movl $0x00AF9A00,%eax
    movl %eax,0x03F43014
    movl $0x0000FFFF,%eax
    movl %eax,0x03F43018
    movl $0x00CF9200,%eax
    movl %eax,0x03F4301C

    movl $0xC0000080,%ecx
    rdmsr
    orl $0x100,%eax
    wrmsr
    movl %cr4,%eax
    orl $0x20,%eax
    movl %eax,%cr4
    movl $0x03F00000,%eax
    movl %eax,%cr3
    lgdtl lfh64_gdt_ptr
    movl %cr0,%eax
    orl $0x80000001,%eax
    movl %eax,%cr0
    .byte 0xEA
    .long lfh64_start
    .word 0x10

lfh64_gdt_ptr:
    .word 31
    .long 0x03F43000

.code64
lfh64_start:
    mov $0x18,%ax
    mov %ax,%ds
    mov %ax,%es
    mov %ax,%fs
    mov %ax,%gs
    mov %ax,%ss
    mov $0x80000,%rsp
    mov %rbx,%rax
    xorl %ebx,%ebx
    jmp *%rax
.code32

.section .note.GNU-stack,"",@progbits
