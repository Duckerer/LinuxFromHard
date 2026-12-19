






    .code16
    .section .text
    .global _start
    .global lfh_real_puts
    .global lfh_read_sectors
    .global lfh_peek8, lfh_peek16, lfh_peek32
    .global lfh_poke8, lfh_poke16, lfh_poke32
    .global lfh_boot_drive
    .global lfh_memcpy_far
    .global lfh_enable_a20
    .global lfh_copy_high
    .global lfh_switch_pm
    .global lfh_copy_high_pm
    .global lfh_memcpy_high
    .global lfh_boot_kernel

.macro FPRO
    pushw   %bp
    movw    %sp, %bp
.endm
.macro FEND
    popw    %bp
    retl
.endm


.macro ADDR_TO_ESBX addr
    movl    \addr, %eax
    shrl    $4, %eax
    movw    %ax, %es
    movl    \addr, %eax
    andl    $15, %eax
    movw    %ax, %bx
.endm

_start:
    cli
    xorw    %ax, %ax
    movw    %ax, %ds
    movw    %ax, %es
    movw    %ax, %ss
    movw    $0x7A00, %sp
    sti
    movb    %dl, lfh_boot_drive
    movb    $0x0E, %ah
    movb    $'2', %al
    movw    $0x0007, %bx
    int     $0x10
    calll   lfh_main
1:  hlt
    jmp     1b

lfh_real_puts:
    FPRO
    pushw   %bx
    pushw   %si
    movw    6(%bp), %si
    cld
1:  lodsb
    testb   %al, %al
    jz      2f
    movw    $0x0007, %bx
    movb    $0x0E, %ah
    int     $0x10
    jmp     1b
2:  popw    %si
    popw    %bx
    FEND


lfh_read_sectors:
    FPRO
    pushw   %bx
    pushw   %si
    pushw   %ds
    pushw   %es
    subw    $16, %sp
    movw    %sp, %si
    movb    $0x10, 0(%si)
    movb    $0,    1(%si)
    movw    10(%bp), %ax
    movw    %ax,   2(%si)
    movw    14(%bp), %ax
    movw    %ax,   4(%si)
    movw    18(%bp), %ax
    movw    %ax,   6(%si)
    movw    6(%bp), %ax
    movw    %ax,   8(%si)
    movw    8(%bp), %ax
    movw    %ax,   10(%si)
    movw    $0,    12(%si)
    movw    $0,    14(%si)
    movb    $0x42, %ah
    movb    lfh_boot_drive, %dl
    leaw    0(%si), %si
    int     $0x13
    jc      1f
    xorl    %eax, %eax
    jmp     2f
1:  movl    $1, %eax
2:  addw    $16, %sp
    popw    %es
    popw    %ds
    popw    %si
    popw    %bx
    FEND


lfh_switch_pm:
    FPRO
    cli
    movb $0x80,%al
    outb %al,$0x70
    lidtl null_idt
    lgdtl unreal_gdt_ptr
    movb $0xFF,%al
    outb %al,$0xA1
    movb $0xFB,%al
    outb %al,$0x21
    xorl %ebx,%ebx
    movw %cs,%bx
    shll $4,%ebx
    addl %ebx,1f
    jmp 2f
2:
    movl $0x10,%ecx
    movl $0x18,%edi
    movl %cr0,%edx
    orb $1,%dl
    movl %edx,%cr0
    .byte 0x66,0xEA
1:  .long 0x12000
    .word 0x08

lfh_memcpy_high:
    FPRO
    movl    6(%bp), %edi
    movl    10(%bp), %esi
    movl    14(%bp), %ecx
    cld
1:  addr32  movsb
    loop    1b
    FEND


lfh_peek8:
    FPRO
    pushw   %es
    pushw   %bx
    ADDR_TO_ESBX 6(%bp)
    movb    %es:(%bx), %al
    popw    %bx
    popw    %es
    FEND
lfh_peek16:
    FPRO
    pushw   %es
    pushw   %bx
    ADDR_TO_ESBX 6(%bp)
    movw    %es:(%bx), %ax
    popw    %bx
    popw    %es
    FEND
lfh_peek32:
    FPRO
    pushw   %es
    pushw   %bx
    ADDR_TO_ESBX 6(%bp)
    movl    %es:(%bx), %eax
    popw    %bx
    popw    %es
    FEND
lfh_poke8:
    FPRO
    pushw   %es
    pushw   %bx
    ADDR_TO_ESBX 6(%bp)
    movb    10(%bp), %dl
    movb    %dl, %es:(%bx)
    popw    %bx
    popw    %es
    FEND
lfh_poke16:
    FPRO
    pushw   %es
    pushw   %bx
    ADDR_TO_ESBX 6(%bp)
    movw    10(%bp), %dx
    movw    %dx, %es:(%bx)
    popw    %bx
    popw    %es
    FEND
