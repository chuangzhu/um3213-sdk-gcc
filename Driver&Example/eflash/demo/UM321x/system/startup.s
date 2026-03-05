;/*****************************************************************************
; * @file:    startup_CM0.s
; * @purpose: CMSIS Cortex-M0 Core Device Startup File 
; *           for the ARM 'Microcontroller Prototyping System' 
; * @version: V1.0
; * @date:    
; *
; *****************************************************************************/
Stack_Size      EQU     0x00000400
Heap_Size       EQU     0x00000000
;__initial_sp    EQU    0x20003000	   ;手动定义SP值

                AREA    STACK, NOINIT, READWRITE, ALIGN=3
Stack_Mem       SPACE   Stack_Size
__initial_sp

                AREA    HEAP, NOINIT, READWRITE, ALIGN=3
__heap_base
Heap_Mem        SPACE   Heap_Size
__heap_limit

                PRESERVE8
                THUMB

; Vector Table Mapped to Address 0 at Reset

                AREA    RESET, DATA, READONLY
                EXPORT __Vectors

__Vectors       
				DCD     __initial_sp				; Top of Stack
                DCD     Reset_Handler               ; Reset Handler
                DCD     NMI_Handler                 ; NMI Handler
                DCD     HardFault_Handler           ; Hard Fault Handler
                DCD     0                           ; Reserved
                DCD     0                           ; Reserved
                DCD     0                           ; Reserved
                DCD     0                           ; Reserved
                DCD     0                           ; Reserved
                DCD     0                           ; Reserved
                DCD     0                           ; Reserved
                DCD     SVC_Handler                 ; SVCall Handler ，相当于SWI
                DCD     0                           ; Reserved
                DCD     0                           ; Reserved
                DCD     PendSV_Handler              ; PendSV Handler
                DCD     SysTick_Handler             ; SysTick Handler，系统滴答定时器，即周期性溢出的时基定时器

                ; External Interrupts
                DCD     GPIO_PA_IRQHandler			; 0:  GPIO_PA_IRQHandler    
                DCD     GPIO_PB_IRQHandler			; 1:  GPIO_PB_IRQHandler 
                DCD     GPIO_PC_IRQHandler			; 2:  GPIO_PC_IRQHandler 
                DCD     GPIO_PD_IRQHandler			; 3:  GPIO_PD_IRQHandler 
                DCD     DMA_IRQHandler          	; 4:  DMA_IRQHandler
                DCD     0              				; 5:  Reserved 
                DCD     UART0_IRQHandler            ; 6:  UART0_IRQHandler
                DCD     LPUART_IRQHandler	        ; 7:  LPUART_IRQHandler
                DCD     UART1_IRQHandler	        ; 8:  UART1_IRQHandler
                DCD     I2C_IRQHandler	          	; 9:  I2C_IRQHandler
                DCD     SPI0_IRQHandler           	; 10: SPI0_IRQHandler
                DCD     SPI1_IRQHandler				; 11: SPI1_IRQHandler  
                DCD    	0							; 12: Reserved
                DCD     0							; 13: Reserved
                DCD     GTIMER0_IRQHandler			; 14: GTIMER0_IRQHandler
                DCD     GTIMER1_IRQHandler			; 15: GTIMER1_IRQHandler
                DCD     GTIMER2_IRQHandler			; 16: GTIMER2_IRQHandler
                DCD     GTIMER3_IRQHandler          ; 17: GTIMER3_IRQHandler
                DCD     LPTIMER_IRQHandler          ; 18: LPTIMER_IRQHandler
                DCD     0						    ; 19: Reserved
                DCD     0              				; 20: Reserved
                DCD     0           				; 21: Reserved
                DCD     WDT_IRQHandler           	; 22: WDT_IRQHandler
                DCD     RTC_IRQHandler              ; 23: WDT_IRQHandler
                DCD     ADC_IRQHandler              ; 24: ADC_IRQHandler
                DCD     0                           ; 25: Reserved
                DCD     0                           ; 26: Reserved
                DCD     0                           ; 27: Reserved
                DCD     LVD_IRQHandler              ; 28: LVD_IRQHandler 
                DCD     0                           ; 29: Reserved
                DCD     FLASH_IRQHandler            ; 30: FLASH_IRQHandler
                DCD     0                           ; 31: Reserved

                AREA    |.text|, CODE, READONLY

