/***********************************************************************
 * Copyright (c)  2019, Unicmicro Co.,Ltd .
 * All rights reserved.
 * Filename    : lptimer.c
 * Description : lpTimer driver header file
 * Author(s)   : will
 * version     : V1.0
 * Modify date : 2019-12-09
 ***********************************************************************/
#ifndef __LPTIMER_H__
#define __LPTIMER_H__

#include  "um321x.h"


#define VAL_LPTIM_LPTCFG_MASK					(uint32_t)(0x00000FFF)
																   
#define VAL_LPTIM_LPTCFG_TMODE_TIME				(uint32_t)(0x00000000)	/* 工作模式选择: 带波形输出的普通定时器模式 */
#define VAL_LPTIM_LPTCFG_TMODE_TRIGGER			(uint32_t)(0x00000001)	/* 工作模式选择: Trigger脉冲触发计数模式 */
#define VAL_LPTIM_LPTCFG_TMODE_EXT				(uint32_t)(0x00000002)	/* 工作模式选择: 外部异步脉冲计数模式 */
#define VAL_LPTIM_LPTCFG_TMODE_TIMEOUT			(uint32_t)(0x00000003)	/* 工作模式选择: Timeout模式 */
																   
#define VAL_LPTIM_LPTCFG_MODE_COUNT				(uint32_t)(0x00000000)	/* 计数模式: 连续计数模式 */
#define VAL_LPTIM_LPTCFG_MODE_ONCE				(uint32_t)(0x00000004)	/* 计数模式: 单次计数模式 */
																   
#define VAL_LPTIM_LPTCFG_PWM_CYCLE				(uint32_t)(0x00000000)	/* 脉宽调制模式: 周期方波输出模式 */
#define VAL_LPTIM_LPTCFG_PWM_PWM				(uint32_t)(0x00000008)	/* 脉宽调制模式: PWM输出模式 */
																   
#define VAL_LPTIM_LPTCFG_POLARITY_HIGHT			(uint32_t)(0x00000000)	/* 计数时钟分频选择: 正极性波形 */
#define VAL_LPTIM_LPTCFG_POLARITY_LOWER			(uint32_t)(0x00000010)	/* 计数时钟分频选择: 负极性波形 */
																   
#define VAL_LPTIM_LPTCFG_TRIGCFG_RISE			(uint32_t)(0x00000000)	/* 外部触发边沿选择: 外部输入信号上升沿trigger */
#define VAL_LPTIM_LPTCFG_TRIGCFG_FALL			(uint32_t)(0x00000020)	/* 外部触发边沿选择: 外部输入信号下降沿trigger */
#define VAL_LPTIM_LPTCFG_TRIGCFG_RISE_FALL		(uint32_t)(0x00000040)	/* 外部触发边沿选择: 外部输入信号上升下降沿trigger */
#define VAL_LPTIM_LPTCFG_TRIGCFG_RISE_FALL1		(uint32_t)(0x00000060)	/* 外部触发边沿选择: 外部输入信号上升下降沿trigger */
																   
#define VAL_LPTIM_LPTCFG_EDGESEL_RISE			(uint32_t)(0x00000000)	/* LPTIN输入边沿选择: LPTIN的上升沿计数 */
#define VAL_LPTIM_LPTCFG_EDGESEL_FALL			(uint32_t)(0x00000080)	/* LPTIN输入边沿选择: LPTIN的下降沿计数 */
																   
#define VAL_LPTIM_LPTCFG_CLKSEL_LSCLK			(uint32_t)(0x00000000)	/* 时钟源选择: LSCLK作为计数时钟 */
#define VAL_LPTIM_LPTCFG_CLKSEL_RCLP			(uint32_t)(0x00000100)	/* 时钟源选择: RCLP作为计数时钟 */
#define VAL_LPTIM_LPTCFG_CLKSEL_PCLK			(uint32_t)(0x00000200)	/* 时钟源选择: PCLK的门控时钟作为计数时钟 */
#define VAL_LPTIM_LPTCFG_CLKSEL_LPTIN			(uint32_t)(0x00000300)	/* 时钟源选择: LPTIN作为计数时钟 */
																   
#define VAL_LPTIM_LPTCFG_DIVSEL_DIV1			(uint32_t)(0x00000000)	/* 计数时钟分频选择: 1分频 */
#define VAL_LPTIM_LPTCFG_DIVSEL_DIV2			(uint32_t)(0x00000400)	/* 计数时钟分频选择: 2分频 */
#define VAL_LPTIM_LPTCFG_DIVSEL_DIV4			(uint32_t)(0x00000800)	/* 计数时钟分频选择: 4分频 */
#define VAL_LPTIM_LPTCFG_DIVSEL_DIV8			(uint32_t)(0x00000C00)	/* 计数时钟分频选择: 8分频 */
#define VAL_LPTIM_LPTCFG_DIVSEL_DIV16			(uint32_t)(0x00001000)	/* 计数时钟分频选择: 16分频 */
#define VAL_LPTIM_LPTCFG_DIVSEL_DIV32			(uint32_t)(0x00001400)	/* 计数时钟分频选择: 32分频 */
#define VAL_LPTIM_LPTCFG_DIVSEL_DIV64			(uint32_t)(0x00001800)	/* 计数时钟分频选择: 64分频 */
#define VAL_LPTIM_LPTCFG_DIVSEL_DIV128			(uint32_t)(0x00001C00)	/* 计数时钟分频选择: 128分频 */
																   
