/***********************************************************************
 * Copyright (c)  2019, Unicmicro Co.,Ltd .
 * All rights reserved.
 * Filename    : lptimer.c
 * Description : lpTimer driver source file
 * Author(s)   : will
 * version     : V1.0
 * Modify date : 2019-12-09
 ***********************************************************************/
#include "lptimer.h"
#include "stdio.h"

volatile uint8_t flag_ov_int = 0;
volatile uint8_t flag_trig_int = 0;
volatile uint8_t flag_comp_int = 0;

void (*lptim_time)(void) = { 0 };
void (*lptim_trigger)(void) = { 0 };
/*******************************************************************
* Function		: LPTIMER_IRQHandler
* Description	: LPTIMER_IRQHandler
* Input			: none
* Output		: none
* Return		: none
********************************************************************/
void LPTIMER_IRQHandler(void)
{
	if(REG_LPTIM_LPTIF & VAL_LPTIM_LPTIF_OVIF)						/* 溢出中断 */
	{
		flag_ov_int = 1;
		REG_LPTIM_LPTIF |= VAL_LPTIM_LPTIF_OVIF;					/* 清除中断标志 */
		if(lptim_time != NULL)
        {
            lptim_time(); 											/* lptimer的处理函数 */
        }
	}
	if(REG_LPTIM_LPTIF & VAL_LPTIM_LPTIF_TRIGIF)					/* 外部触发中断 */
	{
		flag_trig_int = 1;
		REG_LPTIM_LPTIF |= VAL_LPTIM_LPTIF_TRIGIF;					/* 清除中断标志 */	
		if(lptim_trigger != NULL)
		{
			lptim_trigger();
		}
	}
	if(REG_LPTIM_LPTIF & VAL_LPTIM_LPTIF_COMPIF)					/* 比较匹配中断 */
	{
		flag_comp_int = 1;
		REG_LPTIM_LPTIF |= VAL_LPTIM_LPTIF_COMPIF;					/* 清除中断标志 */
	}
}

/*******************************************************************
* Function		: lptim_init
* Description	: enable lptimer clock
* Input			: none
* Output		: none
* Return		: none
********************************************************************/
void lptim_init(void)
{
	REG_SCU_PERICLKEN |= (1<<8);									/* 开启lpTimer时钟使能 */
	REG_SCU_PERIRESET |= (1<<8);									/* lpTimer正常工作 */
}

/*******************************************************************
* Function		: lptimer_start
* Description	: enable lptimer count
* Input			: none
* Output		: none
* Return		: none
********************************************************************/
void lptim_start(void)
{
	REG_LPTIM_LPTCTRL |= VAL_LPTIM_LPTCTRL_LPTEN_ENABLE;			/* 打开LPTEN使能位，启动计数器 */
}

/*******************************************************************
* Function		: lptimer_stop
* Description	: disable lptimer count
* Input			: none
* Output		: none
* Return		: none
********************************************************************/
void lptim_stop(void)
{
	REG_LPTIM_LPTCTRL &= ~VAL_LPTIM_LPTCTRL_LPTEN_ENABLE;			/* 打开LPTEN使能位，启动计数器 */
}

/*******************************************************************
* Function		: lptimer_nvic_init
* Description	: enable lptimer NVIC control 
* Input			: none
* Output		: none
* Return		: none
********************************************************************/
void lptim_nvic_init(void) 
{
	NVIC_ClearPendingIRQ(LPTIMER_IRQn);
	NVIC_EnableIRQ(LPTIMER_IRQn);
}
/*******************************************************************
* Function		: lptim_set_count
* Description	: lptim_set_count
* Input			: uint16_t count[0~65535],
* Output		: none
* Return		: none
********************************************************************/
void lptim_set_count(uint16_t count)
{
	REG_LPTIM_LPTCFG &= ~(0x00001FFF);								/* 恢复默认值 */
	REG_LPTIM_LPTCFG &= ~VAL_LPTIM_LPTCFG_MASK;
	REG_LPTIM_LPTCFG |= VAL_LPTIM_LPTCFG_TMODE_TIME;				/* 设置工作模式 */
	REG_LPTIM_LPTCFG |= VAL_LPTIM_LPTCFG_MODE_COUNT;				/* 计数模式 */
	REG_LPTIM_LPTCFG |= VAL_LPTIM_LPTCFG_CLKSEL_RCLP;				/* 选择时钟源 */
	REG_LPTIM_LPTCFG |= VAL_LPTIM_LPTCFG_DIVSEL_DIV1;				/* 设置分频值1分频 */

	REG_LPTIM_LPTTARGET = count;									/* 设置高低位目标寄存器的值 */
	REG_LPTIM_LPTIE |= VAL_LPTIM_LPTIE_OVIE_ENABLE;					/* 打开溢出中断标志使能 */						
}

