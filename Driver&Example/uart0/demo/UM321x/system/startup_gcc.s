/******************************************************************************
 * @file:    startup_CM0.s
 * @purpose: CMSIS Cortex-M0 Core Device Startup File
 *           For use with arm-none-eabi-gcc + the accompanying GCC linker script
 * @version: V2.0
 *
 * Changes from V1.0:
 *   - Removed .stack / .heap sections: the linker script owns them exclusively.
 *     The vector table SP entry now references __StackTop (exported by the
 *     linker script's .stack section) instead of __initial_sp.
 *   - Added __libc_init_array call before main() to run C++ constructors and
 *     __attribute__((constructor)) functions (.init_array in linker script).
 *   - Removed all MICROLIB / __use_two_region_memory blocks (Keil-only).
 *****************************************************************************/

    .syntax unified
    .cpu    cortex-m0
    .fpu    softvfp
    .thumb

/* ---------------------------------------------------------------------------
 * Symbols provided by the linker script — no need to redeclare them here.
 *
 *   __StackTop   : top of .stack section  → initial SP in vector table
 *   _sidata      : LMA (flash) start of .data image
 *   _sdata       : VMA (RAM) start of .data
 *   _edata       : VMA (RAM) end   of .data
 *   _sbss        : start of .bss
 *   _ebss        : end   of .bss
 * -------------------------------------------------------------------------*/

/* ---------------------------------------------------------------------------
 * Vector Table — placed in .isr_vector which the linker script puts first
 *                at ROM origin 0x00000000.
 *
 * CRITICAL: the first word MUST be __StackTop from the linker script.
 *           Using any other symbol here was the root cause of the HardFault.
 * -------------------------------------------------------------------------*/
    .section .isr_vector, "a", %progbits
    .align  2
    .global __Vectors
    .global __Vectors_End
    .global __Vectors_Size

__Vectors:
    /* ARM Cortex-M0 core exceptions */
    .word   __StackTop                  /* 0x00 - Initial Stack Pointer     */
    .word   Reset_Handler               /* 0x04 - Reset                     */
    .word   NMI_Handler                 /* 0x08 - NMI                       */
    .word   HardFault_Handler           /* 0x0C - Hard Fault                */
    .word   0                           /* 0x10 - Reserved                  */
    .word   0                           /* 0x14 - Reserved                  */
    .word   0                           /* 0x18 - Reserved                  */
    .word   0                           /* 0x1C - Reserved                  */
    .word   0                           /* 0x20 - Reserved                  */
    .word   0                           /* 0x24 - Reserved                  */
    .word   0                           /* 0x28 - Reserved                  */
    .word   SVC_Handler                 /* 0x2C - SVCall (= SWI)            */
    .word   0                           /* 0x30 - Reserved                  */
    .word   0                           /* 0x34 - Reserved                  */
    .word   PendSV_Handler              /* 0x38 - PendSV                    */
    .word   SysTick_Handler             /* 0x3C - SysTick                   */

    /* External / peripheral interrupts */
    .word   GPIO_PA_IRQHandler          /*  0 - GPIO Port A                 */
    .word   GPIO_PB_IRQHandler          /*  1 - GPIO Port B                 */
    .word   GPIO_PC_IRQHandler          /*  2 - GPIO Port C                 */
    .word   GPIO_PD_IRQHandler          /*  3 - GPIO Port D                 */
    .word   DMA_IRQHandler              /*  4 - DMA                         */
    .word   0                           /*  5 - Reserved                    */
    .word   UART0_IRQHandler            /*  6 - UART0                       */
    .word   LPUART_IRQHandler           /*  7 - LPUART                      */
    .word   UART1_IRQHandler            /*  8 - UART1                       */
    .word   I2C_IRQHandler              /*  9 - I2C                         */
    .word   SPI0_IRQHandler             /* 10 - SPI0                        */
    .word   SPI1_IRQHandler             /* 11 - SPI1                        */
    .word   0                           /* 12 - Reserved                    */
    .word   0                           /* 13 - Reserved                    */
    .word   GTIMER0_IRQHandler          /* 14 - GTIMER0                     */
    .word   GTIMER1_IRQHandler          /* 15 - GTIMER1                     */
    .word   GTIMER2_IRQHandler          /* 16 - GTIMER2                     */
    .word   GTIMER3_IRQHandler          /* 17 - GTIMER3                     */
    .word   LPTIMER_IRQHandler          /* 18 - LPTIMER                     */
    .word   0                           /* 19 - Reserved                    */
    .word   0                           /* 20 - Reserved                    */
    .word   0                           /* 21 - Reserved                    */
    .word   WDT_IRQHandler              /* 22 - Watchdog Timer              */
    .word   RTC_IRQHandler              /* 23 - RTC                         */
    .word   ADC_IRQHandler              /* 24 - ADC                         */
    .word   0                           /* 25 - Reserved                    */
    .word   0                           /* 26 - Reserved                    */
    .word   0                           /* 27 - Reserved                    */
    .word   LVD_IRQHandler              /* 28 - Low Voltage Detect          */
    .word   0                           /* 29 - Reserved                    */
    .word   FLASH_IRQHandler            /* 30 - Flash Controller            */
    .word   0                           /* 31 - Reserved                    */
