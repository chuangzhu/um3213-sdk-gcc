/***********************************************************************
 * Copyright (c)  2017 - 2020, Unicmicro Co.,Ltd .
 * All rights reserved.
 * Filename    : um_gtimer.h
 * Description : um_gtimer header file
 * Author(s)   : Dan
 * version     : V1.0
 * Modify date : 2019-02-21
 ***********************************************************************/
#ifndef __GTIMER_H__
#define __GTIMER_H__

#include  "um321x.h"


#define gtimer_interrupt         //溢出中断
//#define gtimer_capture             //输入捕获


/*******************************************************************
* Function		: gtimer0_pwm_out_test
* Description	: gtimer0_pwm_out_test
* Input			: uint32_t arr
*				  uint16_t div
				  uint32_t duty
* Return		: none
********************************************************************/
void gtimer0_pwm_out_test(uint32_t arr,uint16_t div,uint32_t duty);

/*******************************************************************
* Function		: gtimer0_interrupt_test
* Description	: gtimer0_interrupt_test
* Input			: uint32_t arr
*				  uint16_t div
* Return		: none
********************************************************************/
void gtimer0_interrupt_test(uint32_t arr,uint16_t div,void (*pfunc)());

/*******************************************************************
* Function		: gtimer0_capture_counter_test
* Description	: gtimer0_capture_counter_test
* Input			: uint16_t div
* Return		: none
********************************************************************/
void gtimer0_capture_counter_test(uint16_t div);


#endif
