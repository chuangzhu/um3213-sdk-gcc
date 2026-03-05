/***********************************************************************
 * Copyright (c)  2017 - 2020, Unicmicro Co.,Ltd .
 * All rights reserved.
 * Filename    : hrng.h
 * Description : hrng  header file
 * Author(s)   : Dan
 * version     : V1.0
 * Modify date : 2019-02-21
 ***********************************************************************/
#ifndef __HRNG_H__
#define __HRNG_H__

#include  "um321x.h"
#include "config.h"

void rand_init(uint32_t seed);
	
uint8_t get_rand8(void);

uint16_t get_rand16(void);
uint32_t get_hrng32(void);
void rand_test(void);

#endif



