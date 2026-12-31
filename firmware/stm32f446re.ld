/* Carte memoire du STM32F446RE : 512 Ko de flash, 128 Ko de RAM */
ENTRY(Reset_Handler)

MEMORY
{
    FLASH (rx)  : ORIGIN = 0x08000000, LENGTH = 512K
    RAM   (rwx) : ORIGIN = 0x20000000, LENGTH = 128K
}

_estack = ORIGIN(RAM) + LENGTH(RAM);   /* la pile part du haut de la RAM */

SECTIONS
{
    .isr_vector : { KEEP(*(.isr_vector)) } > FLASH     /* table des vecteurs, en premier */
    .text       : { *(.text*) *(.rodata*) . = ALIGN(4); } > FLASH
    .ARM.extab  : { *(.ARM.extab*) } > FLASH
    .ARM.exidx  : { *(.ARM.exidx*) } > FLASH

    .init_array :
    {
        . = ALIGN(4);
        __preinit_array_start = .; KEEP(*(.preinit_array*)) __preinit_array_end = .;
        __init_array_start = .; KEEP(*(SORT(.init_array.*))) KEEP(*(.init_array*)) __init_array_end = .;
        __fini_array_start = .; KEEP(*(.fini_array*)) __fini_array_end = .;
        . = ALIGN(4);
    } > FLASH

    _sidata = LOADADDR(.data);
    .data :                                            /* variables initialisees : copiees de FLASH vers RAM */
    {
        . = ALIGN(4); _sdata = .;
        *(.data*)
        . = ALIGN(4); _edata = .;
    } > RAM AT > FLASH

    .bss (NOLOAD) :                                    /* variables a zero */
    {
        . = ALIGN(4); _sbss = .;
        *(.bss*) *(COMMON)
        . = ALIGN(4); _ebss = .;
    } > RAM

    end = .;
    ASSERT(_estack - end >= 4K, "RAM pleine : moins de 4 Ko pour la pile")
}
