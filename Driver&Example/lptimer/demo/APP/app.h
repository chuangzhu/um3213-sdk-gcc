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

void uart_init(void);

/*******************************************************************
* Function		: lptimer_us_irq
* Description	: 定时中断处理函数
* Input			: none
* Output		: none
* Return		: none
********************************************************************/
void lptimer_us_irq(void);

/*******************************************************************
* Function		: lptim_set_us_test
* Description	: lptim_set_us_test
* Input			: none
* Output		: none
* Return		: none
********************************************************************/
void lptim_set_us_test(void);

/*******************************************************************
* Function		: lptimer_ms_irq
* Description	: 定时中断处理函数
* Input			: none
* Output		: none
* Return		: none
********************************************************************/
void lptimer_ms_irq(void);

/*******************************************************************
* Function		: lptim_set_ms_test
* Description	: lptim_set_ms_test
* Input			: none
* Output		: none
* Return		: none
********************************************************************/
void lptim_set_ms_test(void);

/*******************************************************************
* Function		: lptimer_pwm_set_test
* Description	: lptimer_pwm_set_test
* Input			: none
* Output		: none
* Return		: none
********************************************************************/
void lptimer_pwm_set_test(void);

/*******************************************************************
* Function		: lptimer_trigger_irq
* Description	: lptimer_trigger_irq
* Input			: none
* Output		: none
* Return		: none
********************************************************************/
void lptimer_trigger_irq(void);

/*******************************************************************
* Function		: lptimer_trigger_set_test
* Description	: lptimer_trigger_set_test
* Input			: none
* Output		: none
* Return		: none
********************************************************************/
void lptimer_trigger_set_test(void);

/*******************************************************************
* Function		: lptimer_ext_asyn_set_test
* Description	: lptimer_ext_asyn_set_test
* Input			: none
* Output		: none
* Return		: none
********************************************************************/
void lptimer_ext_asyn_set_test(void);

/*******************************************************************
* Function		: lptimer_time_out_test
* Description	: lptimer_time_out_test
* Input			: none
* Output		: none
* Return		: none
********************************************************************/
void lptimer_time_out_test(void);

/*******************************************************************
* Function		: lptimer_test
* Description	: lptimer_test
* Input			: none
* Output		: none
* Return		: none
********************************************************************/
void lptimer_test(void);


#endif