/*******************************************************************
* Function		: lptim_set_us
* Description	: timer=delay us
* Input			: uint16_t us[0~65535],
*				  pfunc:timer irq
* Output		: none
* Return		: none
********************************************************************/
void lptim_set_us(uint16_t us,void (*pfunc)(),uint32_t clock_div,uint32_t clock_source)
{
	lptim_time = pfunc;												/* 中断处理函数 */
	
	REG_LPTIM_LPTCFG &= ~(0x00001FFF);								/* 恢复默认值 */
	REG_LPTIM_LPTCFG &= ~VAL_LPTIM_LPTCFG_MASK;
	REG_LPTIM_LPTCFG |= VAL_LPTIM_LPTCFG_TMODE_TIME;				/* 设置工作模式 */
	REG_LPTIM_LPTCFG |= VAL_LPTIM_LPTCFG_MODE_COUNT;				/* 计数模式 */
	REG_LPTIM_LPTCFG |= clock_div;				                    /* 设置分频值2分频 */
	REG_LPTIM_LPTCFG |= clock_source;				                /* 选择时钟源 */
	
	REG_LPTIM_LPTTARGET = us;										/* 设置高低位目标寄存器的值 */
	REG_LPTIM_LPTIE |= VAL_LPTIM_LPTIE_OVIE_ENABLE;					/* 打开溢出中断标志使能 */
}

/*******************************************************************
* Function		: lptim_set_us
* Description	: timer=delay ms
* Input			: uint16_t ms[0~65535]
*				  pfunc:timer irq
* Output		: none
* Return		: none
********************************************************************/
void lptim_set_ms(uint16_t ms,void (*pfunc)(),uint32_t clock_div,uint32_t clock_source)
{
	lptim_time = pfunc;												/* 中断处理函数 */
	
	REG_LPTIM_LPTCFG &= ~(0x00001FFF);								/* 恢复默认值 */
	REG_LPTIM_LPTCFG &= ~VAL_LPTIM_LPTCFG_MASK;
	REG_LPTIM_LPTCFG |= VAL_LPTIM_LPTCFG_TMODE_TIME;				/* 设置工作模式 */
	REG_LPTIM_LPTCFG |= VAL_LPTIM_LPTCFG_MODE_COUNT;				/* 计数模式 */
	REG_LPTIM_LPTCFG |= clock_div;			               	        /* 设置分频值32分频 */
	REG_LPTIM_LPTCFG |= clock_source;				                /* 选择时钟源 */
	
	REG_LPTIM_LPTTARGET = ms;										/* 设置高低位目标寄存器的值 */
	REG_LPTIM_LPTIE |= VAL_LPTIM_LPTIE_OVIE_ENABLE;					/* 打开溢出中断标志使能 */						
}

/*******************************************************************
* Function		: lptimer_pwm_set
* Description	: lptimer out pwm form PD5
* Input			: uint16_t cmp:cmp   			duty cyle = (cmp / target) * 100% 
*				  uint16_t target:target
* Output		: none
* Return		: none
********************************************************************/
void lptim_set_pwm(uint16_t cmp,uint16_t target,uint32_t clock_source)
{
	REG_SCU_IOCTRLPROTECT = 0xA5A55A5A; 							/* 清除IO写保护 */
	
	REG_SCU_PERICLKEN |= (1<<19);									/* 开启GPIOD时钟使能 */
	REG_SCU_PERIRESET |= (1<<19);									/* GPIOD正常工作 */
	
	REG_SCU_PDSEL |= (3<<20);										/* PD5复用为LPTIM_OUT */							
	
	REG_SCU_IOCTRLPROTECT = 0xFFFFFFFF; 							/* IO写保护 */
	
	REG_LPTIM_LPTCFG &= ~(0x00001FFF);								/* 恢复默认值 */
	REG_LPTIM_LPTCFG |= clock_source;			                  	/* 选择时钟源 */
	REG_LPTIM_LPTCFG |= VAL_LPTIM_LPTCFG_MODE_COUNT;				/* 计数模式: 连续计数模式 */
	REG_LPTIM_LPTCMP = cmp;											/* 设置高低位比较寄存器的值 */
	REG_LPTIM_LPTTARGET = target;									/* 设置高低位目标寄存器的值 */
	REG_LPTIM_LPTIE |= VAL_LPTIM_LPTIE_COMPIE_ENABLE;				/* 打开比较中断标志使能 */
	REG_LPTIM_LPTCFG |= VAL_LPTIM_LPTCFG_POLARITY_HIGHT;			/* 计数时钟分频选择: 正极性波形 */
	REG_LPTIM_LPTCFG |= VAL_LPTIM_LPTCFG_PWM_PWM;					/* 设置工作模式:PWM */
}

