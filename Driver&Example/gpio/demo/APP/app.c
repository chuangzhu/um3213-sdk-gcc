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
#include  "gpio.h"
#include  "config.h"
#include  "uart0.h"
#include  "common.h"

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
 * function   : gpio_in
 * Description: gpio_in
 * input : none
 * return: none
 ************************************************************************/
 void gpio_in(void)
 {
	uint8_t iostate;
	
	 printfS("GPIO in test.\n\r");
	//GPIO 输入，PC4外接SW4按键，如果检测到SW4按下，为低电平，释放按键为高电平
	gpio_init(GPIOC,PIN4);						//PC4 时钟初始化，模块正常工作
	gpio_dir(GPIOC,PIN4,GPIO_DIR_IN);			//PC4 配置为输入 
	gpio_in_enable(GPIOC,PIN4,ENABLE);			//PC4 输入使能
	gpio_config_pu(GPIOC, PIN4, ENABLE);		//PC4 上拉
 
	while(1)
	{	
		iostate = gpio_getio(GPIOC, 4);	 	
		printfS("PC4 level is %d\n\r", iostate);
		delay_ms(300);
	} 
 }
 
 /************************************************************************
 * function   : gpio_output
 * Description: gpio_output
 * input : none
 * return: none
 ************************************************************************/
 void gpio_output(void)
 {
	
	printfS("GPIO out test.\n\r");
	 //GPIO输出控制灯,PC2配置为输出，低电平点亮灯
	gpio_init(GPIOC,PIN2);						//PC2 时钟初始化，模块正常工作
	gpio_dir(GPIOC,PIN2,GPIO_DIR_OUT);			//PC2 配置为输出
	gpio_config_od(GPIOC,PIN2,DISABLE);			//PC2 开漏输出禁止，默认推挽输出

	while(1)
	{
		gpio_setio(GPIOC,PIN2,HIGH);			//PC2 输出高电平
		delay_ms(1000);
		gpio_setio(GPIOC,PIN2,LOW);				//PC2 输出低电平
		delay_ms(1000);
	}
	 
	 
 }
  /************************************************************************
 * function   : gpio_output
 * Description: gpio_output
 * input : none
 * return: none
 ************************************************************************/
 void gpio_irq_test(void)
 {
	printfS("GPIO interrupt test.\n\r");
	 
	//GPIO 中断测试，PC4外接SW4按键，SW4按下时低电平触发中断，中断之后改变闪灯频率，来回切换闪灯频率
	gpio_init(GPIOC,PIN4);										//PC4 时钟初始化，模块正常工作
	gpio_dir(GPIOC,PIN4,GPIO_DIR_IN);							//PC4 配置为输入
	 
	gpio_in_enable(GPIOC,PIN4,ENABLE);							//PC4 输入使能
	gpio_config_pu(GPIOC, PIN4, ENABLE);						//PC4 上拉	
	
	gpio_set_is(GPIOC, PIN4, GPIO_IS_EDGE);						//边沿触发中断
	gpio_set_iev(GPIOC, PIN4, GPIO_IEV_FALLEDGEORLOWLEVEL);		//下降沿触发
	gpio_set_ibe(GPIOC, PIN4, GPIO_IBE_SINGLE);					//单边触发
	gpio_set_irq(GPIOC, PIN4, ENABLE);							//使能GPIO模块中断
	 
	NVIC_ClearPendingIRQ(GPIO_PC_IRQn);
	NVIC_EnableIRQ(GPIO_PC_IRQn);	 							//NVIC中断使能
	 
	 //GPIO输出控制灯,PC2配置为输出，低电平点亮灯
	gpio_init(GPIOC,PIN2);						//PC2 时钟初始化，模块正常工作
	gpio_dir(GPIOC,PIN2,GPIO_DIR_OUT);			//PC2 配置为输出
	gpio_config_od(GPIOC,PIN2,DISABLE);			//PC2 开漏输出禁止，默认推挽输出
	
	
	while(1)
	{
		if(gpioc_it_flag)							//慢闪
		{
			gpio_setio(GPIOC,PIN2,HIGH);			//PC2 输出高电平
			delay_ms(1000);
			gpio_setio(GPIOC,PIN2,LOW);				//PC2 输出低电平
			delay_ms(1000);
		}
		else										//快闪
		{
			gpio_setio(GPIOC,PIN2,HIGH);			//PC2 输出高电平
			delay_ms(100);
			gpio_setio(GPIOC,PIN2,LOW);				//PC2 输出低电平
			delay_ms(100);
		}
	}


 }
/************************************************************************
 * function   : gpio_test
 * Description: gpio_test
 * input : none
 * return: none
 ************************************************************************/
void gpio_test(void)
{   

	printfS("UM321x run at %dHz\n\r", SystemCoreClock);
	
//	gpio_in();
//	gpio_output();
	gpio_irq_test();
}


