/***********************************************************************
 * Copyright (c)  2017 - 2020, Unicmicro Co.,Ltd .
 * All rights reserved.
 * Filename    : uart.c
 * Description : uart driver source file
 * Author(s)   : Dan
 * version     : V1.0
 * Modify date : 2019-04-10
 ***********************************************************************/
#include  "uart0.h"

volatile uint8_t tx_flag = 0;

volatile uint8_t uart0_rx_buf[32];
volatile uint8_t rx_count = 0;

void (*uart0func[2])(void) = { 0 };

/************************************************************************
 * function   : UART_IRQHandler
 * Description: uart interrupt handling
 * input : none
 * return: none
 ************************************************************************/
void UART0_IRQHandler(void)
{
	uint8_t temp;

	temp = REG_UART0_ISR;
		
	if(temp & 0x20)       // Rx int 
	{
		while((REG_UART0_ISR & 0x20)== 0x20)
		{
			uart0_rx_buf[rx_count] = REG_UART0_RDR;
			if(uart0func[0]!= NULL)
			{
				((void(*)())(uart0func[0]))();  					//uart0的接收处理回调函数
			}	
		}
		REG_UART0_ISR &= ~(1<<5);	//清除FIFO_NE非空标志位
	}
	else if(temp & 0x02)  // Tx int 发送中断
	{
		if(uart0func[1]!= NULL)
		{
			((void(*)())(uart0func[1]))();  						//uart0的发送处理回调函数
		}	
		REG_UART0_ISR &= ~(1<<1);	//清除发送完成标志位
	}
	else
	{
		REG_UART0_ISR = 0x00; //  清除中断状态
	}
	
}

/************************************************************************
 * function   : uart_init
 * Description: uart initial for  baud_rate
 * input : 
 *         uint32_t baud_rate: Series rate
 * 		   *pfunc_rec)(): 接收处理回调函数
 *		   *pfunc_send)()：发送接收处理回调函数
 * return: none
 ************************************************************************/
void uart0_init(uint32_t baud_rate,void (*pfunc_rec)(), void (*pfunc_send)())
{
	uint32_t uart_clk_hz;
	uart_clk_hz = PCLK;	
	
	uart0func[0] = pfunc_rec;
	uart0func[1] = pfunc_send;
	
	REG_SCU_PERICLKEN |= (1<<0);		//开UART时钟使能	
	REG_SCU_PERIRESET |= (1<<0);		//UART正常工作
	
	REG_SCU_IOCTRLPROTECT = 0xA5A55A5A; //清除IO写保护
	
	REG_SCU_PASEL = (REG_SCU_PASEL&(~(7<<4)))|(1<<4);		//PA1复用为UART0_RX
	REG_SCU_PDSEL = (REG_SCU_PDSEL&(~(7<<20)))|(1<<20);		//PD5复用为UART0_TX	
	
	REG_SCU_IOCTRLPROTECT = 0xffffffff; //开启IO写保护
	while((REG_SCU_IOCTRLPROTECT & 0x01) == 0x01)      //读IO控制保护寄存器的写使能状态
	{	
		REG_SCU_IOCTRLPROTECT = 0xffffffff; //开启IO写保护
	}

	NVIC_ClearPendingIRQ(UART0_IRQn);
	NVIC_EnableIRQ(UART0_IRQn);

	tx_flag = 0;
	
	REG_UART0_ISR = 0x00; 		//中断状态清除
	
#ifdef UART0_Tx_INT_MODE			//发送采用中断方式
	REG_UART0_IER = 0x22;        //接收FIFO非空中断使能，发送完成中断使能,enable Rx/Tx_INT,disable else int
#else							//发送采用查询方式
	REG_UART0_IER = 0x20;        //接收FIFO非空中断使能，发送完成中断不使能,enable Rx_INT,disable Tx_INT and else int	
#endif	

	REG_UART0_CR = 0x04; 		//清除接收FIFO中数据和指针
	REG_UART0_CR = 0x00;
	
	REG_UART0_CR = 0x0a; 		//无奇偶校验,发送数据使能
	
	uart0_set_baud_rate(uart_clk_hz, baud_rate);		//设置波特率
	
}

/************************************************************************
 * function   : uart_set_baud_rate
 * Description: uart set baud rate
 * input : 
 *         uint32_t clk_hz: cpu frequency
 *         uint32_t baud_rate: Series rate
 * return: none
 ************************************************************************/
void uart0_set_baud_rate(uint32_t clk_hz, uint32_t baud_rate)
{
//1.计算波特率高、低位；
//2.设置波特率寄存器
	
	uint16_t temp;
	uint8_t MSbyte, LSbyte;

	temp = clk_hz / baud_rate;

	MSbyte = temp>>8;
	LSbyte = temp;
	
	REG_UART0_BRPH = MSbyte;
	REG_UART0_BRPL = LSbyte;
}


/************************************************************************
 * function   : outbyte
 * Description: uart out byte
 * input : 
 *         char c: out byte
 * return: none
 ************************************************************************/

void uart0_send_byte(uint8_t c)	
{
//	1.输出一个字符
	uint16_t timeout;
	timeout = 65535;
	
	REG_UART0_TDR = c;
	
#ifdef UART0_Tx_INT_MODE		//中断方式
	while(!tx_flag);
	tx_flag = 0;
#else						//查询方式
	while((REG_UART0_ISR & 0x02) != 0x02) //等待数据发送完成
	{
		if((timeout--)==0)   //超时等待退出
		{
			break;
		}
	}
	REG_UART0_ISR &= ~(1<<1);			   //清除发送完成标志位
#endif	
}

/************************************************************************
 * function   : uart_send_bytes
 * Description: uart send bytes
 * input : 
 *         uint8_t* buff: out buffer
 *         uint32_t length: buffer length
 * return: none
 ************************************************************************/
void uart0_send_bytes(uint8_t *buff, uint32_t length)
{
	uint32_t i;

	for(i = 0; i < length; i++)
	{
		uart0_send_byte(*buff++);
	}
}




//该函数指向UART

#ifdef __GNUC__
int _write(int file, char *buf, int len)
{
	uart0_send_bytes(buf, len);
	return len;
}
#include <sys/stat.h>
int _close(int file) { return -1; }
int _fstat(int file, struct stat *st) { st->st_mode = S_IFCHR; return 0; }
int _isatty(int file) { return 1; }
int _lseek(int file, int ptr, int dir) { return 0; }
int _read(int file, char *ptr, int len) { return 0; }
#else
int fputc(int ch, FILE *f)
{
	// Place your implementation of fputc here 
	// e.g. write a character to the USART 
	uart0_send_byte(ch); 
	return ch;
}
#endif
