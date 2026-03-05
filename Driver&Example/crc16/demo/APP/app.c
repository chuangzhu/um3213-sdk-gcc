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
#include  "crc16.h"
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
 * function   : crc_test
 * Description: crc_test soft/hardware mode 
 * input : none
 * return: none
 ************************************************************************/
void crc_test(void)
{
	printfS("UM321x run at %dHz\n\r", SystemCoreClock);
    uint16_t result1,result2;
    uint16_t i;
    uint8_t crc_data[256];

    for (i = 0; i < 256; i++)
    {
        crc_data[i] = i;
    }
	
	crc16_enable();
	REG_CRC16_CTRL = 0x07;			//CRC计算结果 计算数据 初始值 高低位倒序
	
	result1 = crc16_ccitt(crc_data, 256, 0xFFFF);
	result2 = crc16_ccitt_soft(crc_data, 256, 0xFFFF);
	
	
    printfS("result1 = 0x%x\n", result1);
    printfS("result2 = 0x%x\n", result2);
	
    printfS("\nUM321x CRC16 Module Test Finished!\n\n");
}
