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
#include  "adc.h"
#include  "config.h"
#include  "uart0.h"

volatile uint16_t conver_data1 = 0;
volatile uint16_t conver_data3 = 0;
volatile uint16_t adc_converte_val[40] = {0};
volatile uint8_t adc_rx_flag = 0;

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

/************************************************************************
 * function   : adc_test
 * Description: adc modes test
 * input : none
 * return: none
 ************************************************************************/
void adc_test(void)
{
	printfS("UM321x run at %dHz\n\r", SystemCoreClock);	
	adc_gpio_config();						//配置ADC通道
	adc_single_mode_one_channel();    		//ADC单通道单次转换
//	adc_single_mode_multi_channels();	    //ADC双通道单次转换
//	adc_continuous_mode();				   //ADC连续转换
	
	adc_intr_enable(ADC_IT_RX_FIFO_EN,adc_receive_fifo_data);		//ADC中断使能
	
	adc_convert_start();		//ADC转换开始
}


/************************************************************************
 * function   : adc_receive_fifo_data
 * Description: (use in rx_fifo mode)receive the adc converted 
 * data from rx_fifo(RXREG register), clear interrupt
 * input : none
 * return: none
 ************************************************************************/
void adc_receive_fifo_data(void)
{
	
	adc_converte_val[adc_rx_flag] = (uint16_t)(REG_ADC_RXREG & 0xFFF);			//低12位为ADC的转换数据
	
	printfS("ADC转换结果: %d\n",adc_converte_val[adc_rx_flag]);

	adc_rx_flag++;
	REG_ADC_ICR |= ADC_IT_RX_FIFO_CLR;				//清除中断
	if(adc_rx_flag==30)
	{
		REG_ADC_GCR &= ~ADC_EN;		//禁用ADC
		REG_ADC_GCR |= ADC_RST;
		REG_ADC_GCR |= ADC_PD_ON;
	}
}

/************************************************************************
 * function   : adc_receive_data
 * Description: (use in no rx_fifo mode)receive the adc converted 
 * data from data registers, clear interrupt, stop conversion
 * input : none
 * return: none
 ************************************************************************/
void adc_receive_data(void)
{
	
	/*接收到中断后，读取转换结果*/
	//if(REG_ADC1_DR & ADC_DATA_VALID)							//CH1有有效数据，这个是轮询操作用的，中断不用
	uint32_t temp = 0;
	temp = REG_ADC_GCR & 0xFF0000;
	if(temp & ADC_CH1_EN)
	{
		conver_data1 = REG_ADC1_DR & ADC_CHx_DATA;				//保存转换数据，读取数据寄存器后valid位和data自动清零（ADC_RCLR_EN时）
		REG_ADC_ICR |= ADC_IT_CH0_CLR;							//清除中断
	}
	
	if(temp & ADC_CH3_EN)
	{
		conver_data3 = REG_ADC3_DR & ADC_CHx_DATA;				//保存转换数据，读取数据寄存器后valid位和data自动清零（ADC_RCLR_EN时）
		REG_ADC_ICR |= ADC_IT_CH3_CLR;							//清除中断
	}
	if(!(REG_ADC_GCR & ADC_SINGLE_MODE))
	REG_ADC_GCR &= ~(ADC_EN | ADC_START_EN);					//停止ADC转换
}