lfh_poke32:
    FPRO
    pushw   %es
    pushw   %bx
    ADDR_TO_ESBX 6(%bp)
    movl    10(%bp), %edx
    movl    %edx, %es:(%bx)
    popw    %bx
    popw    %es
    FEND


lfh_memcpy_far:
    FPRO
    pushw   %ds
    pushw   %es
    ADDR_TO_ESBX 10(%bp)
    movw    %es, %ax
    movw    %ax, %ds
    movw    %bx, %si
    ADDR_TO_ESBX 6(%bp)
    movw    %bx, %di
    movl    14(%bp), %ecx
    cld
1:  movsb
    loop    1b
    popw    %es
    popw    %ds
    FEND


lfh_enable_a20:
    FPRO
    inb $0x92,%al
    andb $0xFE,%al
    orb $2,%al
    outb %al,$0x92
    FEND

lfh_copy_high:
    FPRO
    pushw   %es
    movl    6(%bp), %eax
    movw    %ax, gdt87 + 18
    shrl    $16, %eax
    movb    %al, gdt87 + 20
    shrl    $8, %eax
    movb    %al, gdt87 + 23
    movw    $0x87, %ax
    movw    10(%bp), %cx
    movw    $gdt87, %si
    movw    %ds, %ax
    movw    %ax, %es
    int     $0x15
    jc      1f
    xorl    %eax, %eax
    jmp     2f
1:  movl    $1, %eax
    jmp     3f
2:
3:
    popw    %es
    FEND


lfh_copy_high_pm:
    FPRO
    pushl %ebx
    pushl %esi
    pushl %edi
    movl 6(%bp),%eax
    movl %eax,pm_dst
    movl 10(%bp),%eax
    movl %eax,pm_n
    movl 14(%bp),%eax
    movl %eax,pm_src
    cli
    movb $0x80,%al
    outb %al,$0x70
    movb $0xFF,%al
    outb %al,$0xA1
    movb $0xFB,%al
    outb %al,$0x21
    lgdtl unreal_gdt_ptr
    xorl %ebx,%ebx
    movw %cs,%bx
    shll $4,%ebx
    addl %ebx,1f
    jmp 2f
2:
    movl $0x10,%ecx
    movl $0x18,%edi
    movl %cr0,%edx
    orb $1,%dl
    movl %edx,%cr0
    .byte 0x66,0xEA
1:  .long pm_copy
    .word 0x08
    .code32
pm_copy:
    movl %ecx,%ds
    movl %ecx,%es
    movl %ecx,%fs
    movl %ecx,%gs
    movl %ecx,%ss
    addl %ebx,%esp
    cld
    movl pm_dst,%edi
    movl pm_src,%esi
    movl pm_n,%ecx
    rep movsb
    jmp 1f
1:
    .byte 0xEA
    .long pm16
    .word 0x18
    .code16
pm16:
    movl %cr0,%eax
    andl $0xFFFFFFFE,%eax
    movl %eax,%cr0
    .byte 0xEA
    .word rm_copy
    .word 0x0000
rm_copy:
    xorw    %ax, %ax
    movw    %ax, %ds
    movw    %ax, %es
    movw    %ax, %ss
    movw    %ax, %fs
    movw    %ax, %gs
    sti
    popl    %edi
    popl    %esi
    popl    %ebx
    FEND

lfh_boot_kernel:
    cli
    movw    $0x9000, %ax
    movw    %ax, %ds
    movw    %ax, %es
    movw    %ax, %ss
    movw    %ax, %fs
    movw    %ax, %gs
    movw    $0xE000, %sp
    ljmp    $0x9020, $0x0000

    .section .rodata
    .align 8
gdt87:
    .quad 0
    .word 0x1FFF
    .word 0x0000
    .byte 0x02
    .byte 0x93
    .byte 0x00
    .byte 0x00
    .word 0x1FFF
    .word 0x0000
    .byte 0x10
    .byte 0x93
    .byte 0x00
    .byte 0x00
    .quad 0
    .quad 0
    .quad 0

unreal_gdt:
    .quad 0
    .word 0xFFFF
    .word 0x0000
    .byte 0x00
    .byte 0x9A
    .byte 0xCF
    .byte 0x00
    .word 0xFFFF
    .word 0x0000
    .byte 0x00
    .byte 0x92
    .byte 0xCF
    .byte 0x00
    .word 0xFFFF
    .word 0x0000
    .byte 0x00
    .byte 0x9A
    .byte 0x00
    .byte 0x00
unreal_gdt_ptr:
    .word 32 - 1
    .long unreal_gdt
null_idt:
    .word 0
    .long 0

    .section .bss
    .align 4
lfh_boot_drive: .byte 0
    .align 4
pm_dst: .long 0
pm_n:   .long 0
pm_src: .long 0
    .align 8
lfh_gdt:  .space 40

