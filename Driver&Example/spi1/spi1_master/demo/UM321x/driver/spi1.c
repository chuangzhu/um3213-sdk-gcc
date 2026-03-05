/***********************************************************************
 * Copyright (c)  2017 - 2020, Unicmicro Co.,Ltd .
 * All rights reserved.
 * Filename    : spi1.c
 * Description : spi1 source file
 * Author(s)   : will
 * version     : V1.0
 * Modify date : 2019-11-21
 ***********************************************************************/
#include "spi1.h"
#include "stdio.h"

void (*spi1func)(void) = { 0 };
/************************************************************************
 * function    : 	SPI0_IRQHandler
 * Description :    SPI0 interrupt handling
 * input 	   :	void
 * return	   : 	void
 ************************************************************************/
void SPI1_IRQHandler(void)
{

	if(spi1func != NULL)
	{
		 ((void(*)())(spi1func))(); 
	}
	     						
}

/************************************************************************
 * function    : 	spi1_init
 * Description : 	spi1 initial
 * input 	   :	 
 *					uint8_t ismaster 1:master 0: slaver
 *					uint8_t work_mode: select spi1 work mode  0,1,2,3    
 *					uint8_t_t spi1_clk_div  spi1 baud rate
 * return	   : 	void
 ************************************************************************/
void spi1_init(uint8_t ismaster,uint8_t work_mode,uint8_t spi1_clk_div)                  //配置管脚、配置默认速率、极性模式、设置主从、注册中断等
{
	REG_SCU_PERICLKEN |= (1<<21);								//spi1模块时钟使能
	REG_SCU_PERIRESET |= (1<<21);								//spi1模块正常工作

	REG_SCU_IOCTRLPROTECT = 0xA5A55A5A; 						//清除IO写保护

	REG_SCU_PCSEL |= (5<<24);									//使能PC6的SPI1_SCK
	REG_SCU_PDSEL |= (7<<16);									//使能PD4的SPI1_MISO
	REG_SCU_PCSEL |= (5<<20);									//使能PC5的SPI1_MOSI
	REG_SCU_PCSEL |= (5<<16);									//使能PC4的SPI1_CS
	
	REG_SCU_IOCTRLPROTECT = 0xFFFFFFFF; 						//开启IO写保护
	
	REG_SPI1_SPICR = 0x00;										//初始化spi1配置寄存器
	REG_SPI1_SPICS0 = 0x00;	 									//初始化spi1主模式控制寄存器0
	if(ismaster)
	{
		REG_SPI1_SPICR |= (1<<5);								//主机模式
		REG_SPI1_SPICR |= (1<<1);								//Master模式下SSN输出由软件控制

		REG_SPI1_SPICS0 &= ~(1<<2);								//先发送MSB
		REG_SPI1_SPICS0 |= (spi1_clk_div<<3);  					//SPI1主模式下，CS0对应Master模式波特率配置PCLK/div
		
//		REG_SPI1_SPICR |= (1<<10);								//SSN输出由硬件控制时，每发送完8bit后Master拉高SSN，维持高电平时间由WAIT寄存器控制
//		REG_SPI1_SPICR |= (2<<3);								//Master模式下，每发完8Bit后加入至少(1+WAIT)个SCK cycle等待时间再传输下一个8Bit的数据
//		REG_SPI1_SPICR |= (1<<7);								//Master对MISO信号的采样位置调整，用于高速通信时补偿PCB走线延迟,采样点延迟半个SCK周期
	}
	else
	{
		REG_SPI1_SPICR &= ~(1<<5);								//从机模式
//		REG_SPI1_SPICR |= (1<<11);								//Slave使能4ns滤波
	}	
		
	switch(work_mode)
	{
		case WORK_MODE_0:
			REG_SPI1_SPICS0 &= ~(1<<0);       				
			REG_SPI1_SPICS0 &= ~(1<<1);	
			break;
		case WORK_MODE_1:
			REG_SPI1_SPICS0 |= (1<<0);       		
			REG_SPI1_SPICS0 &= ~(1<<1);	
			break;
		case WORK_MODE_2:
			REG_SPI1_SPICS0 &= ~(1<<0);       		
			REG_SPI1_SPICS0 |= (1<<1);
			break;
		case WORK_MODE_3:
			REG_SPI1_SPICS0 |= (1<<0);       	
			REG_SPI1_SPICS0 |= (1<<1);
			break;
		default:		
			break;
	}
		
		

	REG_SPI1_SPIIE = 0x00;										//默认状态下关闭所有中断功能
	REG_SPI1_SPIOPCR = 0x0f; 									//开始传输时，先清空内部所有缓存
	
	REG_SPI1_SPICR |= (1<<0);	 								//使能spi1
	
}

