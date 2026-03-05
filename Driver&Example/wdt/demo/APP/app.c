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
#include  "wdt.h"
#include  "common.h"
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

void wdt_test(void)
{
	printfS("System run at %dHz\n\r", SystemCoreClock);
	printfS("start wdt test! \r\n");
	wdt_init(64000,WDT_MODE_INT,0x0);		//定时时间2s   Time = ((clkdiv + 1 )*load)/32000 (s)
	                                        //WDT计数时钟不分频  0x0：不分频；0x1：2分频；0x2：3分频；….0xFFFE：0xFFFF分频; 0xFFFF：保留
	while(!wdt_int_flag);
	

	while(1)
	{
		printfS("aaa!!\r\n");
		delay_ms(500);
	}    
}

