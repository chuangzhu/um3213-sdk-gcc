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
#include  "rtc.h"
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

void rtc_load_test(void)
{
	rtc_init();
	rtc_set_load(0x00000020);
	while(1) 
	{
		printfS("RTC_DR: %x\n",REG_RTC_DR);
		delay_ms(1000);
	}
}

void rtc_match_test(void)
{
	rtc_init();
	rtc_update();
	rtc_set_alarm(0x00000010);   		//16S闹钟中断
	printfS("RTC match start\r\n");
	while(!rtc_int_flag){};
	rtc_int_flag = 0;
	printfS("RTC match end\r\n");
}

void rtc_test(void)
{
	printfS("System run at %dHz\n\r", SystemCoreClock);
	rtc_load_test();					//rtc count load
//	rtc_match_test();					//rtc count match
}

