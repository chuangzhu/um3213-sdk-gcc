/***********************************************************************
 * Copyright (c)  2017 - 2020, Unicmicro Co.,Ltd .
 * All rights reserved.
 * Filename    : uart1.c
 * Description : uart driver source file
 * Author(s)   : Dan
 * version     : V1.0
 * Modify date : 2019-06-11
 ***********************************************************************/
#include  "uart1.h"

volatile uint8_t tx_flag = 0;

volatile uint8_t uart_rx_buf[32];
volatile uint16_t rx_count = 0;

void (*uart1func[2])(void) = { 0 };
/************************************************************************
 * function   : UART1_IRQHandler
 * Description: UART1_IRQHandler
 * input : none
 * return: none
 ************************************************************************/
void UART1_IRQHandler(void)
{
	uint32_t temp;
	temp = REG_UART1_IIR;
	if(temp & 0x04)       // Rx int 
	{
	    while((REG_UART1_IIR & 0x04)== 0x04)
		{		
			uart_rx_buf[rx_count] = REG_UART1_RBR;
	        if(uart1func[0]!= NULL)
			{
				((void(*)())(uart1func[0]))();  					//uart1的接收处理回调函数
			}		
		}
	}
	else if(temp & 0x02)  // Tx int 发送中断
	{
		if(uart1func[1]!= NULL)
		{
			((void(*)())(uart1func[1]))();  						//uart1的发送处理回调函数
		}	
	}
}
/************************************************************************
 * function   : uart1_init
 * Description: uart1 initial for  baud_rate
 * input : 
 *         uint32_t baud_rate: Series rate
 * return: none
 ************************************************************************/
void uart1_init(uint32_t baud_rate,void (*pfunc_rec)(), void (*pfunc_send)())
{	
    uint32_t uart_clk_hz;
	uart_clk_hz = PCLK;

	uart1func[0]= pfunc_rec;
	uart1func[1]= pfunc_send;
	REG_SCU_PERICLKEN |= (1<<10);							//开UART1时钟使能	
	REG_SCU_PERIRESET |= (1<<10);							//UART1正常工作
	REG_SCU_IOCTRLPROTECT = 0xA5A55A5A; 					//清除IO写保护
		
	REG_SCU_PCSEL |= (1<<12);								//PC3复用为UART1_TX  
	REG_SCU_PCSEL |= (1<<16);								//PC4复用为UART1_RX  
	
	#ifdef uart1_rts_mode
	REG_SCU_PCSEL|=(REG_SCU_PCSEL&(~(0x7<<24)))|(3<<24); 	//开启RTS模式
	#endif

	#ifdef uart1_cts_mode
	REG_SCU_PCSEL|=(REG_SCU_PCSEL&(~(0x7<<24)))|(3<<24);	//开启CTS模式
	#endif 
	
	REG_SCU_IOCTRLPROTECT = 0xffffffff; 					//开启IO写保护
	while((REG_SCU_IOCTRLPROTECT & 0x01) == 0x01)      		//读IO控制保护寄存器的写使能状态
	{
		REG_SCU_IOCTRLPROTECT = 0xffffffff; 				//开启IO写保护
	}
	tx_flag = 0;

	NVIC_ClearPendingIRQ(UART1_IRQn);
	NVIC_EnableIRQ(UART1_IRQn);
	REG_UART1_MCR = 0x00; 		
	REG_UART1_LCR = 0x80;
	uart1_set_baud_rate(uart_clk_hz, baud_rate);			//设置波特率
	REG_UART1_LCR = 0x03;									//1位停止位，8bits数据，无奇偶校验
	REG_UART1_FCR = 0x01;  									//接收FIFO 1帧数据非空中断，发送FIFO空中断,使能FIFO
#ifdef UART1_Tx_INT_MODE									//发送采用中断方式
	REG_UART1_IER= 0x03;									//开启接收FIFO非空中断，发送FIFO空中断,禁止THRE中断，禁止LINE中断
#else														//发送采用查询方式
	REG_UART1_IER = 0x01;									//开启接收FIFO非空中断
#endif	
}


/************************************************************************
 * function   : uart1_set_baud_rate
 * Description: uart1 set baud rate
 * input : 
 *         uint32_t clk_hz: cpu frequency
 *         uint32_t baud_rate: Series rate
 *计算波特率高、低位；
 *设置波特率寄存器
 * return: none
 ************************************************************************/
void uart1_set_baud_rate(uint32_t clk_hz, uint32_t baud_rate)
{																
	uint32_t integer,fraction;
	uint8_t MSbyte, LSbyte;	
	integer = (uint32_t)(clk_hz)/(uint32_t)(16*baud_rate);						//波特率整数部分
	fraction = (uint32_t)((clk_hz)%(baud_rate*16))/baud_rate;					//波特率小数部分
	MSbyte = integer>>8;
	LSbyte = integer;
	REG_UART1_DLH = MSbyte;
	REG_UART1_DLL = LSbyte;
	REG_UART1_DLF = fraction&0x0f;
}

/************************************************************************
 * function   : outbyte
 * Description: uart out byte
 * input : 
 *         char c: out byte
 * return: none
 ************************************************************************/
void outbyte(char c)
{
	REG_UART1_THR = c;     		 			//	1.输出一个字符
#ifdef UART1_Tx_INT_MODE		 			//中断方式
	while(!tx_flag);			
	tx_flag = 0;			
#else						     			//查询方式
	while((REG_UART1_LSR & 0x40) != 0x40);  //等待数据发送完成
#endif	
	
	
}

void outbytes(uint8_t *buff,uint32_t length)
{
											 //	1.多帧数据输出
	uint32_t i;
	for(i = 0; i < length; i++)
	{
		REG_UART1_THR = *buff++;
	}
#ifdef UART1_Tx_INT_MODE					//中断方式
	while(!tx_flag);
	tx_flag = 0;	
#else										//查询方式
	while((REG_UART1_LSR & 0x40) != 0x40);  //等待数据发送完成
	
#endif	
	
}

/************************************************************************
 * function   : uart1_send_bytes
 * Description: uart send bytes
 * input : 
 *         uint8_t* buff: out buffer
 *         uint32_t length: buffer length
 * return: none
 ************************************************************************/
void uart1_send_bytes(uint8_t *buff, uint32_t length)
{
	uint32_t i;
	for(i = 0; i < length; i++)
	{
		outbyte(*buff++);
	}
}

struct __FILE  //please select UART NO( UARTA or UARTB)
{
	int handle;
	/* Add whatever you need here */
};
FILE __stdout;
FILE __stdin;

//该函数指向UART
int fputc(int ch, FILE *f)
{
	// Place your implementation of fputc here 
	// e.g. write a character to the USART 
	outbyte(ch); //debug uart: UARTA or UARTB
	return ch;
}


