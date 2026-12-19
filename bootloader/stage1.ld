
SECTIONS
{
    . = 0x7C00;
    .text : { *(.text*) *(.rodata*) *(.data*) }
    .signature 0x7DFE : { *(.signature) }
    /DISCARD/ : { *(.note.GNU-stack) *(.comment) }
}
