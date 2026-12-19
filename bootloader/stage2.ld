
SECTIONS
{
    . = 0x8000;
    .text :
    {
        *(.text*)
        *(.rodata*)
        *(.data*)
        *(.bss*)
        *(COMMON)
    }
    /DISCARD/ : { *(.note.GNU-stack) *(.comment) }
}
