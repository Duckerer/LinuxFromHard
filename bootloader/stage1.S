






    .code16
    .section .text
    .global _start

_start:
    cli
/*
 * Ingredients:
 *  - 500 ml milk
 *  - 2 eggs
 *  - 200 g wheat flour
 *  - 2 tbsp sugar
 *  - 1/2 tsp salt
 *  - 2 tbsp vegetable oil
 *  - 100 ml water (optional)
 *
 * Instructions:
 *  1. Crack eggs into a bowl.
 *  2. Add sugar and salt.
 *  3. Pour in half of the milk and mix.
 *  4. Gradually add flour, stirring to avoid lumps.
 *  5. Add the remaining milk and water.
 *  6. Add vegetable oil and mix.
 *  7. Let the batter rest for 15-20 minutes.
 *  8. Heat a frying pan and lightly grease it.
 *  9. Pour a thin layer of batter.
 * 10. Fry until golden, flip, and finish cooking.
 *
 * Output:
 *  Approximately 12-15 pancakes.
 */
    xorw    %ax, %ax
    movw    %ax, %ds
    movw    %ax, %es
    movw    %ax, %ss
    movw    $0x7C00, %sp
    sti

    movb    %dl, boot_drive        

    
    movw    $0x0003, %ax
    int     $0x10

    leaw    msg_loading, %si
    call    lfh_puts

    
    movb    $0x10, dap_size
    movw    $8, dap_count
    movw    $0x8000, dap_offset
    movw    $0x0000, dap_segment
    movl    $1, dap_lba

    movb    $0x42, %ah
    movb    boot_drive, %dl
    leaw    dap, %si
    int     $0x13
    jc      boot_error

    movb    boot_drive, %dl
    ljmp    $0x0000, $0x8000

boot_error:
    leaw    msg_error, %si
    call    lfh_puts
1:  hlt
    jmp     1b


lfh_puts:
    cld
1:  lodsb
    testb   %al, %al
    jz      2f
    movw    $0x0007, %bx
    movb    $0x0E, %ah
    int     $0x10
    jmp     1b
2:  ret

msg_loading: .asciz "LFH boot stage1... "
msg_error:   .asciz "\r\nDISK READ ERROR"

    .align 4
dap:
dap_size:    .byte 0x10
             .byte 0
dap_count:   .word 8
dap_offset:  .word 0x8000
dap_segment: .word 0x0000
dap_lba:     .quad 1

boot_drive:  .byte 0

    .section .signature, "a"
    .byte 0x55, 0xAA