/*******************************************************************
* Function		: lptim_trigger_set
* Description	: lptim_trigger_set init 输入捕获
* Input			: uint32_t clock_source
*				  pfunc:capture irq function
* Output		: none
* Return		: none
********************************************************************/
void lptim_trigger_set(void (*pfunc)(),uint32_t clock_source)
{
	lptim_trigger = pfunc;
	
	REG_SCU_IOCTRLPROTECT = 0xA5A55A5A; 							/* 清除IO写保护 */
	
	REG_SCU_PERICLKEN |= (1<<16);									/* 开启GPIOA时钟使能 */
	REG_SCU_PERIRESET |= (1<<16);									/* GPIOA正常工作 */
	
	REG_SCU_PASEL |= (2<<12);										/* PA3复用为LPTIM_EXT */						
	REG_SCU_IOCTRLPROTECT = 0xFFFFFFFF; 							/* IO写保护 */
	
	REG_LPTIM_LPTCFG &= ~(0x00001FFF);								/* 恢复默认值 */
	REG_LPTIM_LPTCFG |= clock_source;				                /* 选择时钟源 */
	REG_LPTIM_LPTCFG |= VAL_LPTIM_LPTCFG_MODE_COUNT;				/* 计数模式 */
	REG_LPTIM_LPTCFG |= VAL_LPTIM_LPTCFG_EDGESEL_RISE;				/* 输入边沿选择 */
	REG_LPTIM_LPTCFG |= VAL_LPTIM_LPTCFG_TMODE_TRIGGER;				/* Trigger脉冲触发计数模式 */
	REG_LPTIM_LPTIE |= VAL_LPTIM_LPTIE_TRIGIE_ENABLE;				/* 打开外部触发中断标志使能 */
}

/*******************************************************************
* Function		: lptim_ext_asyn_set
* Description	: set lptimer ext asyn count init
* Input			: 
				  uint16_t target:target
				  pfunc:ext asyn irq function
* Output		: none
* Return		: none
********************************************************************/
void lptim_ext_asyn_set(uint16_t target,uint32_t clock_source)
{
	REG_SCU_IOCTRLPROTECT = 0xA5A55A5A; 							/* 清除IO写保护 */
	
	REG_SCU_PERICLKEN |= (1<<17);									/* 开启GPIOB时钟使能 */
	REG_SCU_PERIRESET |= (1<<17);									/* GPIOB正常工作 */
	
	REG_SCU_PBSEL |= (2<<20);										/* PB5复用为LPTIM_GATE*/								
	
	REG_SCU_IOCTRLPROTECT = 0xFFFFFFFF; 							/* IO写保护 */
	
	REG_LPTIM_LPTCFG &= ~(0x00001FFF);								/* 恢复默认值 */
	REG_LPTIM_LPTCFG |= clock_source;				                /* 选择时钟源 */
	REG_LPTIM_LPTTARGET = target;									/* 设置高低位目标寄存器的值 */
	REG_LPTIM_LPTCFG |= VAL_LPTIM_LPTCFG_TMODE_EXT;					/* 选择外部异步脉冲模式 */
	REG_LPTIM_LPTIE |= VAL_LPTIM_LPTIE_OVIE_ENABLE;					/* 打开溢出中断标志使能 */						
}

/*******************************************************************
* Function		: lptim_time_out_set
* Description	: set lptimer time out mode init
* Input			: 
*				  uint16_t target:target
*                 uint32_t clock_source
* Output		: none
* Return		: none
********************************************************************/
void lptim_time_out_set(uint16_t target,uint32_t clock_source)
{
	REG_SCU_IOCTRLPROTECT = 0xA5A55A5A; 							/* 清除IO写保护 */
	
	REG_SCU_PERICLKEN |= (1<<16);									/* 开启GPIOA时钟使能 */
	REG_SCU_PERIRESET |= (1<<16);									/* GPIOA正常工作 */
	
	REG_SCU_PASEL |= (2<<12);										/* PA3复用为LPTIM_EXT */							
	
	REG_SCU_IOCTRLPROTECT = 0xFFFFFFFF; 							/* IO写保护 */
	
	REG_LPTIM_LPTCFG &= ~(0x00001FFF);								/* 恢复默认值 */
	REG_LPTIM_LPTCFG |= clock_source;				                /* 时钟源选择 */
	REG_LPTIM_LPTCFG |= VAL_LPTIM_LPTCFG_MODE_COUNT;				/* 计数模式 */
	REG_LPTIM_LPTTARGET = target;									/* 设置高低位目标寄存器的值 */
	REG_LPTIM_LPTCFG |= VAL_LPTIM_LPTCFG_TMODE_TIMEOUT;				/* 模式选择 */	
	REG_LPTIM_LPTCFG |= VAL_LPTIM_LPTCFG_TRIGCFG_FALL;				/* 外部触发边沿选择 */
	REG_LPTIM_LPTIE |= VAL_LPTIM_LPTIE_OVIE_ENABLE;					/* 打开溢出中断标志使能 */						
}


