/***********************************************************************
 * Copyright (c)  2017 - 2020, Unicmicro Co.,Ltd .
 * All rights reserved.
 * Filename    : main.c
 * Description : main source file
 * Author(s)   : Dan
 * version     : V1.0
 * Modify date : 2019-02-21
 ***********************************************************************/
#include  "system_um321x.h"
#include  "app.h"
#include  "GDEH0213Z98.h"
#include  "uart0.h"
#include  "common.h"
/***********************************************************************
 * function: main frame
 * input£º (none)   
 * output£º(none)                 
 * return£º(none)
 ***********************************************************************/
int main(void)  
{  	
	
	SystemInit(); 
	
	delay_init(SystemCoreClock);
	
	uart_init();
	
	epd_setup();

	//gpio_test();
	
	while(1) 
	{
		epd_loop();
	}
}




