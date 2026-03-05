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


#define IO_WAKE_UP							    1
//#define LPUART_WAKE_UP						1
//#define LPTIMER_WAKE_UP						1
//#define WDT_WAKE_UP							1
//#define RTC_WAKE_UP                         	1

void uart_init(void);
void lowpower_test(void);

#endif
