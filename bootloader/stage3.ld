SECTIONS
{
    . = 0x12000;
    .text : { *(.text*) *(.rodata*) *(.data*) *(.bss*) }
    /DISCARD/ : { *(.note.GNU-stack) *(.comment) }
}
