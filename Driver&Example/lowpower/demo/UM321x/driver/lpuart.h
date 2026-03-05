/***********************************************************************
 * Copyright (c)  2017 - 2020, Unicmicro Co.,Ltd .
 * All rights reserved.
 * Filename    : lpuart.h
 * Description : lpuart driver header file
 * Author(s)   : Dan
 * version     : V1.0
 * Modify date : 2019-04-11
 ***********************************************************************/
#ifndef __LPUART_H__
#define __LPUART_H__

#include  "system_um321x.h"
#include  "config.h"

extern volatile uint8_t lputx_flag;


extern volatile uint8_t lpuart_rx_buf[];
extern volatile uint16_t lpuart_rx_count;

/************************************************************************
 * function   : lpuart_set_baud_rate
 * Description: lpuart set baud rate
 * input : 
 *         uint32_t baud_rate: Series rate
 * return: none
 ************************************************************************/
void lpuart_set_baud_rate(uint32_t baud_rate);

/************************************************************************
 * function   : lpuart_init
 * Description: lpuart initial for baud_rate
 * input : 
 *         uint32_t uart_index: Serial port number
 *         uint32_t baud_rate: Series rate
 * return: none
 ************************************************************************/
void lpuart_init(uint32_t baud_rate, void (*pfunc_rec)(), void (*pfunc_send)());
/************************************************************************
 * function   : lpuart_send_byte
 * Description: lpuart out byte
 * input : 
 *         char c: out byte
 * return: none
 ************************************************************************/
void lpuart_send_byte(char c);

/************************************************************************
 * function   : lpuart_send_bytes
 * Description: lpuart send bytes
 * input : 
 *         uint8_t* buff: out buffer
 *         uint32_t length: buffer length
 * return: none
 ************************************************************************/
void lpuart_send_bytes(uint8_t *buff, uint32_t length);

#endif

