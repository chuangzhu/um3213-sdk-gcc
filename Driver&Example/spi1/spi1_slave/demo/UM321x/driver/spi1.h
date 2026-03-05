/***********************************************************************
 * Copyright (c)  2017 - 2020, Unicmicro Co.,Ltd .
 * All rights reserved.
 * Filename    : spi1.h
 * Description : spi1 header file
 * Author(s)   : will
 * version     : V1.0
 * Modify date : 2019-11-21
 ***********************************************************************/
#ifndef __SPI1_H__
#define __SPI1_H__

#include  "um321x.h"

#define WORK_MODE_0  				0			//spi1工作模式0:CPHOL = 0 CPHA = 0
#define WORK_MODE_1  				1			//spi1工作模式1:CPHOL = 0 CPHA = 1
#define WORK_MODE_2  				2			//spi1工作模式2:CPHOL = 1 CPHA = 0
#define WORK_MODE_3  				3			//spi1工作模式3:CPHOL = 1 CPHA = 1

#define SPI_MASTER   				1
#define SPI_SLAVER   				0

#define SPI_CLK_DIV_2           	0
#define SPI_CLK_DIV_4           	1
#define SPI_CLK_DIV_8           	2
#define SPI_CLK_DIV_16          	3
#define SPI_CLK_DIV_32          	4
#define SPI_CLK_DIV_64          	5
#define SPI_CLK_DIV_128         	6
#define SPI_CLK_DIV_256         	7

#define SPIIF_RXBF                  0
#define SPIIF_TXBE                 	1
#define SPIIF_IDLE                	2
#define SPIIF_TXCOL                 3
#define SPIIF_RXCOL                 4
#define SPIIF_SERR                 	5
#define SPIIF_MERR                 	6
#define SPIIF_TNF                 	7
#define SPIIF_RNF                 	8

#define SPIIE_RXBFIE                0
#define SPIIE_TXBEIE                1
#define SPIIE_IDLEIE                2
#define SPIIE_TXCOLIE               3
#define SPIIE_RXCOLIE               4
#define SPIIE_SERRIE                5
#define SPIIE_MERRIE                6
#define SPIIE_TNFIE                	7
#define SPIIE_RNFIE                 8


/************************************************************************
 * function    : 	spi1_init
 * Description : 	spi1 initial
 * input 	   :	 
 *					uint8_t ismaster 1:master 0: slaver
 *					uint8_t work_mode: select spi1 work mode  0,1,2,3    
 *					uint8_t_t spi1_clk_div  spi1 baud rate
 * return	   : 	void
 ************************************************************************/
void spi1_init(uint8_t ismaster,uint8_t work_mode,uint8_t spi1_clk_div);

/************************************************************************
 * function    : 	spi1_dma_init
 * Description : 	spi1_dma_init spi1 dma配置初始化
 * input 	   :	void					
 * return	   : 	void		   		
 ************************************************************************/
void spi1_dma_init(void);

/************************************************************************
 * function    : 	spi1_intr_enable
 * Description : 	spi1_intr_enable 使能spi0中断
 * input 	   :	uint32_t spi1_intr 中断类型
 *					void (*pfunc)() 中断回调函数
 * return	   : 	void		   		
 ************************************************************************/
void spi1_intr_enable(uint32_t spi1_intr,void (*pfunc)());
	
/************************************************************************
 * function    : 	spi1_write_read_byte
 * Description : 	spi1_write_read_byte
 * input 	   :	UINT8 byte
 * return	   : 	正常发送返回	：rx_buf 
 *			   ：	异常发送返回 	：0
 ************************************************************************/
uint8_t spi1_write_read_byte(uint8_t byte);

/************************************************************************
 * function    : 	spi1_cs0_enable
 * Description : 	spi1_cs0_enable CS0片选拉低开始工作
 * input 	   :	void
 * return	   : 	void
 ************************************************************************/ 
void spi1_cs0_enable(void);

/************************************************************************
 * function    : 	spi1_cs0_disable
 * Description : 	spi1_cs0_disable CS0片选拉高停止工作
 * input 	   :	void
 * return	   : 	void
 ************************************************************************/ 
void spi1_cs0_disable(void);

/************************************************************************
 * function    : 	spi1_send_byte
 * Description : 	spi1_send_byte 按帧发送
 * input 	   :	uint8_t data
 * return	   : 	正常发送返回	：0
 *			   		异常发送返回 	：1
 ************************************************************************/
uint8_t spi1_send_byte(uint8_t data);

/************************************************************************
 * function    : 	spi1_receive_byte
 * Description : 	spi1_receive_byte 按帧发送
 * input 	   :	none
 * return	   : 	REG_SPI_SPIRXBUF	接收数据寄存器数据
 ************************************************************************/
uint8_t spi1_receive_byte(void);

#endif


