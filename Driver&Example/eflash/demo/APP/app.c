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
#include  "common.h"
#include  "flashlib.h"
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

void eflash_sn_test(void)
{
	uint8_t chip_sn[16];
	uint8_t chip_UID[8];
	uint32_t temp=0;
	
	printfS("--------read chip sn for 16 bytes-------\n");
	temp = read_sequence(chip_sn);   
	if(temp) printfS("SN CRC fail\n");
	printfS("SN(16bytes): \n");
	printfB8(chip_sn,16);
	printfS("--------end-------\n\n");

	
	printfS("--------read chip UID for 8 bytes-------\n");
	temp = read_UID(chip_UID);
	if(temp) printfS("SN CRC fail\n");
	printfS("UID(8bytes): \n");
	printfB8(chip_UID,8);
	printfS("--------end-------\n\n");

}

/************************************************************************
 * function   : eflash_test
 * Description: eflash_test
 * input : none
 * return: none
 ************************************************************************/
void eflash_test(void)
{	
	uint32_t readdata;
	
	printfS("um321x run at %dHz\n\r", SystemCoreClock);
	eflash_init(SystemCoreClock);
		
	if(eflash_erase_page(EFlashMainBaseAddr+0x8200))
	{
		printfS("Flash erase addr 0x8200 successful \n\r");
	}
	else
	{
		printfS("Flash erase addr 0x8200 fail  \n\r");
	}	
	if(eflash_write_word(EFlashMainBaseAddr+0x8200,0xaabbccdd))
	{
		printfS("Flash write addr 0x8200 successful \n\r");
	}
	else
	{
		printfS("Flash write addr 0x8200 fail  \n\r");
	}
	
	readdata = eflash_read_word(EFlashMainBaseAddr+0x8200);
	printfS("Flash read addr 0x8200 data is:0x%x  \n\r",readdata);
	
	
	//SN(16 Bytes or 8 Bytes)
	eflash_sn_test();

}

