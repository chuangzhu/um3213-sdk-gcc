/***********************************************************************
 * Copyright (c)  2017 - 2020, Unicmicro Co.,Ltd .
 * All rights reserved.
 * Filename    : app.c
 * Description : app source file
 * Author(s)   : Dan
 * version     : V1.0
 * Modify date : 2019-02-21
 ***********************************************************************/
#include  "app.h"
#include  "config.h"
#include  "lptimer.h"
#include  "uart0.h"

volatile uint8_t rx_flag = 0;

/************************************************************************
 * function   : uart0_rec_pro
 * Description: uart0_rec_pro 串口接收处理回调函数
 * input : none
 * return: none
 ************************************************************************/
void uart0_rec_pro(void)
{
	rx_count++;
	rx_flag = 1;	
}
/************************************************************************
 * function   : uart0_send_pro
 * Description: uart0_send_pro 串口发送处理回调函数
 * input : none
 * return: none
 ************************************************************************/
void uart0_send_pro(void)
{
	tx_flag = 1;
}

/************************************************************************
 * function   : uart_init
 * Description: uart_init 串口初始化
 * input : none
 * return: none
 ************************************************************************/
void uart_init(void)
{
	rx_flag = 0;
	uart0_init(UART0_BAUD_RATE,uart0_rec_pro,uart0_send_pro);
}

/*******************************************************************
* Function		: lptimer_us_irq
* Description	: 定时中断处理函数
* Input			: none
* Output		: none
* Return		: none
********************************************************************/
void lptimer_us_irq(void)
{
	static uint32_t count =0;
	static uint32_t time = 0;
	if(count++ == 16)
	{
		count = 0;
		printfS("lptime=%d\r\n",time++);
	}
}

/*******************************************************************
* Function		: lptim_set_us_test
* Description	: lptim_set_us_test
* Input			: none
* Output		: none
* Return		: none
********************************************************************/
void lptim_set_us_test(void)
{
	lptim_init();
	lptim_set_us(65535,lptimer_us_irq,VAL_LPTIM_LPTCFG_DIVSEL_DIV2,VAL_LPTIM_LPTCFG_CLKSEL_PCLK);
	lptim_nvic_init();
	lptim_start();
	while(1)
	{
	
	}
}

/*******************************************************************
* Function		: lptimer_ms_irq
* Description	: 定时中断处理函数
* Input			: none
* Output		: none
* Return		: none
********************************************************************/
void lptimer_ms_irq(void)
{
	static uint32_t count =0;
	static uint32_t time = 0;
	if(count++ == 1000)
	{
		count = 0;
		printfS("lptime=%d\r\n",time++);
	}
}

/*******************************************************************
* Function		: lptim_set_ms_test
* Description	: lptim_set_ms_test
* Input			: none
* Output		: none
* Return		: none
********************************************************************/
void lptim_set_ms_test(void)
{
	lptim_init();
	lptim_set_ms(1000,lptimer_ms_irq,VAL_LPTIM_LPTCFG_DIVSEL_DIV32,VAL_LPTIM_LPTCFG_CLKSEL_PCLK);
	lptim_nvic_init();
	lptim_start();
	while(1)
	{
	
	}
}

/*******************************************************************
* Function		: lptimer_pwm_set_test
* Description	: lptimer_pwm_set_test
* Input			: none
* Output		: none
* Return		: none
********************************************************************/
void lptimer_pwm_set_test(void)
{
	printfS("lptimer pwm test is start!\r\n"); 
	lptim_init();
	lptim_set_pwm(10000,20000,VAL_LPTIM_LPTCFG_CLKSEL_PCLK);
	lptim_nvic_init();
	lptim_start();
	printfS("lptimer pwm......!\r\n"); 
	while(1)
	{
	
	}
}

/*******************************************************************
* Function		: lptimer_trigger_irq
* Description	: lptimer_trigger_irq
* Input			: none
* Output		: none
* Return		: none
********************************************************************/
void lptimer_trigger_irq(void)
{
	printfS("trigger cnt=%d\r\n",REG_LPTIM_LPTCNT);
}

/*******************************************************************
* Function		: lptimer_trigger_set_test
* Description	: lptimer_trigger_set_test
* Input			: none
* Output		: none
* Return		: none
********************************************************************/
void lptimer_trigger_set_test(void)
{
	lptim_init();
	lptim_trigger_set(lptimer_trigger_irq,VAL_LPTIM_LPTCFG_CLKSEL_PCLK);
	lptim_nvic_init();
	lptim_start();
	while(1)
	{
		
	}
}

/*******************************************************************
* Function		: lptimer_ext_asyn_set_test
* Description	: lptimer_ext_asyn_set_test
* Input			: none
* Output		: none
* Return		: none
********************************************************************/
void lptimer_ext_asyn_set_test(void)
{
	lptim_init();
	lptim_ext_asyn_set(1000,VAL_LPTIM_LPTCFG_CLKSEL_LPTIN);
	lptim_nvic_init();
	lptim_start();
	while(1)
	{
		printfS("ext asyn cnt=%d\r\n",REG_LPTIM_LPTCNT);
	}
}

/*******************************************************************
* Function		: lptimer_time_out_test
* Description	: lptimer_time_out_test
* Input			: none
* Output		: none
* Return		: none
********************************************************************/
void lptimer_time_out_test(void)
{
	printfS("lptimer time out test start\r\n");
	lptim_init();
	lptim_time_out_set(65535,VAL_LPTIM_LPTCFG_CLKSEL_LSCLK);		//第一次脉冲来时开始计数，若计数到目标值前没有脉冲到来，则触发溢出超时中断
	lptim_nvic_init();
	lptim_start();
	while(!flag_ov_int)
	{
		printfS("time out cnt=%d\r\n",REG_LPTIM_LPTCNT);
	}
	printfS("lptimer count time out\r\n");
}


/*******************************************************************
* Function		: lptimer_test
* Description	: lptimer_test
* Input			: none
* Output		: none
* Return		: none
********************************************************************/
void lptimer_test(void)
{
	printfS("System run at %dHz\n\r", SystemCoreClock);
	printfS("lptimer test start!!\r\n");
//	lptim_set_us_test();			//delay us 1-65535us
	lptim_set_ms_test();			//delay ms 1-65535ms
//	lptimer_pwm_set_test();			//PWM test
//	lptimer_trigger_set_test();		//外部脉冲触发计数
//	lptimer_ext_asyn_set_test();	//外部异步脉冲计数
//	lptimer_time_out_test();		//Timeout test
	while(1)
	{
	
	}
}



