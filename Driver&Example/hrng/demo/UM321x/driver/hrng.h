/***********************************************************************
 * Copyright (c)  2017 - 2020, Unicmicro Co.,Ltd .
 * All rights reserved.
 * Filename    : hrng.h
 * Description : hrng driver header file
 * Author(s)   : Dan
 * version     : V1.0
 * Modify date : 2019-04-10
 ***********************************************************************/
#ifndef __HRNG_H__
#define __HRNG_H__

#include  "um321x.h"

/************************************************************************
 * function   : rng_init
 * Description: rng initial
 * input : none
 * return: none
 ************************************************************************/
void rng_init(void);

/************************************************************************
 * function   : rng_writeseed
 * Description: write rng seed
 * input : none
 * return: none
 ************************************************************************/
void rng_write_seed(uint32_t rngseed);

/************************************************************************
 * function   : get_hrng
 * Description: get hrng value
 * input : none
 * return: hrng value
 ************************************************************************/
uint32_t get_hrng(void);

#endif