__Vectors_End:
    .equ    __Vectors_Size, __Vectors_End - __Vectors

/* ---------------------------------------------------------------------------
 * Code section
 * -------------------------------------------------------------------------*/
    .section .text, "ax", %progbits

/* ---------------------------------------------------------------------------
 * Reset_Handler — runs immediately after power-on / reset.
 *
 * Sequence (mirrors what ARMCC __main did automatically):
 *   1. Copy .data image from Flash LMA to RAM VMA
 *   2. Zero-fill .bss in RAM
 *   3. Call SystemInit()          [optional — uncomment if needed]
 *   4. Call __libc_init_array()   [runs .preinit_array + .init_array]
 *   5. Call main()
 *   6. Trap if main() ever returns
 * -------------------------------------------------------------------------*/
    .global Reset_Handler
    .weak   Reset_Handler
    .thumb_func
    .type   Reset_Handler, %function
Reset_Handler:

    /* 1. Copy initialised data (.data) from Flash LMA to RAM VMA */
    LDR     R0, =_sidata            /* source      : flash load address    */
    LDR     R1, =_sdata             /* destination : RAM start             */
    LDR     R2, =_edata             /* destination : RAM end               */
    CMP     R1, R2
    BEQ     .Lbss_zero              /* nothing to copy if _sdata == _edata */
.Lcopy_loop:
    LDM     R0!, {R3}               /* read  one word from flash, R0++     */
    STM     R1!, {R3}               /* write one word to   RAM,   R1++     */
    CMP     R1, R2
    BCC     .Lcopy_loop

    /* 2. Zero-fill uninitialised data (.bss) */
.Lbss_zero:
    LDR     R0, =_sbss
    LDR     R1, =_ebss
    MOVS    R2, #0
    CMP     R0, R1
    BEQ     .Lcall_init             /* nothing to clear if _sbss == _ebss  */
.Lbss_loop:
    STM     R0!, {R2}               /* write zero, R0++                    */
    CMP     R0, R1
    BCC     .Lbss_loop

    /* 3. SystemInit (clock / PLL) — uncomment if required */
    /* BL    SystemInit */

    /* 4. C++ constructors / __attribute__((constructor))
          Processes .preinit_array and .init_array from the linker script.
          Safe to call even in a pure-C build (it becomes a no-op).         */
.Lcall_init:
    BL      __libc_init_array

    /* 5. Enter application */
    BL      main

    /* 6. Trap — should never reach here on bare-metal */
    B       .
    .size   Reset_Handler, . - Reset_Handler

