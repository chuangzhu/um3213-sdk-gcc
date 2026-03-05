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
#include  "lpuart.h"
#include  "common.h"

volatile uint8_t lpurx_flag = 0;


/************************************************************************
 * function   : lpuart_rec_pro
 * Description: lpuart_rec_pro 串口接收处理回调函数
 * input : none
 * return: none
 ************************************************************************/
void lpuart_rec_pro(void)
{
	rx_count++;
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
 * function   : lpuart_test
 * Description: lpuart_test
 * input : none
 * return: none
 ************************************************************************/
void lpuart_test(void)
{	
	lpuart_init(LPUART_BAUD_RATE, lpuart_rec_pro, lpuart_send_pro);
	
	printfS("System run at %dHz\n\r", SystemCoreClock);
	printfS("start test lpuart! \n");
	printfS("waiting for output data.....! \n");
	
	while(1)
	{
		if(lpurx_flag)
		{
			memcpy(rcv_buff, (uint8_t *)lpuart_rx_buf, rx_count);
			memcpy(send_buff, rcv_buff, rx_count);			
			delay_ms(50);
			lpuart_send_bytes((uint8_t *)send_buff, rx_count);			
			rx_count = 0;
			lpurx_flag = 0;
		}
		delay_ms(50); 
	}
}
