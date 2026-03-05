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

#define SIZE 			sizeof(tx_buffer)
#define RIID            0xc84016	


void gd25q32c_flash_test(void);
void uart_init(void);

#endif