/* ---------------------------------------------------------------------------
 * Core exception handlers — weak infinite-loop stubs.
 * Override by defining the same function name in application code.
 * -------------------------------------------------------------------------*/
    .weak   NMI_Handler
    .thumb_func
    .type   NMI_Handler, %function
NMI_Handler:
    B       .
    .size   NMI_Handler, . - NMI_Handler

    .weak   HardFault_Handler
    .thumb_func
    .type   HardFault_Handler, %function
HardFault_Handler:
    B       .
    .size   HardFault_Handler, . - HardFault_Handler

    .weak   SVC_Handler
    .thumb_func
    .type   SVC_Handler, %function
SVC_Handler:
    B       .
    .size   SVC_Handler, . - SVC_Handler

    .weak   PendSV_Handler
    .thumb_func
    .type   PendSV_Handler, %function
PendSV_Handler:
    B       .
    .size   PendSV_Handler, . - PendSV_Handler

    .weak   SysTick_Handler
    .thumb_func
    .type   SysTick_Handler, %function
SysTick_Handler:
    B       .
    .size   SysTick_Handler, . - SysTick_Handler

/* ---------------------------------------------------------------------------
 * Default_Handler — shared weak stub for all peripheral IRQs.
 *
 * Each peripheral IRQ is aliased here via .thumb_set.  If the application
 * defines e.g. void UART0_IRQHandler(void), the linker uses that definition
 * instead (the weak alias is discarded).
 * -------------------------------------------------------------------------*/
    .global Default_Handler
    .thumb_func
    .type   Default_Handler, %function
Default_Handler:
    B       .
    .size   Default_Handler, . - Default_Handler

    .weak   GPIO_PA_IRQHandler
    .thumb_set GPIO_PA_IRQHandler,  Default_Handler

    .weak   GPIO_PB_IRQHandler
    .thumb_set GPIO_PB_IRQHandler,  Default_Handler

    .weak   GPIO_PC_IRQHandler
    .thumb_set GPIO_PC_IRQHandler,  Default_Handler

    .weak   GPIO_PD_IRQHandler
    .thumb_set GPIO_PD_IRQHandler,  Default_Handler

    .weak   DMA_IRQHandler
    .thumb_set DMA_IRQHandler,      Default_Handler

    .weak   UART0_IRQHandler
    .thumb_set UART0_IRQHandler,    Default_Handler

    .weak   LPUART_IRQHandler
    .thumb_set LPUART_IRQHandler,   Default_Handler

    .weak   UART1_IRQHandler
    .thumb_set UART1_IRQHandler,    Default_Handler

    .weak   I2C_IRQHandler
    .thumb_set I2C_IRQHandler,      Default_Handler

    .weak   SPI0_IRQHandler
    .thumb_set SPI0_IRQHandler,     Default_Handler

    .weak   SPI1_IRQHandler
    .thumb_set SPI1_IRQHandler,     Default_Handler

    .weak   GTIMER0_IRQHandler
    .thumb_set GTIMER0_IRQHandler,  Default_Handler

    .weak   GTIMER1_IRQHandler
    .thumb_set GTIMER1_IRQHandler,  Default_Handler

    .weak   GTIMER2_IRQHandler
    .thumb_set GTIMER2_IRQHandler,  Default_Handler

    .weak   GTIMER3_IRQHandler
    .thumb_set GTIMER3_IRQHandler,  Default_Handler

    .weak   LPTIMER_IRQHandler
    .thumb_set LPTIMER_IRQHandler,  Default_Handler

    .weak   WDT_IRQHandler
    .thumb_set WDT_IRQHandler,      Default_Handler

    .weak   RTC_IRQHandler
    .thumb_set RTC_IRQHandler,      Default_Handler

    .weak   ADC_IRQHandler
    .thumb_set ADC_IRQHandler,      Default_Handler

    .weak   LVD_IRQHandler
    .thumb_set LVD_IRQHandler,      Default_Handler

    .weak   FLASH_IRQHandler
    .thumb_set FLASH_IRQHandler,    Default_Handler

    .end
