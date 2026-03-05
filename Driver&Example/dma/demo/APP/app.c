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
#include  "dma.h"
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

/************************************************************************
 * function   : dma_test
 * Description: dma_test
 * input : none
 * return: none
 ************************************************************************/
void dma_test(void)
{
	uint8_t  result,i;
	
	printfS("System run at %dHz\n\r", SystemCoreClock);
	
	eflash_init(SystemCoreClock);
	
	//Pattern INIT
    pattern_init();
	
	printfS("---------DMA test-------\n\r");	
	printfS("\n\r");
	/*
	i=0:test DMA CH0
	i=1:test DMA CH1
	*/
	for(i = 0; i < DMA_NUMBER;i++)
	{
		dma_init();
		
		//FLASH --> SRAM
		dma_transfer(i, DEST_ADDR+(i*512), SRC_ADDR, DATA_LEN);
		
		result = data_check(SRC_ADDR, DEST_ADDR+(i*512), DATA_LEN);
		
		if(!result)
		{
			printfS("DMA CH%d test fail \n",i);
		}
		else
		{
			printfS("DMA CH%d test pass \n\r",i);
		}

	}
	
	printfS("\n\r");
	printfS("---------DMA test end-------\n\r");
}

//------------------------------------------------
/************************************************************************
 * function   : pattern_init
 * Description: pattern_init
 * input : none
 * return: none
 ************************************************************************/
void pattern_init() 
{
	uint32_t i;
	uint32_t rd_data;

	for(i=0; i<DATA_LEN; i++) 
	{
		eflash_write_word(SRC_ADDR + i*4, (DATA_INIT+i));

	}

    for(i=0; i<DATA_LEN; i++) 
	{
        rd_data = eflash_read_word(SRC_ADDR + i*4);
		
        if(rd_data != DATA_INIT + i) 
		{
            printfS("DMA_debug -- Initial Data Pattern failed @ addr %x, write data = %x, read data = %x!\n", SRC_ADDR+i*4, DATA_INIT+i, rd_data);           
        }
    }
}

/************************************************************************
 * function   : data_check
 * Description: data_check
 * input : src_addr, dst_addr, trans_len
 * return: none
 ************************************************************************/
uint8_t data_check(uint32_t src_addr, uint32_t dst_addr, uint32_t trans_len) 
{
    uint8_t res = 1;
	uint32_t i;
    uint32_t rd_data_src;
    uint32_t rd_data_dst;

    for(i=0; i<trans_len; i++) 
	{
        rd_data_src = eflash_read_word(src_addr + i*4);
        rd_data_dst = eflash_read_word(dst_addr + i*4);
        if(rd_data_src != rd_data_dst) 
		{
            printfS("DMA_debug -- Data check failed @ src_addr %x, dst_addr %x; src_data = %x, dst_data = %x!\n", src_addr, dst_addr, rd_data_src, rd_data_dst);
            res = 0;
        }
    }

	return res;
}
