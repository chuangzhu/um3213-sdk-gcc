/***********************************************************************
 * Copyright (c)  2017 - 2020, Unicmicro Co.,Ltd .
 * All rights reserved.
 * Filename    : app.c
 * Description : app source file
 * Author(s)   : will
 * version     : V1.0
 * Modify date : 2019-11-21
 ***********************************************************************/
#include "app.h"
#include "spi0.h"
#include "gd25q32c.h"
#include "common.h"
#include "config.h"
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

void gd25q32c_flash_test(void)
{
	uint32_t device_id,flash_id;
	uint8_t tx_buffer[] = "测试SPI读写Flash";
	uint8_t rx_buffer[SIZE];
	
	printfS("UM321x run at %dHz\n\r", SystemCoreClock);
	
	spi0_init(SPI_MASTER,WORK_MODE_0,SPI_CLK_DIV_4,SPI0_CS0);

	device_id = spi_flash_read_device_id();					//获取 Flash Device ID
	flash_id = spi_flash_read_id();							//获取 SPI Flash ID
	printfS("\r\nFlashID is 0x%x,  Manufacturer Device ID is 0x%x\r\n", flash_id, device_id);
	
	if (flash_id == GD25Q32C_FLASH_ID) 						// 检验 SPI Flash ID
	{
		printfS("\r\n检测到SPI FLASH GD25Q32C !\r\n");
		
		printfS("\r\n数据长度为：%d\r\n",SIZE);
		
		erase_flash_sector(0x000000);						//擦除将要写入的 SPI FLASH 扇区
		
		gd25q32c_write(tx_buffer,0x000000,SIZE);			//指定地址写入数据,写入SIZE长度的数据
		printfS("\r\n写入的数据为：%s\r\n", tx_buffer);
		
		gd25q32c_read(rx_buffer,0x000000,SIZE);				//将刚刚写入的数据读出来放到接收缓冲区中
		printfS("\r\n读出的数据为：%s\r\n", rx_buffer);

		uint8_t result = memcmp(tx_buffer,rx_buffer,SIZE);
		if(!result)
		{
			printfS("\r\n GD25Q32C测试成功！\n\r");
		}
		else
		{
			printfS("\r\n GD25Q32C测试失败！\n\r");
		}	
	}
	else
	{
		printfS("\r\n获取不到 GD25Q32C ID!\n\r");
	}
	while(1) 
	{
	
	}
}
