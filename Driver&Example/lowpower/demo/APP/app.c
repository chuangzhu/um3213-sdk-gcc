/***********************************************************************
 * Copyright (c)  2017 - 2020, Unicmicro Co.,Ltd .
 * All rights reserved.
 * Filename    : app.c
 * Description : app source file
 * Author(s)   : Dan
 * version     : V1.0
 * Modify date : 2019-02-21
 ***********************************************************************/
#include  "app.h"
#include  "uart0.h"
#include  "lpuart.h"
#include  "wdt.h"
#include  "lptimer.h"
#include  "rtc.h"
#include  "common.h"


volatile uint8_t rx_flag = 0;
volatile uint8_t lpurx_flag = 0;
/************************************************************************
 * function   : uart0_rec_pro
 * Description: uart0_rec_pro 串口接收处理回调函数
 * input : none
 * return: none
 ************************************************************************/
void uart0_rec_pro(void)
{
	rx_count++;
	rx_flag = 1;	
}
/************************************************************************
 * function   : uart0_send_pro
 * Description: uart0_send_pro 串口发送处理回调函数
 * input : none
 * return: none
 ************************************************************************/
void uart0_send_pro(void)
{
	tx_flag = 1;
}


/************************************************************************
 * function   : lpuart_rec_pro
 * Description: lpuart_rec_pro 串口接收处理回调函数
 * input : none
 * return: none
 ************************************************************************/
void lpuart_rec_pro(void)
{
	lpuart_rx_count++;
	lpurx_flag = 1;	

}
/************************************************************************
 * function   : lpuart_send_pro
 * Description: lpuart_send_pro 串口发送处理回调函数
 * input : none
 * return: none
 ************************************************************************/
void lpuart_send_pro(void)
{
	lputx_flag = 1;
}

/************************************************************************
 * function   : uart_init
 * Description: uart_init 串口初始化
 * input : none
 * return: none
 ************************************************************************/
void uart_init(void)
{
	rx_flag = 0;
	uart0_init(UART0_BAUD_RATE,uart0_rec_pro,uart0_send_pro);	
}

void GPIO_PA_IRQHandler(void)
{
	if((REG_GPIO_RIS(GPIOA)&0x8)==0x8)  							//PA3中断
	{							
		REG_GPIO_IC(GPIOA) |= (1 << 3);								//清除中断	
	}							
	REG_SCU_IOWACKINTRCLR |= (1 << 0);  							//唤醒后清除GPIOA唤醒中断	
}

