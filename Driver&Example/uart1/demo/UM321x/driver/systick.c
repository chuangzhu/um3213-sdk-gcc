/***********************************************************************
 * Copyright (c)  2017 - 2020, Unicmicro Co.,Ltd .
 * All rights reserved.
 * Filename    : systick.c
 * Description : systick driver source file
 * Author(s)   : Dan
 * version     : V1.0
 * Modify date : 2019-04-10
 ***********************************************************************/
 
#include  "systick.h"
#include  "stdio.h"

void (*systickfunc)(void) = { 0 };

/***********************************************************************************************************
 * Function		: systick_init
 * Description	: systick初始化并使能时钟开始计数
 * Input		: none
 * Output		: none
 * Return		: none
 ***********************************************************************************************************/
void systick_init(void)
{
	//Systick 重载值寄存器SYS_RVR默认值为0xFFFFFF
	REG_SYSTICK_CSR |= (1<<2);										/* SysTick使用系统时钟 */
	REG_SYSTICK_CVR = 0x00;        				   	 				/* 清空计数器 */
	
#ifdef SYSTICK_IRQ_ENABLE											//中断
	systick_irq_en(systick_printf);									//SysTick中断使能
#endif
	REG_SYSTICK_CSR |= (1<<0);      			              		//SysTick定时器使能,开始向下计数
}

/***********************************************************************************************************
 * Function		: systick_irq_en
 * Description	: 使能中断
 * Input		: none
 * Output		: none
 * Return		: none
 ***********************************************************************************************************/
void systick_irq_en(void (*pfunc)())
{
	systickfunc = pfunc;
	
	REG_SYSTICK_CSR |= (1<<1);      																		/* 使能中断 */
	NVIC_ClearPendingIRQ(SysTick_IRQn);
	NVIC_EnableIRQ(SysTick_IRQn);
}

/***********************************************************************************************************
 * Function		: systick_get_flag
 * Description	: 获取溢出标志
 * Input		: none
 * Output		: none
 * Return		: none
 ***********************************************************************************************************/
uint32_t systick_get_flag(void)
{
	return ((REG_SYSTICK_CSR & (1<<16))>>16);
}

/***********************************************************************************************************
 * Function		: systick_get_load
 * Description	: 获取重载值
 * Input		: none
 * Output		: none
 * Return		: none
 ***********************************************************************************************************/
uint32_t systick_get_load(void)
{
	return REG_SYSTICK_RVR;
}

/***********************************************************************************************************
 * Function		: systick_set_load
 * Description	: 设置重载值
 * Input		: none
 * Output		: none
 * Return		: none
 ***********************************************************************************************************/
void systick_set_load(uint32_t load)
{
	REG_SYSTICK_RVR = load;
}

/***********************************************************************************************************
 * Function		: systick_get_count
 * Description	: 获取当前计数值
 * Input		: none
 * Output		: none
 * Return		: none
 ***********************************************************************************************************/
uint32_t systick_get_count(void)
{
	return REG_SYSTICK_CVR;
}

/***********************************************************************************************************
 * Function		: systick_clear_count
 * Description	: 当前计数值清0
 * Input		: none
 * Output		: none
 * Return		: none
 ***********************************************************************************************************/
void systick_clear_count(void)
{
	REG_SYSTICK_CVR = 0x00;
}

/***********************************************************************************************************
 * Function		: SysTick_Handler
 * Description	: 中断处理函数
 * Input		: none
 * Output		: none
 * Return		: none
 ***********************************************************************************************************/
void SysTick_Handler(void)
{
	if(systickfunc != NULL)
	{
		((void(*)())(systickfunc))();
	}
}

