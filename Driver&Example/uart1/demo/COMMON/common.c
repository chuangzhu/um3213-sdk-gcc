/***********************************************************************
 * Copyright (c)  2017 - 2020, Unicmicro Co.,Ltd .
 * All rights reserved.
 * Filename    : common.c
 * Description : conmmon source file
 * Author(s)   : Dan
 * version     : V1.0
 * Modify date : 2019-02-21
 ***********************************************************************/
#include  "common.h"
#include  "systick.h"
#include  "config.h"

uint32_t g_data_buf[512];

static uint32_t fac_us;                  /* 每个 us 的计数因子 */

#ifdef DEBUG
/************************************************************************
 * function   : printf_buff_byte
 * Description: printf data block by byte
 * input :
 *         uint8_t* buff: buff
 *         uint32_t length: byte length
 * return: none
 ************************************************************************/
void printf_buff_byte(uint8_t* buff, uint32_t length)
{
	uint32_t i;
	for(i=0; i<length; i++)
	{
		printf("%.2x ",buff[i]);	
	}
	printf("\n");
}

/************************************************************************
 * function   : printf_buff_word
 * Description: printf data block by word
 * input :
 *         uint32_t* buff: buff
 *         uint32_t length: word length
 * return: none
 ************************************************************************/
void printf_buff_word(uint32_t* buff, uint32_t length)
{
	uint32_t i;

	for(i=0; i<length; i++)
	{
		printf("%.8x ",buff[i]);	
	}
	printf("\n");
}

#endif

/************************************************************************
 * function     : systick_delay_init
 * Description  : systick_delay_init
 * input        : none
 * return       : none
 ************************************************************************/
void systick_delay_init(uint32_t system_clk_hz)
{
	fac_us = ((uint32_t)system_clk_hz)/(1000000);    /*每us所需systick时钟个数*/
 
	if(fac_us == 0)			//如果系统时钟为低频时钟时特殊处理
	{
		fac_us = 1;
	}
	
	systick_init();
}

/***********************************************************************************************************
 * Function		: systick_delay_us
 * Description	: systick_delay_us
 * Input		: us
 * Output		: none
 * Return		: none
 ***********************************************************************************************************/
void systick_delay_us(uint32_t us)
{
	uint32_t load_count;			//装载值（也即溢出一次的计数值）
	uint32_t pre_count;				//首次记录值
	uint8_t cnt;					//发生溢出次数
	uint32_t target_us = 0;			//定时目标计数值
		
	if(us<8)						/* 去掉误差7us */
	{
		us = 8;
	}
	us -= 7;
	
	load_count = systick_get_load();														//获取装载值	

	while(us >0 )
	{	
		cnt = 0;
		
		if(us > 1000)																		//大于1000us，误差处理
		{
			target_us = 1000 * fac_us;
			us -= 1000;
		}
		else
		{
			target_us = us * fac_us;
			us -= us;
		}
		
		pre_count = systick_get_count();													//首次开始记录计数当前值
			
		while((cnt*load_count + pre_count - systick_get_count()) < target_us )				//计数差值=（溢出次数*装载值+首次记录值-当前计数值），当计数差值达到目标计数值后，定时时间到
		{
			if(((REG_SYSTICK_CSR & (1<<16))>>16) != 0)
			{
				cnt++;	
			}
		}
	}
}
/*******************************************************************
* Function		: systick_delay_ms
* Description	: 延时nms 
* Input			: ms:0~65535
* Output		: none
* Return		: none
********************************************************************/
void systick_delay_ms(uint32_t ms)
{	 	 
	while(ms--)
	{
		systick_delay_us(1000);
	}
}

/************************************************************************
 * function   : systick_delay_sec
 * Description: 秒级延时
 * input      : float sec   延时 x s
 * return     : none
 ************************************************************************/
void systick_delay_sec(float sec)
{
    sec *= 1000;
    systick_delay_ms(sec);
}


/*******************************************************************
* Function		: delay_init
* Description	: 初始化延迟函数 SYSTICK的时钟固定为系统时钟
* Input			: system_clk_hz:系统时钟频率
* Output		: none
* Return		: none
********************************************************************/						    
void delay_init(uint32_t system_clk_hz)	
{		
	systick_delay_init(system_clk_hz);
}	

/*******************************************************************
* Function		: delay_us
* Description	: delay n us
* Input			: n us
* Output		: none
* Return		: none
********************************************************************/
void delay_us(uint32_t nus)
{		
	systick_delay_us(nus);
}

/*******************************************************************
* Function		: delay_xms
* Description	: delay x ms
* Input			: n ms
* Output		: none
* Return		: none
********************************************************************/
void delay_ms(uint32_t nms)
{
	systick_delay_ms(nms);	 	    
}


/*******************************************************************
* Function		: delay_sec
* Description	: delay_sec
* Input			: n s
* Output		: none
* Return		: none
********************************************************************/
void delay_sec(float sec)
{
	systick_delay_sec(sec);	 	    
}


void delay(uint32_t count)
{
    while(count--);
}

//一个字内大小端转换
void reverse_DWORD(uint32_t *var)
{
    uint8_t *P = (uint8_t *)var;
    uint8_t tmp;

    tmp = P[0];
    P[0] = P[3];
    P[3] = tmp;
    tmp = P[1];
    P[1] = P[2];
    P[2] = tmp;
}

//整批数据前后大小端转换
void reverse_memory(uint8_t *buff, uint32_t length)
{
    uint8_t temp;
    uint8_t *buff_start = buff;
    uint8_t *buff_end = buff + length - 1;

    while(buff_end > buff_start)
    {
        temp = *buff_start;
        *buff_start++ = *buff_end;
        *buff_end-- = temp;
    }
}
