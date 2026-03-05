/***************************************************************************/
/*  Linker Script for GCC                                                   */
/*  Version     V1.0                                                        */
/*  Date        2020-04-14                                                  */
/*  Target-mcu  M0+ Device                                                  */
/***************************************************************************/

/* Entry point */
ENTRY(Reset_Handler)

/* Memory region sizes */
_stack_size = 0x800;
_heap_size  = 0x00;

/* Memory Regions */
MEMORY
{
    ROM (rx)  : ORIGIN = 0x00000000, LENGTH = 0x10000   /* 64KB Flash */
    RAM (rwx) : ORIGIN = 0x20000000, LENGTH = 0x2000    /* 8KB SRAM   */
}

/* Exported symbols (equivalent to IAR 'export symbol') */
__ICFEDIT_region_RAM_start__ = ORIGIN(RAM);
__ICFEDIT_region_RAM_end__   = ORIGIN(RAM) + LENGTH(RAM) - 1;

SECTIONS
{
    /* ── ROM ─────────────────────────────────────────────────── */

    /* Interrupt vector table – must be first, at 0x00000000 */
    .isr_vector :
    {
        KEEP(*(.isr_vector))
    } > ROM

    /* Code and read-only data */
    .text :
    {
        *(.text)
        *(.text*)
        *(.rodata)
        *(.rodata*)
        *(.glue_7)
        *(.glue_7t)
        KEEP(*(.init))
        KEEP(*(.fini))
    } > ROM

    /* ARM exception unwinding tables */
    .ARM.extab :
    {
        *(.ARM.extab*)
    } > ROM

    .ARM.exidx :
    {
        __exidx_start = .;
        *(.ARM.exidx*)
        __exidx_end = .;
    } > ROM

    /* C++ constructors/destructors called by startup */
    .preinit_array :
    {
        PROVIDE_HIDDEN(__preinit_array_start = .);
        KEEP(*(.preinit_array*))
        PROVIDE_HIDDEN(__preinit_array_end = .);
    } > ROM

    .init_array :
    {
        PROVIDE_HIDDEN(__init_array_start = .);
        KEEP(*(SORT(.init_array.*)))
        KEEP(*(.init_array*))
        PROVIDE_HIDDEN(__init_array_end = .);
    } > ROM

    .fini_array :
    {
        PROVIDE_HIDDEN(__fini_array_start = .);
        KEEP(*(SORT(.fini_array.*)))
        KEEP(*(.fini_array*))
        PROVIDE_HIDDEN(__fini_array_end = .);
    } > ROM

    /* LMA address for the data init image stored in ROM */
    _sidata = LOADADDR(.data);

    /* ── RAM ─────────────────────────────────────────────────── */

    /* Initialized data – copied ROM→RAM by startup code
       (equivalent to IAR 'initialize by copy { readwrite }') */
    .data :
    {
        . = ALIGN(4);
        _sdata = .;
        *(.data)
        *(.data*)
        . = ALIGN(4);
        _edata = .;
    } > RAM AT > ROM

    /* Zero-initialized data – cleared to 0 by startup code */
    .bss :
    {
        . = ALIGN(4);
        _sbss = .;
        __bss_start__ = _sbss;
        *(.bss)
        *(.bss*)
        *(COMMON)
        . = ALIGN(4);
        _ebss = .;
        __bss_end__ = _ebss;
    } > RAM

    /* Not initialized at all
       (equivalent to IAR 'do not initialize { section .noinit }') */
    .noinit (NOLOAD) :
    {
        . = ALIGN(4);
        *(.noinit)
        *(.noinit*)
        . = ALIGN(4);
    } > RAM

    /* Heap – grows upward from _end */
    .heap :
    {
        . = ALIGN(8);
        __heap_start__ = .;
        . += _heap_size;
        . = ALIGN(8);
        __heap_end__ = .;
        PROVIDE(end = __heap_start__);  /* used by newlib malloc */
    } > RAM

    /* Stack – grows downward from top of RAM
       (equivalent to IAR 'block CSTACK with alignment=8, size=0x800') */
    .stack (NOLOAD) :
    {
        . = ALIGN(8);
        __stack_start__ = .;
        . += _stack_size;
        . = ALIGN(8);
        __stack_end__  = .;
        __StackTop     = __stack_end__;  /* initial SP value for vector table */
    } > RAM

    /* Verify the stack fits inside RAM */
    ASSERT(__stack_end__ <= ORIGIN(RAM) + LENGTH(RAM),
           "ERROR: Stack overflows RAM!")
}