/************************************************************************
 * function    : 	spi1_dma_init
 * Description : 	spi1_dma_init spi1 dma配置初始化
 * input 	   :	void					
 * return	   : 	void		   		
 ************************************************************************/
void spi1_dma_init(void)
{
	REG_SPI1_DMA_SPIRX_LEV = 0x00;								//当RX FIFO中的数据个数大于此寄存器设置值时，产生DMA RX请求
	REG_SPI1_DMA_SPITX_LEV = 0x01;								//当TX FIFO中的数据个数小于此寄存器设置值时，产生DMA TX请求
	REG_SPI1_SPICR |= (1<<12);									//使能DMA RX
	REG_SPI1_SPICR |= (1<<13);									//使能DMA TX
	
}

/************************************************************************
 * function    : 	spi1_intr_enable
 * Description : 	spi1_intr_enable 使能spi0中断
 * input 	   :	uint32_t spi1_intr 中断类型
 *					void (*pfunc)() 中断回调函数
 * return	   : 	void		   		
 ************************************************************************/
void spi1_intr_enable(uint32_t spi1_intr,void (*pfunc)())
{
	spi1func = pfunc;
	
	NVIC_ClearPendingIRQ(SPI1_IRQn); 
	NVIC_EnableIRQ(SPI1_IRQn);
	
	REG_SPI1_SPIIE |= (1<<spi1_intr);     					//中断使能	
}

/************************************************************************
 * function    : 	spi1_send_byte
 * Description : 	spi1_send_byte 按帧发送
 * input 	   :	uint8_t data
 * return	   : 	正常发送返回	：0
 *			   		异常发送返回 	：1
 ************************************************************************/
uint8_t spi1_send_byte(uint8_t data)
{
	uint32_t time_out =0xFFFFFFFF;
	while(!(REG_SPI1_SPIIF & (1<<SPIIF_TXBE)))					//等待发送缓存为空，TXBE事件
	{
			if((time_out--) == 0)
			{
				return 1;
			}
	}
	REG_SPI1_SPITXBUF = data;

	while(!(REG_SPI1_SPIIF & (1<<SPIIF_IDLE)));					//等待发送完成
	return 0;
}

/************************************************************************
 * function    : 	spi1_receive_byte
 * Description : 	spi1_receive_byte 按帧发送
 * input 	   :	none
 * return	   : 	REG_SPI_SPIRXBUF	接收数据寄存器数据
 ************************************************************************/
uint8_t spi1_receive_byte(void)
{
	uint32_t time_out =0xFFFFFFFF;

	while(!(REG_SPI1_SPIIF & (1<<SPIIF_RXBF)))					//等待接收缓存非空，RXBF事件
	{
				if((time_out--) == 0)
				{
					return 1;
				}
	}

	return REG_SPI1_SPIRXBUF;									//返回读取寄存器的值

}

/************************************************************************
 * function    : 	spi1_write_read_byte
 * Description : 	spi1_write_read_byte
 * input 	   :	uint8_t byte
 * return	   : 	正常发送返回	：rx_buf 
 *			   ：	异常发送返回 	：0
 ************************************************************************/
uint8_t spi1_write_read_byte(uint8_t byte)
{
	uint32_t time_out = 0xFFFFFFFF;
	uint8_t rx_buf;
	
	while(!(REG_SPI1_SPIIF & (1<<SPIIF_TXBE)))					//等待发送缓存为空，TXBE事件
	{
		if((time_out--) == 0) 
		{
			return 0;
		}
	}

	REG_SPI1_SPITXBUF = byte;									//写入数据寄存器，把要写入的数据写入发送缓存
	
	while(!(REG_SPI1_SPIIF & (1<<SPIIF_IDLE)));					//等待发送完成
	
	time_out = 0xFFFFFFFF;
	while(!(REG_SPI1_SPIIF & (1<<SPIIF_RXBF)))					//等待接收缓存非空，RXBF事件
	{
		if((time_out--) == 0) 
		{
			return 0;
		}
	}
	rx_buf = REG_SPI1_SPIRXBUF;

	return rx_buf;												//读取数据寄存器，获取接收缓存数据
}

/************************************************************************
 * function    : 	spi1_cs0_enable
 * Description : 	spi1_cs0_enable CS0片选拉低开始工作
 * input 	   :	void
 * return	   : 	void
 ************************************************************************/ 
void spi1_cs0_enable(void)
{
	 REG_SPI1_SPICS0 |= (1<<6); 
}

/************************************************************************
 * function    : 	spi1_cs0_disable
 * Description : 	spi1_cs0_disable CS0片选拉高停止工作
 * input 	   :	void
 * return	   : 	void
 ************************************************************************/ 
void spi1_cs0_disable(void)
{ 
	REG_SPI1_SPICS0 &= ~(1<<6); 
}

