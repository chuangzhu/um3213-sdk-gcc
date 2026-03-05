/***********************************************************************
 * Copyright (c)  2017 - 2020, Unicmicro Co.,Ltd .
 * All rights reserved.
 * Filename    : app.h
 * Description : app header file
 * Author(s)   : Dan
 * version     : V1.0
 * Modify date : 2019-02-21
 ***********************************************************************/
#ifndef __APP_H__
#define __APP_H__

//#define IRQ_ENABLE   				1			//SPI0 中断模式
//#define DMA_ENABLE  				1           //SPI0 DMA模式 
#define LEN 						8

void spi1_master_common_test(void);
void spi1_test(void);
void spi1_irq_func(void);
void uart_init(void);

#endif

