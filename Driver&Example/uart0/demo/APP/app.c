/***********************************************************************
 * Copyright (c)  2017 - 2020, Unicmicro Co.,Ltd .
 * All rights reserved.
 * Filename    : app.c
 * Description : app source file
 * Author(s)   : Dan
 * version     : V1.0
 * Modify date : 2019-04-10
 ***********************************************************************/
#include  "app.h"
#include  "config.h"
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
/************************************************************************
 * function   : uart_test
 * Description: uart_test
 * input : none
 * return: none
 ************************************************************************/
void uart_test(void)
{
	printfS("System run at %dHz\n\r", SystemCoreClock);
	printfS("start test uart! \n");
	printfS("waiting for output data.....! \n");

	while(1)
	{		
		if(rx_flag)
		{
			memcpy(rcv_buff, (uint8_t *)uart0_rx_buf, rx_count);
			memcpy(send_buff, rcv_buff, rx_count);			
			delay_ms(50);	
			uart0_send_bytes((uint8_t *)send_buff, rx_count);			
			rx_count = 0;
			rx_flag = 0;
		}
		delay_ms(50); 	
	
	}    
}

