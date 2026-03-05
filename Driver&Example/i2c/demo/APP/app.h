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


#define send_buff  DATABUF
#define rcv_buff   (DATABUF+512)

void uart_init(void);
void i2c_test(void);
void sht20_test(void);
void i2c_master_slave_communication(void);
void recive_data_printf(void);

#endif

