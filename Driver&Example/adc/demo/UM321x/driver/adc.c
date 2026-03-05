/***********************************************************************
 * Copyright (c)  2017 - 2020, Unicmicro Co.,Ltd .
 * All rights reserved.
 * Filename    : adc.c
 * Description : adc controller source file
 * Author(s)   : Chloe
 * version     : V1.0
 * Modify date : 2019-03-06
 ***********************************************************************/
#include "adc.h"
#include  "stdio.h"


void (*adcfunc)(void) = { 0 };
/************************************************************************
 * function   : ADC_IRQHandler
 * Description: (ADC interrupt handle)
 * input : none
 * return: none
 ************************************************************************/
void ADC_IRQHandler(void)
{
	
	if(adcfunc != NULL)
	{
		((void(*)())(adcfunc))();
		
	}
}


/************************************************************************
 * function   : adc_gpio_config
 * Description: adc gpio config 
 * GPIO 端口初始化: 输入输出，模拟，上下拉，推挽/开漏输出,时钟初始化
 * GPIO有4个模拟输入通道：PA1--AIN0 PA2--AIN1 PD5--AIN2 
							PD6--AIN3 
 * input : none
 * return: none
 ************************************************************************/
void adc_gpio_config(void)
{
	REG_SCU_PERICLKEN |= (1<<16)| (1<<19);				//开启相关的GPIOA GPIOD外设时钟
	REG_SCU_IOCTRLPROTECT = 0xA5A55A5A;
	REG_SCU_PADADS |= (1<<2);							//使用通道1：AIN1--PA2
	
	REG_SCU_IOCTRLPROTECT = 0xA5A55A5A;
	REG_SCU_PADADS |= (1<<30);							//使用通道3：AIN3--PD6
	
}

/************************************************************************
 * function   : adc_single_mode_one_channel
 * Description: adc_single_mode_one_channel configuration
 * 软件启动的ADC单次转换测试：一通道
 * 能转换多条通道，但只能转换一次
 * input : none
 * return: none
 ************************************************************************/
void adc_single_mode_one_channel(void)
{
	uint32_t temp = 0;
					
	REG_SCU_PERICLKEN |= ADC_CLKEN;									//开启ADC时钟
	REG_SCU_PERIRESET |= ADC_RESET;									//ADC复位
					
	REG_ADC_GCR &= ~ADC_PD_ON;				
	REG_ADC_GCR &= ~ADC_RST;				
				
	temp = ADC_SINGLE_MODE \
			| ADC_CLK_ICD | ADC_RCLR_EN \
			| ADC_RXFIFO_MODE;										//使能RX FIFO模式，rxtlf位置0能让RX FIFO在有至少一个有效数据时即可触发中断
	REG_ADC_GCR |= temp; 											//ADC上电，连续转换模式,使用内部时钟分频器，使能ADC数据寄存器读清
			
	REG_ADC_CDR &= ~ADC_CLK_DIV;									//清空分频寄存器
	REG_ADC_CDR = ADC_CLK_DIV_2;									//二分频
	REG_ADC_COUNT = ADC_SWITCH_COUNT_0;								
							
	REG_ADC_GCR |= ADC_EN;											//启动ADC
	temp = ADC_CH3_EN;												//选择待转换通道
	REG_ADC_GCR |= temp;				
				

}

/************************************************************************
 * function   : adc_single_mode_multi_channels
 * Description: adc_single_mode_multi_channels configuration
 * 软件启动的ADC单次转换测试：多通道
 * 能一次转换多条通道
 * input : none
 * return: none
 ************************************************************************/
void adc_single_mode_multi_channels(void)
{
	uint32_t temp = 0;
	
	REG_SCU_PERICLKEN |= ADC_CLKEN;						  			//开启ADC时钟
	REG_SCU_PERIRESET |= ADC_RESET;						  			//ADC复位
	
	REG_ADC_GCR &= ~ADC_PD_ON;
	REG_ADC_GCR &= ~ADC_RST;

	temp = ADC_SINGLE_MODE \
			| ADC_CLK_ICD | ADC_RCLR_EN \
			| ADC_RXFIFO_MODE;							  			//使能RX FIFO模式，rxtlf位置0能让RX FIFO在有至少一个有效数据时即可触发中断
	REG_ADC_GCR |= temp; 								  			//ADC上电，连续转换模式,使用内部时钟分频器，使能ADC数据寄存器读清
			
	REG_ADC_CDR &= ~ADC_CLK_DIV;									//清空分频寄存器
	REG_ADC_CDR = ADC_CLK_DIV_2;									//二分频
	REG_ADC_COUNT = ADC_SWITCH_COUNT_0;				      						
						
	REG_ADC_GCR |= ADC_EN;							      			//启动ADC
	temp = ADC_CH1_EN|ADC_CH3_EN;						  			//选择待转换通道
	REG_ADC_GCR |= temp;			
	
}

/************************************************************************
 * function   : adc_continuous_mode
 * Description: adc_continuous_mode configuration
 * 软件启动的ADC连续转换测试
 * 能对多条通道进行循环转换
 * 循环转换模式里，转换后的数据会放到RX FIFO里
 * 寄存器RXREG是RX FIFO的入口，中断触发后读取RXREG寄存器
 * input : none
 * return: none
 ************************************************************************/
void adc_continuous_mode(void)
{
	uint32_t temp = 0;
	
	REG_SCU_PERICLKEN |= ADC_CLKEN;								//开启ADC时钟
	REG_SCU_PERIRESET |= ADC_RESET;								//ADC复位
	
	REG_ADC_GCR &= ~ADC_PD_ON;
	REG_ADC_GCR &= ~ADC_RST;

	temp = ADC_CONTINUOUS_MODE \
			| ADC_CLK_ICD | ADC_RCLR_EN \
			| ADC_RXFIFO_MODE;									//使能RX FIFO模式，rxtlf位置0能让RX FIFO在有至少一个有效数据时即可触发中断
	REG_ADC_GCR |= temp; 										//ADC上电，连续转换模式,使用内部时钟分频器，使能ADC数据寄存器读清
	
	REG_ADC_CDR &= ~ADC_CLK_DIV;								//清空分频寄存器
	REG_ADC_CDR = ADC_CLK_DIV_2;								//二分频
	REG_ADC_COUNT = ADC_SWITCH_COUNT_0;	

	REG_ADC_GCR |= ADC_EN;										//启动ADC
	temp = ADC_CH3_EN;											//选择待转换通道
	REG_ADC_GCR |= temp;			
	
}

/************************************************************************
 * function   : adc_convert_start
 * Description: adc_convert_start enable
 * 启动ADC转换
 * input : none
 * return: none
 ************************************************************************/
void adc_convert_start(void)
{
	REG_ADC_GCR |= ADC_START_EN;								//ADC转换开始
}
	
	
/************************************************************************
 * function   : adc_intr_enable
 * Description: adc_intr_enable
 * ADC中断使能
 * input : uint8_t adc_intr ADC中断使能
 *		   void (*pfunc)() 中断回调函数
 * return: none
 ************************************************************************/
void adc_intr_enable(uint32_t adc_intr,void (*pfunc)())
{
	NVIC_ClearPendingIRQ(ADC_IRQn);
	NVIC_EnableIRQ(ADC_IRQn);
	
	REG_ADC_ICR = 0x30F;										//清除所有中断
	REG_ADC_IER |= adc_intr;

	adcfunc = pfunc;
}
