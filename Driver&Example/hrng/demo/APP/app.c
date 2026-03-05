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
#include  "hrng.h"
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
 * function   : hrng_test
 * Description: hrng_test
 * input : none
 * return: none
 ************************************************************************/
void hrng_test(void)
{
	uint32_t i;
	uint32_t databuff[1];

	printfS("System run at %dHz\n",SystemCoreClock);
	
	rng_init();
	rng_write_seed(0x01);
	
	printfS("---------HRNG test-------\n");

	for(i=0;i<100;i++)
	{				
		databuff[0] = get_hrng();								//读取随机数
		printfS("\nRNG data %d is：0x%x!\n",i+1,databuff[0]);	
	}
	printfS("\n");
	printfS("---------HRNG test finish-------\n");

}

