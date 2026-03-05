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
#include  "config.h"
#include  "gtimer.h"
#include  "uart0.h"

volatile uint8_t rx_flag = 0;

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

void timer_interruptcnt_printf(void)
{
	static uint32_t a=0;
	
	printfS("timer 1s interrupt cnt=%d\r\n",a++);
}
/*******************************************************************
* Function		: gtimer_test
* Description	: gtimer_test
* Input			: none
* Output		: none
* Return		: none
********************************************************************/
void gtimer_test(void)
{
	printfS("UM321x run at %dHz\n\r", SystemCoreClock);	
	printfS("test gtimer\r\n");
	
	gtimer0_interrupt_test(32000000,0,timer_interruptcnt_printf);    		//gtimer0定时器中断 arr=32000000,div=0;不分频，定时计数1S，T=arr/(hclk/2^div); 
	
//	gtimer0_pwm_out_test(32000,0,16000);		//gtimer0pwm输出 ARR=32000000,DIV=0;计数器时钟不分频，占空比为：50% 输出 :1KHz方波，F=(hclk/2^Div)/Arr;
	
//	gtimer0_capture_counter_test(0);			//gtimer0输入捕获实验 不分频。脉冲的频率=f/△计数值
	
}

