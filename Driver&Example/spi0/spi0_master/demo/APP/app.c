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
#include "dma.h"
#include "common.h"
#include "config.h"
#include  "uart0.h"

volatile uint8_t rx_flag = 0;
volatile uint8_t spi0_rx_flag = 0;
uint8_t rx_buf[1024];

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

void spi0_irq_func(void)
{
	uint32_t irq_status = 0;
	uint32_t i;
	irq_status = REG_SPI0_SPIIF;
	
	if(irq_status&(1<<SPIIF_RNF))     							//判断是否是接收FIFO为满中断
	{
		for(i=0;i<LEN;i++)
		{
			rx_buf[i] = spi0_receive_byte();
		}      					
		spi0_rx_flag = 1;										//置位接受标志
		
	}

}
	
void spi0_master_common_test(void)      			//主机模式下spi0通用收发测试
{
		uint32_t i;
		uint8_t tx_buf[256];
		for(i=0;i<LEN;i++)
		{
			tx_buf[i]= i;
		}
		printfS("spi0_master_common_test_start! \r\n");
	
#ifdef IRQ_ENABLE                       			//在app.h中进行功能开启或关闭中断功能
		
		spi0_intr_enable(SPIIE_RNFIE,spi0_irq_func); //接收FIFO满中断
		while(1)
		{	
			spi0_cs0_enable();
			for(i=0;i<LEN;i++)
			{
				spi0_send_byte(tx_buf[i]);
			}
			while(!spi0_rx_flag){};
			spi0_rx_flag = 0;
			spi0_cs0_disable();
			printfB8(rx_buf,LEN);
			
		}
	
#elif  DMA_ENABLE                              		//DMA模式 M2P
		uint8_t dma_rxbuf[256];
		uint8_t dma_txbuf[256];

		spi0_dma_init();							//spi0 dma初始化
		dma_init();									//dma初始化
		dma_ch0_init();								//dma通道0初始化
		dma_ch1_init();								//dma通道1初始化
		
		for(i=0;i<LEN;i++)
		{
			dma_txbuf[i]= 0xa0+i;
		}
		while(1)
		{
			/****** DMA MODE *****/
			spi0_cs0_enable();
		
			dma_ch0_enable((uint32_t)&REG_SPI0_SPITXBUF,(uint32_t)dma_txbuf,LEN);		//M2P--TX	
			dma_ch1_enable((uint32_t)dma_rxbuf,(uint32_t)&REG_SPI0_SPIRXBUF,LEN);		//P2M--RX		
	
			while(!flag_dma_end_int[DMACH1]){};				//中断模式-->等待接收完成
			flag_dma_end_int[DMACH1] = 0;
			while(!flag_dma_end_int[DMACH0]){};				//中断模式-->等待发送完成
			flag_dma_end_int[DMACH0] = 0;	
				

//			while((REG_DMA_CHEN & (0x02))){};				//查询模式-->等待接收完成
//			while((REG_DMA_CHEN & (0x01))){};				//查询模式-->等待发送完成	
	
					
			spi0_cs0_disable();
			printfB8(dma_rxbuf,LEN);
					
		}
		
#else												//查询模式
		while(1)
		{
			spi0_cs0_enable();
			for(i=0;i<LEN;i++)
			{		
				spi0_send_byte(tx_buf[i]);
		
				rx_buf[i] = spi0_receive_byte();
			}
			spi0_cs0_disable();
			printfB8(rx_buf,LEN);
			
		}
		
#endif
	
}

void spi0_test(void)
{
	printfS("UM321x run at %dHz\n\r", SystemCoreClock);
	printfS("spi0 test start\n\r");
	spi0_init(SPI_MASTER,WORK_MODE_0,SPI_CLK_DIV_4,SPI0_CS0);
	spi0_master_common_test();
         
}
