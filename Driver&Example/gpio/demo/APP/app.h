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
/************************************************************************
 * function   : gpio_out_test
 * Description: gpio_out_test
 * GPIO输出模式测试
 * input : uint8_t port: gpio port    
 *		   uint8_t pin : gpio pin
 * return: none
 ************************************************************************/
void gpioa_out_test(void);

/************************************************************************
 * function   : gpio_in_test
 * Description: gpio_in_test
 * GPIO输入测试
 * input : uint8_t port: gpio port    
 *		   uint8_t pin : gpio pin
 * return: none
 ************************************************************************/
void gpioa_in_test(void);


/************************************************************************
 * function   : gpio_test
 * Description: gpio_test
 * input : none
 * return: none
 ************************************************************************/
void gpio_test(void);



#endif



