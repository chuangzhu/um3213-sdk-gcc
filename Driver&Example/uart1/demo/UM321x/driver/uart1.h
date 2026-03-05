/***********************************************************************
 * Copyright (c)  2017 - 2020, Unicmicro Co.,Ltd .
 * All rights reserved.
 * Filename    : uart1.h
 * Description : uart driver header file
 * Author(s)   : Dan
 * version     : V1.0
 * Modify date : 2019-06-11
 ***********************************************************************/
#ifndef __UART1_H__
#define __UART1_H__
#define uart1_rts_mode
#define uart1_cts_mode

#include  "config.h"
#include  "system_um321x.h"

extern volatile uint8_t tx_flag;
extern volatile uint8_t rx_flag;
extern volatile uint8_t uart_rx_buf[];
extern volatile uint16_t rx_count;

/************************************************************************
 * function   : uart1_set_baud_rate
 * Description: uart set baud rate
 * input : 
 *         uint32_t clk_hz: cpu frequency
 *         uint32_t baud_rate: Series rate
 * return: none
 ************************************************************************/
void uart1_set_baud_rate(uint32_t clk_hz, uint32_t baud_rate);

/************************************************************************
 * function   : uart1_init
 * Description: uart initial for baud_rate
 * input : 
 *         uint32_t baud_rate: Series rate
 * return: none
 ************************************************************************/
void uart1_init(uint32_t baud_rate,void (*pfunc_rec)(), void (*pfunc_send)());

/************************************************************************
 * function   : outbyte
 * Description: uart out byte
 * input : 
 *         char c: out byte
 * return: none
 ************************************************************************/
void outbyte(char c);

/************************************************************************
 * function   : uart1_send_bytes
 * Description: uart send bytes
 * input : 
 *         uint8_t* buff: out buffer
 *         uint32_t length: buffer length
 * return: none
 ************************************************************************/
void uart1_send_bytes(uint8_t *buff, uint32_t length);

void outbytes(uint8_t *buff,uint32_t length);


#endif

