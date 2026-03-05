/***********************************************************************
 * Copyright (c)  2019, Unicmicro Co.,Ltd .
 * All rights reserved.
 * Filename    : um_wdt.h
 * Description : wdt driver header file
 * Author(s)   : yanhaihua
 * version     : V1.0
 * Modify date : 2019-02-28
 ***********************************************************************/
#ifndef __WDT_H__
#define __WDT_H__

#include  "um321x.h"

#define WDT_LOCK_VALUE							0x55555555
#define WDT_UNLOCK_VALUE						0x1ACCE551

#define WDT_MODE_RESET							0
#define WDT_MODE_INT							1

extern volatile uint8_t wdt_int_flag;

/*******************************************************************
* Function		: wdt_int
* Description	: wdt_int
* Input			: uint32_t load_value:wdt load value, uint8_t mode:int/reset
* Output		: none
* Return		: none
********************************************************************/
void wdt_init(uint32_t load_value,uint8_t mode,uint16_t clock_div);

/*******************************************************************
* Function		: wdt_feed_dog
* Description	: wdt_feed_dog
* Input			: uint32_t load_value:wdt load value
* Output		: none
* Return		: none
********************************************************************/
void wdt_feed(uint32_t load_value);

#endif
