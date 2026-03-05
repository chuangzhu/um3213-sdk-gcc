/***********************************************************************
 * Copyright (c)  2017 - 2020, Unicmicro Co.,Ltd .
 * All rights reserved.
 * Filename    : system_um321x.c
 * Description : system config source file (for example: clock config.....)
 * Author(s)   : Dan
 * version     : V1.0
 * Modify date : 2019-04-10
 ***********************************************************************/
#include  "system_um321x.h"
#include  "config.h"

uint32_t SystemCoreClock = 0;   //core时钟，HCLK  (uint:Hz)
uint32_t SRCClock = 32000000;   //源时钟,clk_src, (uint:Hz)
uint32_t PCLK = 0;     		  //APB时钟/PCLK,外设时钟 (uint:Hz)
uint32_t RCLClock = 32000;   	  //RCL时钟,clk_src, (uint:Hz)
/************************************************************************
 * function   : clock_init
 * Description: clock init, initil several clock variables
 * input : 
 		   uint32_t system_clk_mhz: expected system core clock
 * return: none
 ************************************************************************/
void clock_init(uint32_t system_clk_hz)
{
	uint8_t wait_time=0;
	uint8_t i,regdata;
	uint8_t div=0;
	uint32_t temp,rch32m,rcl32k;
	
	div=SRCClock/system_clk_hz;
	
	REG_SCU_CTRLPROTECT = 0xA5A55A5A;				 //清除SYSCTRL0的写保护
	temp = REG_SCU_CTRL0 & (~(3<<17));
	temp &= ~(3<<9);
	REG_SCU_CTRL0 = temp|CLK_DIV_RCH|CLK_DIV_APB;	//RCH时钟源和APB分频配置

	REG_SCU_CTRLPROTECT = 0xA5A55A5A;		 		//清除SYSCTRL0的写保护
	REG_SCU_CTRL0 = (REG_SCU_CTRL0&(~(7<<6)))|((div-1)<<6);	//HCLK分频配置
	
	REG_SCU_CTRLPROTECT = 0xA5A55A5A;		 		//清除SYSCTRL0的写保护
	REG_SCU_CTRL0 |= 1<<0;					 		//RCH时钟使能
	while((REG_SCU_OSCCTRL&0x400) == 0x00);  		//等待时钟稳定
	
	REG_SCU_CTRLPROTECT = 0xA5A55A5A;		 		//清除SYSCTRL0的写保护
	REG_SCU_CTRL0 &= ~(1<<14);				 		//系统时钟来源为系统高速时钟
	
	REG_SCU_CTRLPROTECT = 0xA5A55A5A;				//清除SYSCTRL0的写保护
	REG_SCU_CTRL0 &= ~(1<<13);				 		//高频时钟选择内部高速时钟RCH

				 
	//系统时钟频率
	rch32m = (*(volatile uint32_t *)(0x00010034));
	if ((rch32m <= 34000000) && (rch32m >= 30000000)) SystemCoreClock = rch32m;
    else SystemCoreClock = system_clk_hz;

	div = 1;
	regdata = ((REG_SCU_CTRL0>>9)&0x03);
	for(i=0; i<regdata; i++)
	{
		div = div*2;	
	}
	
    PCLK = SystemCoreClock/div;		


	//RCL时钟频率
	rcl32k = (*(volatile uint32_t *)(0x00010038));
	rcl32k = rcl32k/100;
	if ((rcl32k <= 34000) && (rcl32k >= 30000)) RCLClock = rcl32k;
	
	
	/*EFC配置*/
	REG_SCU_PERICLKEN |= (1<<20);
	REG_EFC_CTRL = (REG_EFC_CTRL &(~(0x0f<<3))) | (wait_time << 3);
	
	/*默认上拉配置*/
	REG_SCU_IOCTRLPROTECT = 0xA5A55A5A; //清除IO写保护 
	REG_SCU_PADPU = 0xFC7C300F; 
	REG_SCU_IOCTRLPROTECT = 0xffffffff; //开启IO写保护
}

/************************************************************************
 * function   : SystemInit
 * Description: SystemInit
 * input : none
 * return: none
 ************************************************************************/
void SystemInit(void)
{
    clock_init(FCLK);
}

void SystemCoreClockUpdate(void)
{
    //SystemCoreClock=FCLK;
}

/*****************************************************************************
Function Name	sys_entersleep
Function Definition	void sys_entersleep (void)
Function Description	Enter sleep mode
Input Parameters	    No
Return Value	        No
Condition	            No
Function called	-
*****************************************************************************/
void sys_entersleep(void)
{
	//Sleep
	SCB->SCR &= ~(1<<2);			    //sleep	
	//issue sleep command
	__WFI();	//enter sleep	
	return;
}
/*****************************************************************************
Function Name	sys_enterdeepsleep
Function Definition	void sys_enterdeepsleep (void)
Function Description	Enter deepsleep mode
Input Parameters	    No
Return Value	        No
Condition	            No
Function called	-
*****************************************************************************/
void sys_enterdeepsleep(void)
{
	//Deep Sleep
	SCB->SCR |= (1<<2);					//deep sleep
	//issue deep sleep command
	__WFI();	//enter deep sleep

	return;
}
/*****************************************************************************
Function Name	sys_enterstop
Function Definition	void sys_enterstop (void)
Function Description	Enter stop mode
Input Parameters	    No
Return Value	        No
Condition	            No
Function called	-
*****************************************************************************/
void sys_enterstop(void)
{
	SCB->SCR |= (1<<2);		
	__WFI();	//enter stop
	return;
}

