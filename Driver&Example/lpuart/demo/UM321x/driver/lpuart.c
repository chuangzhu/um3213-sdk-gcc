/***********************************************************************
 * Copyright (c)  2017 - 2020, Unicmicro Co.,Ltd .
 * All rights reserved.
 * Filename    : lpuart.c
 * Description : lpuart driver source file
 * Author(s)   : Dan
 * version     : V1.0
 * Modify date : 2019-04-11
 ***********************************************************************/
#include  "lpuart.h"


volatile uint8_t lputx_flag = 0;

volatile uint8_t lpuart_rx_buf[32];
volatile uint16_t rx_count = 0;

void (*lpuartfunc[2])(void) = { 0 };
/************************************************************************
 * function   : LPUART_IRQHandler
 * Description: lpuart interrupt handling
 * input : none
 * return: none
 ************************************************************************/
void LPUART_IRQHandler(void)
{
	uint32_t temp;
	
	temp = REG_LPUART_LPUIF;
	if((temp & 0x01) == 0x01)      									// 接收完成中断		
	{
		while((REG_LPUART_LPUIF & 0x01)== 0x01)   
		{
			lpuart_rx_buf[rx_count] = REG_LPUART_LPURXD;
			
			if(lpuartfunc[0]!= NULL)
			{
				((void(*)())(lpuartfunc[0]))();  					//lpuart的接收处理回调函数
			}	

			REG_LPUART_LPUIF |= (1<<0);								//清除接收完成中断标志位		
		}	

	}
	else if((temp & 0x08)== 0x08)  									//发送完成中断
	{

		if(lpuartfunc[1]!= NULL)
		{
			((void(*)())(lpuartfunc[1]))();  						//lpuart的发送处理回调函数
		}	
		REG_LPUART_LPUIF |= (1<<3);									//清除发送完成中断标志位
		
	}
	else if((temp & 0x02) == 0x02)  								// 下降沿中断
	{
		REG_LPUART_LPUIF |= (1<<1);									//清除下降沿中断标志位

	}
	else
	{
		REG_LPUART_LPUIF = 0x0F; 									//清除中断状态
		REG_LPUART_LPUSTA = 0x3D;									//清除状态标志寄存器
	}
	
}



/************************************************************************
 * function   : lpuart_set_baud_rate
 * Description: lpuart_set_baud_rate
 * input : 
 *         uint32_t baud_rate: Series rate
 * return: none
 ************************************************************************/
void lpuart_set_baud_rate(uint32_t baud_rate)
{
	switch(baud_rate)
	{
		case 300: 
					REG_LPUART_LPUBAUD = 0x05;
					REG_LPUART_MODU = 0x842;
					break;
		case 600: 
					REG_LPUART_LPUBAUD = 0x04;
					REG_LPUART_MODU = 0x6D6;
					break;		   
		case 1200: 
					REG_LPUART_LPUBAUD = 0x03;
					REG_LPUART_MODU = 0x412;
					break;
		case 2400: 
					REG_LPUART_LPUBAUD = 0x02;
					REG_LPUART_MODU = 0x6DB;
					break;
		case 4800: 
					REG_LPUART_LPUBAUD = 0x01;
					REG_LPUART_MODU = 0xEFB;
					break;
		case 9600: 
					REG_LPUART_LPUBAUD = 0x00;
					REG_LPUART_MODU = 0x952;
					break;
		default:
			        break;
	}

}

/************************************************************************
 * function   : lpuart_init
 * Description: lpuart initial for baud_rate
 * input : 
 *         uint32_t baud_rate: Series rate
 * 		   *pfunc_rec)(): 接收处理回调函数
 *		   *pfunc_send)()：发送接收处理回调函数
 * return: none
 ************************************************************************/
void lpuart_init(uint32_t baud_rate, void (*pfunc_rec)(), void (*pfunc_send)())
{	
	lputx_flag = 0;

	
	lpuartfunc[0] = pfunc_rec;
	lpuartfunc[1] = pfunc_send;
	
	REG_SCU_PERICLKEN |= (1<<1);									//开LPUART时钟使能
	REG_SCU_PERIRESET |= (1<<1);									//LPUART正常工作	

	REG_SCU_IOCTRLPROTECT = 0xA5A55A5A; //清除IO写保护

	
	REG_SCU_PDSEL = (REG_SCU_PDSEL&(~(7<<12)))|(1<<12);				//PD3复用为LPUART_RX
	REG_SCU_PDSEL = (REG_SCU_PDSEL&(~(7<<16)))|(1<<16);				//PD4复用为LPUART_TX
	
	
	REG_SCU_IOCTRLPROTECT = 0xffffffff; 							//开启IO写保护

	lpuart_set_baud_rate(baud_rate);

#ifdef LPUART_Tx_INT_MODE											//发送采用中断方式
	REG_LPUART_LPUCON = 0x805;										//发送完成中断使能，数据帧无奇偶校验，1bit停止位长度，8bit数据长度，接收中断使能，1byte数据接收完成触发中断	
#else																//发送采用查询方式
	REG_LPUART_LPUCON = 0x05;										//数据帧无奇偶校验，1bit停止位长度，8bit数据长度，接收中断使能，1byte数据接收完成触发中断	
#endif	
	
	REG_LPUART_LPUEN = 0x03;										//发送使能，接收使能
	while((REG_LPUART_LPUEN & 0x03) != 0x03); 						//等待设置成功
	
	REG_LPUART_LPUSTA = 0x3D;										//清除状态标志寄存器
	REG_LPUART_LPUIF = 0x0F;										//清除中断标志
		
	NVIC_ClearPendingIRQ(LPUART_IRQn);
	NVIC_EnableIRQ(LPUART_IRQn);

}

/************************************************************************
 * function   : outbyte
 * Description: uart out byte
 * input : 
 *         char c: out byte
 * return: none
 ************************************************************************/
void lpuart_send_byte(char c)
{
//	1.输出一个字符
	
	REG_LPUART_LPUTXD = c;
#ifdef LPUART_Tx_INT_MODE								//中断方式
	while(!lputx_flag);
	lputx_flag = 0;
#else													//查询方式
	while((REG_LPUART_LPUSTA & 0xC0) != 0xC0);  		//等待数据发送完成,查询发送完成标志为1，且发送buffer为空
	REG_LPUART_LPUIF = 0x0C;							//清除发送完成中断标志和发送buffer空中断标志
#endif	
}

/************************************************************************
 * function   : lpuart_send_bytes
 * Description: lpuart_send_bytes
 * input : 
 *         uint8_t* buff: out buffer
 *         uint32_t length: buffer length
 * return: none
 ************************************************************************/
void lpuart_send_bytes(uint8_t *buff, uint32_t length)
{
	uint32_t i;

	for(i = 0; i < length; i++)
	{
		lpuart_send_byte(*buff++);
	}
}


//该函数指向LPUART
int fputc(int ch, FILE *f)
{
	// Place your implementation of fputc here 
	lpuart_send_byte(ch); 
	return ch;
}
