/***********************************************************************
 * Copyright (c)  2017 - 2020, Unicmicro Co.,Ltd .
 * All rights reserved.
 * Filename    : uart.h
 * Description : uart driver header file
 * Author(s)   : Dan
 * version     : V1.0
 * Modify date : 2019-04-10
 ***********************************************************************/
#ifndef __UART0_H__
#define __UART0_H__

#include  "system_um321x.h"
#include  "config.h"

extern volatile uint8_t tx_flag;

extern volatile uint8_t uart0_rx_buf[];
extern volatile uint8_t rx_count;

/************************************************************************
 * function   : uart_set_baud_rate
 * Description: uart set baud rate
 * input : 
 *         uint32_t clk_hz: cpu frequency
 *         uint32_t baud_rate: Series rate
 * return: none
 ************************************************************************/
void uart0_set_baud_rate(uint32_t clk_hz, uint32_t baud_rate);

/************************************************************************
 * function   : uart_init
 * Description: uart initial for baud_rate
 * input : 
 *         uint32_t baud_rate: Series rate
 * return: none
 ************************************************************************/
void uart0_init(uint32_t baud_rate,void (*pfunc_rec)(), void (*pfunc_send)());

/************************************************************************
 * function   : uart0_send_byte
 * Description: uart out byte
 * input : 
 *         char c: out byte
 * return: none
 ************************************************************************/
void uart0_send_byte(uint8_t c);

/************************************************************************
 * function   : uart_send_bytes
 * Description: uart send bytes
 * input : 
 *         uint8_t* buff: out buffer
 *         uint32_t length: buffer length
 * return: none
 ************************************************************************/
void uart0_send_bytes(uint8_t *buff, uint32_t length);

#endif

