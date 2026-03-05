/***********************************************************************
 * Copyright (c)  2017 - 2020, Unicmicro Co.,Ltd .
 * All rights reserved.
 * Filename    : hrng.c
 * Description : hrng driver source file
 * Author(s)   : Dan
 * version     : V1.0
 * Modify date : 2019-04-10
 ***********************************************************************/
#include  "hrng.h"

/************************************************************************
 * function   : rng_init
 * Description: rng initial
 * input : none
 * return: none
 ************************************************************************/
void rng_init(void)
{
	REG_SCU_HRNGCR |= (1<<0);			//随机数使能	
}

/************************************************************************
 * function   : rng_writeseed
 * Description: write rng seed
 * input : none
 * return: none
 ************************************************************************/
void rng_write_seed(uint32_t rngseed)
{
	REG_SCU_HRNGSEED = rngseed;			//写随机数种子	
}


/************************************************************************
 * function   : get_hrng
 * Description: get hrng value
 * input : none
 * return: hrng value
 ************************************************************************/
uint32_t get_hrng(void)
{
	uint32_t rngdata;
	
	rngdata = REG_SCU_HRNGDATA;			//读取随机数
	
	return rngdata;
}