void lowpower_test(void)
{
	
	uint32_t chs = 2; 
	
	printfS("\r\n");
	printfS("-----------SLEEP/DEEPSLEEP/STOP 三种低功耗模式的进入和退出!-------------- \r\n");
	printfS("-----------如果需要测试低功耗的电流，请拔掉串口设备，将看不到调试信息!------- \r\n");
	printfS("\r\n");
	printfS("System run at %dHz\n\r", SystemCoreClock);
	printfS("start test Wakeup! \n");
	printfS("\r\n");
	
	switch(chs)
	{
		case 0:  /*1.进入sleep模式,用串口接收中断唤醒*/	
				/* 关闭RTC时钟 */
				printfS("SLEEP MODE------Enter sleep------Wake up system by uart recv data!\n");
				REG_SCU_PERICLKEN &= ~((uint32_t)1<<13);
		
				REG_SCU_IOCTRLPROTECT = 0xA5A55A5A;     		//清除IO写保护
			
				REG_SCU_PASEL = (uint32_t)0x00000010;   			//配置为GPIOA
			
				REG_SCU_PBSEL = (uint32_t)0x00000000;   			//配置为GPIOB
						
				REG_SCU_PCSEL = (uint32_t)0x00000000;   			//配置为GPIOC
							
				REG_SCU_PDSEL = (uint32_t)0x00100000;   			//配置为GPIOD
						
				REG_SCU_PADDR = (uint32_t)0xFFFFFFFF;   			//配置为低驱动能力
						
				REG_SCU_PADPU = (uint32_t)0xFEFE301F;   			//GPIO上拉 
				
				REG_SCU_PADIE = (uint32_t)0x00000002;   			//输入禁止(除PA1)
				
				REG_SCU_IOCTRLPROTECT = 0xFFFFFFFF;     		//使能IO写保护
						
		
				REG_SCU_CTRLPROTECT = 0xA5A55A5A;		 		//清除SYSCTRL0,SYSCTRL1的写保护
				REG_SCU_CTRL0 &= ~(1<<16);				 		//连接ULINK或者JLINK后，在SLEEP、DEEPSLEEP或者STOP模式下，不唤醒系统
		
				sys_entersleep();								//进入sleep 模式
			
				uart0_init(UART0_BAUD_RATE,uart0_rec_pro,uart0_send_pro);
				
				printfS("SLEEP MODE------Wake up by uart recv data\n");
				printfS("SLEEP MODE------Test is OK!\n");
					
				break;
		
		case 1:	
				/*2.进入deep sleep模式，多种模式唤醒*/			
#ifdef IO_WAKE_UP	
				printfS("DEEP SLEEP MODE------Enter Deepsleep------Wake up system by  PA3 Low level!\r\n");	
		
			    /* 关闭RTC时钟 */
				REG_SCU_PERICLKEN &= ~((uint32_t)1<<13);
 	
				REG_SCU_IOCTRLPROTECT = 0xA5A55A5A;     		//清除IO写保护
			
				REG_SCU_PASEL = (uint32_t)0x00000000;   			//配置为GPIOA
			
				REG_SCU_PBSEL = (uint32_t)0x00000000;   			//配置为GPIOB
						
				REG_SCU_PCSEL = (uint32_t)0x00000000;   			//配置为GPIOC
							
				REG_SCU_PDSEL = (uint32_t)0x00000000;   			//配置为GPIOD
						
				REG_SCU_PADDR = (uint32_t)0xFFFFFFFF;   			//配置为低驱动能力
						
				REG_SCU_PADPU = (uint32_t)0xFEFE301F;   			//GPIO上拉 
						
				REG_SCU_PADIE = (uint32_t)0x00000008;   			//输入禁止(除PA3)
				
				REG_SCU_IOCTRLPROTECT = 0xFFFFFFFF;     		//使能IO写保护
				
				delay_ms(3000);									//延时一段时间进入低功耗模式，用于观察前后差异
				//1.PA3管脚低电平唤醒
				REG_SCU_GPIOCFG |= (1<<0);						//端口中断模式为Deepsleep模式
				
				//PA3管脚唤醒配置
				REG_SCU_PERICLKEN |= (1<<16);					//开GPIOA时钟使能
				REG_SCU_PERIRESET |= (1<<16);					//GPIOA正常工作
					
				REG_GPIO_DIR(GPIOA) &= ~(1 << 3);   			//PA3配置为输入
				REG_GPIO_IEN(GPIOA) &= ~(1 << 3);   			//禁止引脚中断
				REG_GPIO_IS(GPIOA)  |= (1 << 3);				//触发模式为电平触发
				REG_GPIO_IEV(GPIOA) &= ~(1 << 3);				//低电平触发
				REG_GPIO_IC(GPIOA)  |= (1 << 3);				//清除中断
				REG_GPIO_IEN(GPIOA) |= (1 << 3);    			//使能中断		
		
				NVIC_ClearPendingIRQ(GPIO_PA_IRQn);				//清除指定挂起中断
				NVIC_EnableIRQ(GPIO_PA_IRQn);					//使能外部GPIOA中断	

#elif LPUART_WAKE_UP

				printfS("DEEP SLEEP MODE------Enter Deepsleep------Wake up system by  lpuart rec data!\r\n");	
				
				/* 关闭RTC时钟 */
				REG_SCU_PERICLKEN &= ~((uint32_t)1<<13);
		
				REG_SCU_IOCTRLPROTECT = 0xA5A55A5A;     		//清除IO写保护
			
				REG_SCU_PASEL = (uint32_t)0x00000000;   			//配置为GPIOA
			
				REG_SCU_PBSEL = (uint32_t)0x00000000;   			//配置为GPIOB
						
				REG_SCU_PCSEL = (uint32_t)0x00000000;   			//配置为GPIOC
							
				REG_SCU_PDSEL = (uint32_t)0x00000000;   			//配置为GPIOD
						
				REG_SCU_PADDR = (uint32_t)0xFFFFFFFF;   			//配置为低驱动能力
						
				REG_SCU_PADPU = (uint32_t)0xFEFE301F;   			//GPIO上拉 
				
				REG_SCU_PADIE = (uint32_t)0x08000000;   			//输入禁止(除PD3)
				
				REG_SCU_IOCTRLPROTECT = 0xFFFFFFFF;     		//使能IO写保护
							
				lpuart_init(LPUART_BAUD_RATE, lpuart_rec_pro, lpuart_send_pro);	
				
#elif LPTIMER_WAKE_UP
				printfS("DEEP SLEEP MODE------Enter Deepsleep------Wake up system with the lptimer after 20 seconds !\r\n");	
				/* 关闭RTC时钟 */
				REG_SCU_PERICLKEN &= ~((uint32_t)1<<13);
		
				REG_SCU_IOCTRLPROTECT = 0xA5A55A5A;     		//清除IO写保护
			
				REG_SCU_PASEL = (uint32_t)0x00000000;   			//配置为GPIOA
			
				REG_SCU_PBSEL = (uint32_t)0x00000000;   			//配置为GPIOB
						
				REG_SCU_PCSEL = (uint32_t)0x00000000;   			//配置为GPIOC
							
				REG_SCU_PDSEL = (uint32_t)0x00000000;   			//配置为GPIOD
						
				REG_SCU_PADDR = (uint32_t)0xFFFFFFFF;   			//配置为低驱动能力
						
				REG_SCU_PADPU = (uint32_t)0xFEFE301F;   			//GPIO上拉 
						
				REG_SCU_PADIE = (uint32_t)0x00000000;   			//输入禁止
				
				REG_SCU_IOCTRLPROTECT = 0xFFFFFFFF;     		//使能IO写保护
				
				lptim_init();									//初始化LPTIMER模块时钟
				lptim_nvic_init();								//初始化LPTIMER NVIC
				lptim_set_count(20);							//20s中断 
				lptim_start();									//使能LPTIMER

#elif WDT_WAKE_UP
				printfS("DEEP SLEEP MODE------Enter Deepsleep------Wake up system with the WDT after 20 seconds !\r\n");	
				/* 关闭RTC时钟 */
				REG_SCU_PERICLKEN &= ~((uint32_t)1<<13);
		
				REG_SCU_IOCTRLPROTECT = 0xA5A55A5A;     		//清除IO写保护
			
				REG_SCU_PASEL = (uint32_t)0x00000000;   			//配置为GPIOA
			
				REG_SCU_PBSEL = (uint32_t)0x00000000;   			//配置为GPIOB
						
				REG_SCU_PCSEL = (uint32_t)0x00000000;   			//配置为GPIOC
							
				REG_SCU_PDSEL = (uint32_t)0x00000000;   			//配置为GPIOD
						
				REG_SCU_PADDR = (uint32_t)0xFFFFFFFF;   			//配置为低驱动能力
						
				REG_SCU_PADPU = (uint32_t)0xFEFE301F;   			//GPIO上拉 
						
				REG_SCU_PADIE = (uint32_t)0x00000000;   			//输入禁止
				
				REG_SCU_IOCTRLPROTECT = 0xFFFFFFFF;     		//使能IO写保护
				
				wdt_init(655360-1,WDT_MODE_INT,0x0);				//20s中断
				
#elif RTC_WAKE_UP	
				printfS("DEEP SLEEP MODE------Enter Deepsleep------Wake up system with the RTC after 20 seconds !\r\n");
				
				REG_SCU_IOCTRLPROTECT = 0xA5A55A5A;     		//清除IO写保护
			
				REG_SCU_PASEL = (uint32_t)0x00000000;   			//配置为GPIOA
			
				REG_SCU_PBSEL = (uint32_t)0x00000000;   			//配置为GPIOB
						
				REG_SCU_PCSEL = (uint32_t)0x00000000;   			//配置为GPIOC
							
				REG_SCU_PDSEL = (uint32_t)0x00000000;   			//配置为GPIOD
						
				REG_SCU_PADDR = (uint32_t)0xFFFFFFFF;   			//配置为低驱动能力
						
				REG_SCU_PADPU = (uint32_t)0xFEFE301F;   			//GPIO上拉 
						
				REG_SCU_PADIE = (uint32_t)0x00000000;   			//输入禁止
				
				REG_SCU_IOCTRLPROTECT = 0xFFFFFFFF;     		//使能IO写保护
				
				rtc_init();										//初始化RTC模块时钟
				rtc_update();									//允许访问RTC匹配寄存器
				rtc_set_alarm(20);								//20s中断
				delay_ms(1000);
								
#endif					
				//进入Deepsleep
				REG_SCU_CTRLPROTECT = 0xA5A55A5A;		 		//清除SYSCTRL0,SYSCTRL1的写保护
				REG_SCU_CTRL0 &= ~(1<<16);				 		//连接ULINK或者JLINK后，在SLEEP、DEEPSLEEP或者STOP模式下，不唤醒系统
							
				sys_enterdeepsleep();   						//进入deepsleep模式
				
				REG_SCU_IOCTRLPROTECT = 0xA5A55A5A;     		//清除IO写保护
			
				REG_SCU_PASEL = (uint32_t)0x00000010;   			//配置为GPIOA
									
				REG_SCU_PDSEL = (uint32_t)0x00100000;   			//配置为GPIOD
			
				REG_SCU_PADIE = (uint32_t)0x00000002;   			//输入禁止(除PA1)
				
				REG_SCU_IOCTRLPROTECT = 0xFFFFFFFF;     		//使能IO写保护
				
				uart0_init(UART0_BAUD_RATE,uart0_rec_pro,uart0_send_pro);
				
				printfS("DEEP SLEEP MODE------Wake up \n");
				printfS("DEEP SLEEP MODE------Test OK!\n");				
					
				break;
		
		case 2:	/*2.设置唤醒脚，唤醒电平，进入stop模式*/
#ifdef IO_WAKE_UP
				printfS("STOP MODE------Enter STOP------Wake up system by PA3 Low level!\r\n");	
		
				REG_SCU_IOCTRLPROTECT = 0xA5A55A5A;     		//清除IO写保护
			
				REG_SCU_PASEL = (uint32_t)0x00000000;   			//配置为GPIOA
			
				REG_SCU_PBSEL = (uint32_t)0x00000000;   			//配置为GPIOB
						
				REG_SCU_PCSEL = (uint32_t)0x00000000;   			//配置为GPIOC
							
				REG_SCU_PDSEL = (uint32_t)0x00000000;   			//配置为GPIOD
						
				REG_SCU_PADDR = (uint32_t)0xFFFFFFFF;   			//配置为低驱动能力
						
				REG_SCU_PADPU = (uint32_t)0xFEFE301F;   			//GPIO上拉 
						
				REG_SCU_PADIE = (uint32_t)0x00000008;   			//输入禁止(除PA3)
				
				REG_SCU_IOCTRLPROTECT = 0xFFFFFFFF;     		//使能IO写保护
		
				REG_SCU_GPIOCFG |= (1<<0);						//端口中断模式为STOP模式
				REG_SCU_STOPMODESEL = 0xA5A50001;				//STOP停止模式有效		
			
				//PA3管脚唤醒配置
				REG_SCU_PERICLKEN |= (1<<16);					//开GPIOA时钟使能
				REG_SCU_PERIRESET |= (1<<16);					//GPIOA正常工作
					
				REG_GPIO_DIR(GPIOA) &= ~(1 << 3);   			//PA3配置为输入
				REG_GPIO_IEN(GPIOA) &= ~(1 << 3);   			//禁止引脚中断
				REG_GPIO_IS(GPIOA)  |= (1 << 3);				//触发模式为电平触发
				REG_GPIO_IEV(GPIOA) &= ~(1 << 3);				//低电平触发
				REG_GPIO_IC(GPIOA)  |= (1 << 3);				//清除中断
				REG_GPIO_IEN(GPIOA) |= (1 << 3);    			//使能中断		
		
				NVIC_ClearPendingIRQ(GPIO_PA_IRQn);				//清除指定挂起中断
				NVIC_EnableIRQ(GPIO_PA_IRQn);					//使能外部GPIOA中断	
									
#elif LPTIMER_WAKE_UP	
				printfS("STOP MODE------Enter STOP------Wake up system by external asynchronous pulse!\r\n");	
				
				REG_SCU_IOCTRLPROTECT = 0xA5A55A5A;     		//清除IO写保护
			
				REG_SCU_PASEL = (uint32_t)0x00000000;   			//配置为GPIOA
			
				REG_SCU_PBSEL = (uint32_t)0x00000000;   			//配置为GPIOB
						
				REG_SCU_PCSEL = (uint32_t)0x00000000;   			//配置为GPIOC
							
				REG_SCU_PDSEL = (uint32_t)0x00000000;   			//配置为GPIOD
						
				REG_SCU_PADDR = (uint32_t)0xFFFFFFFF;   			//配置为低驱动能力
						
				REG_SCU_PADPU = (uint32_t)0xFEFE301F;   			//GPIO上拉 
						
				REG_SCU_PADIE = (uint32_t)0x00002000;   			//输入禁止(除PB5)
				
				REG_SCU_IOCTRLPROTECT = 0xFFFFFFFF;     		//使能IO写保护
		
				REG_SCU_STOPMODESEL = 0xA5A50001;				//STOP停止模式有效	
				
				lptim_init();									//初始化LPTIMER模块时钟
				lptim_nvic_init();								//初始化LPTIMER NVIC
				lptim_ext_asyn_set(20,VAL_LPTIM_LPTCFG_CLKSEL_LPTIN);						//外部异步脉冲计数模式
				lptim_start();									//使能LPTIMER

#endif						
				REG_SCU_CTRLPROTECT = 0xA5A55A5A;		 		//清除SYSCTRL0,SYSCTRL1的写保护
				REG_SCU_CTRL0 &= ~(1<<16);				 		//连接ULINK或者JLINK后，在SLEEP、DEEPSLEEP或者STOP模式下，不唤醒系统
				
				sys_enterstop();								//进入stop模式
					
					
				REG_SCU_IOCTRLPROTECT = 0xA5A55A5A;     		//清除IO写保护
			
				REG_SCU_PASEL = (uint32_t)0x00000010;   			//配置为GPIOA
									
				REG_SCU_PDSEL = (uint32_t)0x00100000;   			//配置为GPIOD
			
				REG_SCU_PADIE = (uint32_t)0x00000002;   			//输入禁止(除PA1)
				
				REG_SCU_IOCTRLPROTECT = 0xFFFFFFFF;     		//使能IO写保护
				
				uart0_init(UART0_BAUD_RATE,uart0_rec_pro,uart0_send_pro);
				
				printfS("STOP MODE------Wake up \n");
				printfS("STOP MODE------Test OK!\n");							
		        break;
		
		default:
				break;
		
	}
	
	while(1)
	{
		uart0_send_byte(0x5a);
		delay_sec(1);
	}
	
}
