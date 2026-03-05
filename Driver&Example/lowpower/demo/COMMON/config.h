/***********************************************************************
 * Copyright (c)  2017 - 2020, Unicmicro Co.,Ltd .
 * All rights reserved.
 * Filename    : config.h
 * Description : config header file
 * Author(s)   : Dan
 * version     : V1.0
 * Modify date : 2019-04-10
 ***********************************************************************/

#ifndef __CONFIG_H__
#define __CONFIG_H__

#include  <stdio.h>			//printf .....
#include  <string.h>

#define DEBUG    //printf调试接口使能
 
#ifdef DEBUG
#define printfS     printf
#define printfB8    printf_buff_byte
#define printfB32   printf_buff_word	 
#else
#define	printfS(format, ...)	     ((void)0)
#define	printfB8(buff, byte_len)	 ((void)0)
#define	printfB32(buff, word_len)	 ((void)0)
#endif

/*--------------- 时钟设置 ----------------------- */
#define FCLK          32000000      //目标时钟

/*--------------- uart设置 ----------------------- */
//通信格式采用：8位数据位，1位停止位，无校验位

#define UART0_BAUD_RATE	115200
#define LPUART_BAUD_RATE	9600
//#define UART0_Tx_INT_MODE   // Tx采用中断方式  （程序中Rx始终采用中断方式）
#endif
