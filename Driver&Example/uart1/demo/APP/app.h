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

#include  "common.h"

extern const uint8_t dma_m2p_value[8];
extern uint8_t   send_bytes[32];

void uart1_sr_test(void);
void uart1_useCTS(void);
void uart1_useRTS(void);
void uart1_test(void);
void uart1_m2p_dma(void);
void uart1_rx_tx_test(void);
void uart1_dma_test(void);
void uart_init(void);

#endif

