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

uint8_t rx_buf[1024];

volatile uint8_t spi0_rx_flag = 0;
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
	
void spi0_slave_common_test(void)      		 //从机模式下spi0通用收发测试
{
	uint32_t i;
#ifdef IRQ_ENABLE                       	 // 在spi0.h中进行功能开启或关闭中断功能
	spi0_intr_enable(SPIIE_RNFIE,spi0_irq_func); //接收FIFO满中断
	while(1)
	{			
		if (spi0_rx_flag == 1)  
		{
			for(i=0;i<LEN;i++)
			{
				spi0_send_byte(rx_buf[i]);
			}
			spi0_rx_flag = 0;
				
		}	
			
	}
#elif  DMA_ENABLE                            
	uint8_t dma_rxbuf[256];
	spi0_dma_init();							//spi0 dma初始化
	dma_init();								 //DMA时钟使能
	dma_ch0_init();
	dma_ch1_init();
	
	while(1)
	{
		/***** DMA MODE ****/ 	
		dma_ch0_enable((uint32_t)&REG_SPI0_SPITXBUF,(uint32_t)dma_rxbuf,LEN);		//M2P--TX
		dma_ch1_enable((uint32_t)dma_rxbuf,(uint32_t)&REG_SPI0_SPIRXBUF,LEN);		//P2M--RX
		
		while(!flag_dma_end_int[DMACH1]){};				//中断模式-->等待接收完成
		flag_dma_end_int[DMACH1] = 0;
		while(!flag_dma_end_int[DMACH0]){};				//中断模式-->等待发送完成
		flag_dma_end_int[DMACH0] = 0;	
		
//		while((REG_DMA_CHEN & (0x02))){};				//查询模式-->等待接收完成
//		while((REG_DMA_CHEN & (0x01))){};				//查询模式-->等待发送完成	
			
			
	}	
#else										//查询方式
	while(1)
	{
		for(i=0;i<LEN;i++)
		{
			spi0_send_byte(rx_buf[i]);	
			rx_buf[i] = spi0_receive_byte();
			
		}

	}
#endif
		
}

void spi0_test(void)
{
	printfS("UM321x run at %dHz\n\r", SystemCoreClock);
	printfS("spi0 slave test start\n\r");
	spi0_init(SPI_SLAVER,WORK_MODE_0,SPI_CLK_DIV_4,SPI0_CS0);
	spi0_slave_common_test();

}
