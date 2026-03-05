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
	//GPIO 输入，PA4外接SW4按键，如果检测到SW4按下，为低电平，释放按键为高电平
	gpio_init(GPIOA,PIN4);						//PA4 时钟初始化，模块正常工作
	gpio_dir(GPIOA,PIN4,GPIO_DIR_IN);			//PA4 配置为输入 
	gpio_in_enable(GPIOA,PIN4,ENABLE);			//PA4 输入使能
	gpio_config_pu(GPIOA, PIN4, ENABLE);		//PA4 上拉
 
	while(1)
	{	
		iostate = gpio_getio(GPIOA, 4);	 	
		printfS("PA4 level is %d\n\r", iostate);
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
	 //GPIO输出控制RGB三色灯,PC1,PC2,PD6配置为输出，低电平点亮灯
	gpio_init(GPIOD,PIN6);						//PD6 时钟初始化，模块正常工作
	gpio_dir(GPIOD,PIN6,GPIO_DIR_OUT);			//PD6 配置为输出
	gpio_config_od(GPIOD,PIN6,DISABLE);			//PD6 开漏输出禁止，默认推挽输出

	gpio_init(GPIOC,PIN1);						//PC1 时钟初始化，模块正常工作
	gpio_dir(GPIOC,PIN1,GPIO_DIR_OUT);			//PC1 配置为输出 
	gpio_config_od(GPIOC,PIN1,DISABLE);			//PC1 开漏输出禁止，默认推挽输出

	gpio_init(GPIOC,PIN2);						//PC2 时钟初始化，模块正常工作
	gpio_dir(GPIOC,PIN2,GPIO_DIR_OUT);			//PC2 配置为输出
	gpio_config_od(GPIOC,PIN2,DISABLE);			//PC2 开漏输出禁止，默认推挽输出

	//3种颜色循环点亮
	while(1)
	{
		//红色
		gpio_setio(GPIOD,PIN6,HIGH);			//PD6 输出高电平
		gpio_setio(GPIOC,PIN1,LOW);				//PC1 输出低电平
		gpio_setio(GPIOC,PIN2,HIGH);			//PC2 输出高电平
		delay_ms(1000);
		//绿色
		gpio_setio(GPIOD,PIN6,HIGH);			//PD6 输出高电平
		gpio_setio(GPIOC,PIN1,HIGH);			//PC1 输出高电平
		gpio_setio(GPIOC,PIN2,LOW);				//PC2 输出低电平
		delay_ms(1000);
		//蓝色
		gpio_setio(GPIOD,PIN6,LOW);				//PD6 输出低电平
		gpio_setio(GPIOC,PIN1,HIGH);			//PC1 输出高电平
		gpio_setio(GPIOC,PIN2,HIGH);			//PC2 输出高电平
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
	 
	//GPIO 中断测试，PA4外接SW4按键，SW4按下时低电平触发中断，中断之后改变闪灯频率，来回切换闪灯频率
	gpio_init(GPIOA,PIN4);										//PA4 时钟初始化，模块正常工作
	gpio_dir(GPIOA,PIN4,GPIO_DIR_IN);							//PA4 配置为输入
	 
	gpio_in_enable(GPIOA,PIN4,ENABLE);							//PA4 输入使能
	gpio_config_pu(GPIOA, PIN4, ENABLE);						//PA4 上拉	
	
	gpio_set_is(GPIOA, PIN4, GPIO_IS_EDGE);						//边沿触发中断
	gpio_set_iev(GPIOA, PIN4, GPIO_IEV_FALLEDGEORLOWLEVEL);		//下降沿触发
	gpio_set_ibe(GPIOA, PIN4, GPIO_IBE_SINGLE);					//单边触发
	gpio_set_irq(GPIOA, PIN4, ENABLE);							//使能GPIO模块中断
	 
	NVIC_ClearPendingIRQ(GPIO_PA_IRQn);
	NVIC_EnableIRQ(GPIO_PA_IRQn);	 							//NVIC中断使能
	 
	//GPIO输出控制RGB三色灯,PC1,PC2,PD6配置为输出，低电平点亮灯
	gpio_init(GPIOD,PIN6);						//PD6 时钟初始化，模块正常工作
	gpio_dir(GPIOD,PIN6,GPIO_DIR_OUT);			//PD6 配置为输出
	gpio_config_od(GPIOD,PIN6,DISABLE);			//PD6 开漏输出禁止，默认推挽输出

	gpio_init(GPIOC,PIN1);						//PC1 时钟初始化，模块正常工作
	gpio_dir(GPIOC,PIN1,GPIO_DIR_OUT);			//PC1 配置为输出 
	gpio_config_od(GPIOC,PIN1,DISABLE);			//PC1 开漏输出禁止，默认推挽输出

	gpio_init(GPIOC,PIN2);						//PC2 时钟初始化，模块正常工作
	gpio_dir(GPIOC,PIN2,GPIO_DIR_OUT);			//PC2 配置为输出
	gpio_config_od(GPIOC,PIN2,DISABLE);			//PC2 开漏输出禁止，默认推挽输出
	
	
	while(1)
	{
		if(gpioa_it_flag)							//慢闪
		{
			//红色
			gpio_setio(GPIOD,PIN6,HIGH);			//PD6 输出高电平
			gpio_setio(GPIOC,PIN1,LOW);				//PC1 输出低电平
			gpio_setio(GPIOC,PIN2,HIGH);			//PC2 输出高电平
			delay_ms(500);
			//绿色
			gpio_setio(GPIOD,PIN6,HIGH);			//PD6 输出高电平
			gpio_setio(GPIOC,PIN1,HIGH);			//PC1 输出高电平
			gpio_setio(GPIOC,PIN2,LOW);				//PC2 输出低电平
			delay_ms(500);
			//蓝色
			gpio_setio(GPIOD,PIN6,LOW);				//PD6 输出低电平
			gpio_setio(GPIOC,PIN1,HIGH);			//PC1 输出高电平
			gpio_setio(GPIOC,PIN2,HIGH);			//PC2 输出高电平
			delay_ms(500);
		}
		else										//快闪
		{
			//红色
			gpio_setio(GPIOD,PIN6,HIGH);			//PD6 输出高电平
			gpio_setio(GPIOC,PIN1,LOW);				//PC1 输出低电平
			gpio_setio(GPIOC,PIN2,HIGH);			//PC2 输出高电平
			delay_ms(100);
			//绿色
			gpio_setio(GPIOD,PIN6,HIGH);			//PD6 输出高电平
			gpio_setio(GPIOC,PIN1,HIGH);			//PC1 输出高电平
			gpio_setio(GPIOC,PIN2,LOW);				//PC2 输出低电平
			delay_ms(100);
			//蓝色
			gpio_setio(GPIOD,PIN6,LOW);				//PD6 输出低电平
			gpio_setio(GPIOC,PIN1,HIGH);			//PC1 输出高电平
			gpio_setio(GPIOC,PIN2,HIGH);			//PC2 输出高电平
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
	gpio_output();
//	gpio_irq_test();
}


