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

#include  "stdint.h"

#define SRC_ADDR 	 0x00006400		//EFLASH 第51页
#define DEST_ADDR 	 0x20001400		//SRAM地址
#define DATA_LEN 	 128			//数据长度(1页数据)
#define DATA_INIT    0xa5a50000		//源地址起始地址填充数据

void uart_init(void);
void dma_test(void);
void pattern_init(void);
uint8_t data_check(uint32_t src_addr, uint32_t dst_addr, uint32_t trans_len);

#endif
