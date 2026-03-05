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
#include  "dma.h"
#include  "uart1.h"

const uint8_t dma_m2p_value[8]={'0','1','2','3','4','5','6','7'};
uint8_t   send_bytes[32]={1,2,3,4,5,6,7,8};
volatile uint8_t rx_flag = 0;

/************************************************************************
 * function   : uart0_rec_pro
 * Description: uart0_rec_pro 串口接收处理回调函数
 * input : none
 * return: none
 ************************************************************************/
void uart1_rec_pro(void)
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
void uart1_send_pro(void)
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
	uart1_init(UART1_BAUD_RATE,uart1_rec_pro,uart1_send_pro);
}

/************************************************************************
 * function   : uart1_rx_tx_test
 * Description: uart1实例及uart1_dma实例
 * 
 * input : void
 * return: void
 ************************************************************************/
void uart1_rx_tx_test(void)
{
	printfS("UM321x run at %dHz\n", SystemCoreClock);
	uart1_test();	                                    //串口助手收发测试，不使用DMA传输
 //   uart1_dma_test();  									//串口1 DMA测试
}


/************************************************************************
 * function   : uart1_dma_test
 * Description: uart1_dma_test
 * uart1 dma module
 * input : menmory to uart1_tx
 * return: none
 ************************************************************************/
void uart1_dma_test(void)
{   
	uart1_m2p_dma();        								    //UART1 DMA内存到外设模式
	dma_init();                                                 //DMA使能
	dma_transfer(0,(uint32_t)&REG_UART1_THR,(uint32_t)send_bytes,8);
	while(1)
	{
	 ;
	}
}

/************************************************************************
 * function   : uart1_sr_test
 * Description:uart1_sr_test
 * uart1 rx&tx test
 * input : rx_flag
 * return: none
 ************************************************************************/
void uart1_sr_test(void)
{
	printfS("start test uart1! \n");
	printfS("waiting for output data.....! \n");
	while(1)
	{		
		if(rx_flag)
		{
			memcpy(rcv_buff, (uint8_t *)uart_rx_buf, rx_count); //串口收发测试
			memcpy(send_buff, rcv_buff, rx_count);			
			delay_ms(50);
			uart1_send_bytes((uint8_t *)send_buff, rx_count);			
			rx_count = 0;
			rx_flag = 0;
		}
		delay_ms(50); 
	}    
}

#ifdef uart1_cts_mode
void uart1_useCTS(void)                
{
    printfS("uart1 CTS test start! \n");	
	REG_UART1_MCR |= (1<<5);     	        //CTS/RTS自动流控制使能
	REG_UART1_FCR = 0xc1;  			        //接收FIFO 1帧数据非空中断，发送FIFO空中断,使能FIFO
    while(1)
    {
		outbyte(0x55);
		delay_ms(500);
    } 
}
#endif


#ifdef uart1_rts_mode
void uart1_useRTS(void)
{
    printfS("Uart1 RTS test start! \n");
	REG_UART1_MCR |= (1<<5);                 //CTS/RTS自动流控制使能
	REG_UART1_MCR |= (1<<1);                 //RTS请求输出有效
	REG_UART1_FCR = 0xc1;  		             //接收FIFO 14帧数据非空中断，发送FIFO空中断,使能FIFO
}
#endif

/************************************************************************
 * function   : uart1_test
 * Description:uart1_test
 * uart1 recive and sending test
 * input : none
 * return: none
 ************************************************************************/
void uart1_test(void)
{
	uart1_sr_test();                  		//串口收发测试
//	uart1_useCTS();                   		//CTS测试
//	uart1_useRTS();                   		//RTS测试
	
}		
/************************************************************************
 * function   : uart1_m2p_dma
 * Description:uat1_dma_m2p
 * uart1的dma内存到外设
 * input : menmory tx
 * return: none
 ************************************************************************/
void uart1_m2p_dma(void)
{
	uint16_t i;
		for( i=0;i<sendbuffer_size;i++)
	{
		 send_bytes[i]=dma_m2p_value[i];             //dma 使用m2p模式，赋给数组不同的值   
    }
}