Reset_Handler   PROC
                EXPORT  Reset_Handler             [WEAK]
                IMPORT  __main

                ;IMPORT  __set_CONTROL
				;MOVS     R0, #0x01		  ;用户级，Thread和handler模式共享同一个堆栈MSP
				;BL 	    __set_CONTROL	  ;转入用户级线程模式


                LDR     R0, =__main
                BX      R0	              ;BX:跳转到由寄存器给出的地址,	B:跳转到标号处对应的地址
                ENDP


NMI_Handler     PROC
                EXPORT  NMI_Handler               [WEAK]
                B       .
                ENDP
HardFault_Handler\
                PROC
                EXPORT  HardFault_Handler         [WEAK]
                B       .
                ENDP
SVC_Handler     PROC
                EXPORT  SVC_Handler               [WEAK]
                B       .
                ENDP
PendSV_Handler  PROC
                EXPORT  PendSV_Handler            [WEAK]
                B       .
                ENDP
SysTick_Handler PROC
                EXPORT  SysTick_Handler           [WEAK]
                B       .
                ENDP

Default_Handler PROC
				EXPORT   GPIO_PA_IRQHandler	  	  [WEAK]
              	EXPORT   GPIO_PB_IRQHandler	 	  [WEAK]
               	EXPORT   GPIO_PC_IRQHandler	 	  [WEAK]
               	EXPORT   GPIO_PD_IRQHandler	      [WEAK]
				EXPORT   DMA_IRQHandler	      [WEAK]					
               	EXPORT   UART0_IRQHandler    	  [WEAK]
                EXPORT   LPUART_IRQHandler        [WEAK]
				EXPORT   UART1_IRQHandler    	  [WEAK]
				EXPORT   I2C_IRQHandler    	  	  [WEAK]
                EXPORT   SPI0_IRQHandler       	  [WEAK] 
				EXPORT   SPI1_IRQHandler       	  [WEAK] 
                EXPORT   GTIMER0_IRQHandler	      [WEAK]
                EXPORT   GTIMER1_IRQHandler	      [WEAK]
                EXPORT   GTIMER2_IRQHandler	      [WEAK]
                EXPORT   GTIMER3_IRQHandler       [WEAK]
                EXPORT   LPTIMER_IRQHandler	      [WEAK]
                EXPORT   WDT_IRQHandler		      [WEAK]
                EXPORT   RTC_IRQHandler		      [WEAK]
                EXPORT   ADC_IRQHandler		      [WEAK]	
                EXPORT   LVD_IRQHandler		      [WEAK]					
                EXPORT   FLASH_IRQHandler		  [WEAK]										
GPIO_PA_IRQHandler			
GPIO_PB_IRQHandler		
GPIO_PC_IRQHandler		
GPIO_PD_IRQHandler			
DMA_IRQHandler	
UART0_IRQHandler   
LPUART_IRQHandler   
UART1_IRQHandler 
I2C_IRQHandler 
SPI0_IRQHandler  
SPI1_IRQHandler      
GTIMER0_IRQHandler	    
GTIMER1_IRQHandler	    
GTIMER2_IRQHandler	    
GTIMER3_IRQHandler   
LPTIMER_IRQHandler						
WDT_IRQHandler			
RTC_IRQHandler			
ADC_IRQHandler		
LVD_IRQHandler
FLASH_IRQHandler
                B       .
                ENDP								 								 
                 
                ALIGN
                                 
; User Initial Stack & Heap
                 
                IF      :DEF:__MICROLIB
                 
                EXPORT  __initial_sp
                EXPORT  __heap_base
                EXPORT  __heap_limit
                 
                ELSE
                 
                IMPORT  __use_two_region_memory
                EXPORT  __user_initial_stackheap
__user_initial_stackheap
                 
                LDR     R0, =  Heap_Mem
                LDR     R1, =(Stack_Mem + Stack_Size)
                LDR     R2, = (Heap_Mem +  Heap_Size)
                LDR     R3, = Stack_Mem
                BX      LR

                ALIGN

                ENDIF

                END