#define VAL_LPTIM_LPTIE_COMPIE_DISABLE			(uint32_t)(0x00000000)	/* 比较匹配中断使能位: 计数器值和比较值匹配中断使能 */
#define VAL_LPTIM_LPTIE_COMPIE_ENABLE			(uint32_t)(0x00000001)	/* 比较匹配中断使能位: 计数器值和比较值匹配中断禁止 */
																   
#define VAL_LPTIM_LPTIE_OVIE_DISABLE			(uint32_t)(0x00000000)	/* 计数器溢出中断使能位: 计数器溢出中断禁止 */
#define VAL_LPTIM_LPTIE_OVIE_ENABLE				(uint32_t)(0x00000002)	/* 计数器溢出中断使能位: 计数器溢出中断使能 */
																   
#define VAL_LPTIM_LPTIE_TRIGIE_DISABLE			(uint32_t)(0x00000000)	/* 外部触发到来中断使能位: 外部触发到来中断禁止 */
#define VAL_LPTIM_LPTIE_TRIGIE_ENABLE			(uint32_t)(0x00000004)	/* 外部触发到来中断使能位: 外部触发到来中断使能 */
																   
#define VAL_LPTIM_LPTIF_COMPIF					(uint32_t)(0x00000001)	/* 外部触发到来中断标志位，写1清零 */
#define VAL_LPTIM_LPTIF_OVIF					(uint32_t)(0x00000002)	/* 计数器溢出中断使能位，写1清零 */
#define VAL_LPTIM_LPTIF_TRIGIF					(uint32_t)(0x00000004)	/* 比较匹配中断使能位，写1清零 */
																   
																  
#define VAL_LPTIM_LPTCTRL_LPTEN_DISABLE			(uint32_t)(0x00000000)	/* LPTIM使能位: 禁止计数器计数 */
#define VAL_LPTIM_LPTCTRL_LPTEN_ENABLE			(uint32_t)(0x00000001)	/* LPTIM使能位: 使能计数器计数 */

extern volatile uint8_t flag_ov_int;
extern volatile uint8_t flag_trig_int;
extern volatile uint8_t flag_comp_int;
/*******************************************************************
* Function		: lptim_init
* Description	: enable lptimer clock
* Input			: none
* Output		: none
* Return		: none
********************************************************************/
void lptim_init(void);													/* 初始化定时器 */

/*******************************************************************
* Function		: lptimer_start
* Description	: enable lptimer count
* Input			: none
* Output		: none
* Return		: none
********************************************************************/
void lptim_start(void);													/* 启动定时器 */

/*******************************************************************
* Function		: lptimer_stop
* Description	: disable lptimer count
* Input			: none
* Output		: none
* Return		: none
********************************************************************/
void lptim_stop(void);													/* 停止定时器 */

/*******************************************************************
* Function		: lptimer_nvic_init
* Description	: enable lptimer NVIC control 
* Input			: none
* Output		: none
* Return		: none
********************************************************************/
void lptim_nvic_init(void);												/* 初始化中断控制器 */

/*******************************************************************
* Function		: lptim_set_us
* Description	: timer=delay us
* Input			: uint16_t us[0~65535],
*				  pfunc:timer irq
* Output		: none
* Return		: none
********************************************************************/
void lptim_set_us(uint16_t us,void (*pFunc)(),uint32_t clock_div,uint32_t clock_source);							/* 普通定时器us */

/*******************************************************************
* Function		: lptim_set_us
* Description	: timer=delay ms
* Input			: uint16_t ms[0~65535]
*				  pfunc:timer irq
* Output		: none
* Return		: none
********************************************************************/
void lptim_set_ms(uint16_t ms,void (*pfunc)(),uint32_t clock_div,uint32_t clock_source);							/* 普通定时器ms */

/*******************************************************************
* Function		: lptimer_pwm_set
* Description	: lptimer out pwm form PD5
* Input			: uint16_t cmp:cmp   			duty cyle = (cmp / target) * 100% 
*				  uint16_t target:target
* Output		: none
* Return		: none
********************************************************************/
void lptim_set_pwm(uint16_t cmp,uint16_t target,uint32_t clock_source);							/* PWM输出 */

/*******************************************************************
* Function		: lptim_trigger_set
* Description	: lptim_trigger_set init
* Input			: uint32_t clock_source
*				  pfunc:capture irq function
* Output		: none
* Return		: none
********************************************************************/
void lptim_trigger_set(void (*pfunc)(),uint32_t clock_source);								/* Trigger脉冲触发计数(输入捕获) */

/*******************************************************************
* Function		: lptim_ext_asyn_set
* Description	: set lptimer ext asyn count init
* Input			: 
				  uint16_t target:target
				  pfunc:ext asyn irq function
* Output		: none
* Return		: none
********************************************************************/
void lptim_ext_asyn_set(uint16_t target,uint32_t clock_source);						/* 外部异步脉冲计数模式 */

/*******************************************************************
* Function		: lptim_time_out_set
* Description	: set lptimer time out mode init
* Input			: 
*				  uint16_t target:target
*                 uint32_t clock_source
* Output		: none
* Return		: none
********************************************************************/
void lptim_time_out_set(uint16_t target,uint32_t clock_source);						/* time out模式 */

/*******************************************************************
* Function		: lptim_set_count
* Description	: lptim_set_count
* Input			: uint16_t count[0~65535],
* Output		: none
* Return		: none
********************************************************************/
void lptim_set_count(uint16_t count);


#endif
