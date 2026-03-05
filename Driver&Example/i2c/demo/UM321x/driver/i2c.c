/***********************************************************************
 * Copyright (c)  2017 - 2019, Unicmicro Co.,Ltd .
 * All rights reserved.
 * Filename    : i2c.c
 * Description : i2c source file
 * Author(s)   : Neil
 * version     : V1.0
 * Modify date : 2019-05-22
 ***********************************************************************/
#include "i2c.h"
#include "um321x.h"

 /************************************************************************
 * function   : I2C_IRQHandler
 * Description: I2C_IRQHandler
 * input : I2C的中断处理函数
 * return: 
 ************************************************************************/
void I2C_IRQHandler(void)
{
	//具体IO中断处理代码

	//中断清除
}

/************************************************************************
 * function   : i2c_init
 * Description: i2c pin init, config interruption
 * input : device type: slave or master
 * return: none
 ************************************************************************/
void i2c_init(uint8_t mode,uint8_t speed ,uint16_t addr)
{
	REG_SCU_PERICLKEN |= ((uint32_t)0x01<<16);      		/* 使能GPIOA时钟 */
	REG_SCU_PERIRESET |= ((uint32_t)0x01<<16);		
	REG_SCU_PERICLKEN |= ((uint32_t)0x01<<19);      		/* 使能GPIOD时钟 */
	REG_SCU_PERIRESET |= ((uint32_t)0x01<<19);				

	REG_SCU_IOCTRLPROTECT = (uint32_t)0xA5A55A5A;       	/* 清除IO写保护 */
	REG_SCU_PDSEL|=(REG_SCU_PDSEL&(~(7<<16)))|(3<<16);      //PD4 SCL
	REG_SCU_PASEL|=(REG_SCU_PASEL&(~(7<<8)))|(4<<8);        //PA2 SDA
	REG_SCU_IOCTRLPROTECT = (uint32_t)0xFFFFFFFF;       	/* IO写保护 */

	REG_SCU_PERICLKEN |= I2C_CLKEN; 						/* 开启I2C时钟 */
	REG_SCU_PERIRESET |= I2C_RESET;			 				/* SCU复位控制寄存器 */	
	REG_I2C_SRST = 1;							        	/* i2c 复位 */
	i2c_set_func(I2cIrq_En);                        		/* 中断使能 */
	i2c_speed(speed);                                        /* I2C 速度 */
	if(mode == 0)
	{
		REG_I2C_CR |= I2C_CR_ENAB;                          /* 从模式使能 */
		REG_I2C_CR |= I2C_CR_AAK;                           /* 应答标志使能 */
		REG_I2C_CR |= I2C_CR_GCAVAL;					    /* General Call功能使能位 */
	if(addr == 1)
	{
		REG_I2C_SAD0 =0x20;       
		REG_I2C_SADM0= 0xfe;								//屏蔽10bit地址
		REG_I2C_XSADM0 = (uint32_t)0x00;   				    //7bit寻址
	}
	else 
	{
		REG_I2C_XSAD0 = 0x246;              
		REG_I2C_XSADM0= 0x1fe;							   //屏蔽7bit地址
		REG_I2C_SADM0 = (uint32_t)0x00;    //10bit为00  7bitfe
	}
	
	}
}
/************************************************************************
 * function   : i2c_speed
 * Description: i2c_speed
 * input : I2C模式：常规，快速 或 高速
 * return: rdata: none
 ************************************************************************/
void i2c_speed(uint8_t speed)
{ 
	switch(speed)                                        //FOSCL = FSCL = PCLK / (2M×(N+1)×10)；其中，FOSCL是I2C接口输出的SCL得频率。N:0  M:4
	{ 
        case I2C_SPEED_STANDARD:
            REG_I2C_CCR&=~(3<<4);
            REG_I2C_CCR&=~(3<<0);
        
            REG_I2C_CCR|=(3<<4);                        // 100Kbps
            REG_I2C_CCR|=(3<<0);
            break;
        
        case I2C_SPEED_FAST:
            REG_I2C_CCR&=~(2<<4);                       //400Kbps
            REG_I2C_CCR&=~(2<<0);
        
            REG_I2C_CCR|=(1<<4);                        //400K
            REG_I2C_CCR|=(3<<0);
            break;
        
        case I2C_SPEED_HIGH:
            
            REG_I2C_CCR&=~(0<<4);                       // 1Mbps
            REG_I2C_CCR&=~(2<<0);
    
            REG_I2C_CCR&=~(0<<4);                       // 1M
            REG_I2C_CCR|=(2<<0);
        break;	
	}
}

/************************************************************************
 * function   : i2c_get_irq
 * Description: i2c_get_irq
 * input : none
 * return: IRQ_trigger
 ************************************************************************/
uint8_t i2c_get_irq(void)
{
	uint8_t irq_flag = 0;
	irq_flag = (REG_I2C_CR & I2C_CR_IFLG) >> 3;
	return irq_flag;
}
/************************************************************************
 * function   : i2c_get_status
 * Description: i2c_get_status
 * input : none
 * return: status_flag
 ************************************************************************/
uint8_t i2c_get_status(void)
{
	uint8_t status_flag = 0;
	status_flag = REG_I2C_STAT;
	return status_flag;
}

/************************************************************************
 * function   : i2c_set_func
 * Description: i2c_set_func
 * input : START,STOP,ACK发送使能，从机模式使能
 * return: en_result_t
 ************************************************************************/
en_result_t i2c_set_func(en_i2c_func_t index_func)
{
	en_result_t set_result = Error;
	switch(index_func)
	{
        case I2cMode_En:
            REG_I2C_CR |= I2C_CR_ENAB;
            break;
        case I2cStart_En:
            REG_I2C_CR |= I2C_CR_STA;
            break;
        case I2cStop_En:
            REG_I2C_CR |= I2C_CR_STP;
            break;
        case I2cAck_En:
            REG_I2C_CR |= I2C_CR_AAK;
            break;
        case I2cIrq_En:
            REG_I2C_CR |= I2C_CR_IEN;
            break;
        default:
            return ErrorInvalidParameter;
	}
	set_result = Ok;
	return set_result;
}
/************************************************************************
 * function   : i2c_clr_func
 * Description: i2c_clr_func
 * input : START,STOP,ACK发送使能，从机模式使能禁止
 * return: en_result_t
 ************************************************************************/
en_result_t i2c_clr_func(en_i2c_func_t index_func)
{
	en_result_t clr_result = Error;
	switch(index_func)
	{
		case I2cMode_En:
			REG_I2C_CLR |= I2C_CR_ENAB;
			break;
		case I2cStart_En:
            REG_I2C_CLR |= I2C_CR_STA;
            break;
        case I2cStop_En:
            REG_I2C_CLR |= I2C_CR_STP;
            break;
        case I2cAck_En:
            REG_I2C_CLR |= I2C_CR_AAK;
            break;
		case I2cIrq_En:
            REG_I2C_CLR |= I2C_CR_IEN;
            break;
		default:
            return ErrorInvalidParameter;
	}
	clr_result = Ok;
	return clr_result;
}

/************************************************************************
 * function   : i2c_write_byte
 * Description: i2c_write_byte
 * input : 发送的数据（1 Byte）
 * return: rdata: send_result
 ************************************************************************/
static en_result_t i2c_write_byte(uint8_t data_to_send)
{
	en_result_t send_result = Error;
	REG_I2C_DATA = data_to_send;
	send_result = Ok;
	return send_result;
}
/************************************************************************
 * function   : i2c_read_byte
 * Description: i2c_read_byte
 * input : none
 * return: rdata: 接收数据（1 Byte）
 ************************************************************************/
static uint8_t i2c_read_byte(void)
{
	uint8_t rdata = 0;
	rdata = REG_I2C_DATA;
	return rdata;
}
/************************************************************************
 * function   : i2c_wait_state
 * Description: i2c_wait_state
 * input : WAIT ACK
 * return: 0:TIMEOUT  other:OK     
 ************************************************************************/
static uint8_t i2c_wait_state(uint8_t sta,uint32_t wati_time)
{
    uint32_t temp;
    uint32_t cnt=0;
	while(i2c_get_irq() == 0);
    while (1)
    {
        cnt++;
        temp = REG_I2C_STAT;
        if ((temp & sta) == temp)
        {
            return (uint8_t)temp;
        }
        if(cnt>wati_time)
        {   
            REG_I2C_CLR |= I2C_CR_IFLG;		//清中断标志
            return 0;
        }
    }
}
/************************************************************************
 * function   : i2c_start
 * Description: i2c_start
 * input : i2c_start
 * return: status not 0 is ok 
 ************************************************************************/
static uint8_t i2c_start(void)
{
    uint8_t status = 0;
 	i2c_set_func(I2cStart_En);
    REG_I2C_CLR |= I2C_CR_IFLG;
    status = i2c_wait_state(I2C_STAT_START_BIT_SENT,0x4000);
    return status;
}
/************************************************************************
 * function   : i2c_restart
 * Description: i2c_restart
 * input : i2c_start
 * return:  status not 0 is ok 
 ************************************************************************/
static uint8_t i2c_restart(void)
{
    uint8_t status = 0;
 	i2c_set_func(I2cStart_En);
    REG_I2C_CLR |= I2C_CR_IFLG;
    status = i2c_wait_state(I2C_STAT_RESTART_BIT_SENT,0x4000);
    return status;
}
/************************************************************************
 * function   : i2c_write_slave_wait_ack
 * Description: i2c_write_slave_wait_ack
 * input : slave_addr
 * return:  status 1  is ok
 ************************************************************************/
static uint8_t i2c_write_slave_wait_ack(uint8_t slave_addr)
{
    uint8_t status = 0;
    i2c_write_byte(slave_addr);
    REG_I2C_CLR |= I2C_CR_IFLG;
    status = i2c_wait_state(I2C_STAT_TX_ADDR,0x4000);
    return status;
}

/************************************************************************
 * function   : i2c_read_slave_wait_ack
 * Description: i2c_read_slave_wait_ack
 * input : slave_addr
 * return:  status 1  is ok
 ************************************************************************/
static uint8_t i2c_read_slave_wait_ack(uint8_t slave_addr)
{
    uint8_t status = 0;
    i2c_write_byte(slave_addr | 0x01);
    REG_I2C_CLR |= I2C_CR_IFLG;
    status = i2c_wait_state(I2C_STAT_RX_ADDR,0x4000);
    return status;
}
/************************************************************************
 * function   : i2c_write_byte_wait_ack
 * Description: i2c_write_byte_wait_ack
 * input : byte
 * return:  status 1  is ok
 ************************************************************************/
static uint8_t i2c_write_byte_wait_ack(uint8_t byte)
{
    uint8_t status = 0;
    i2c_write_byte(byte);
    REG_I2C_CLR |= I2C_CR_IFLG;
    status = i2c_wait_state(I2C_STAT_TX_DATA,0x4000);
    return status;
}

/************************************************************************
 * function   : i2c_read_byte_response_ack
 * Description: i2c_read_byte_response_ack
 * input : byte
 * return:  status not 0 is ok 
 ************************************************************************/
static uint8_t i2c_read_byte_response_ack(uint8_t *byte)
{
    uint8_t status = 0;
    i2c_set_func(I2cAck_En);
    REG_I2C_CLR |= I2C_CR_IFLG;
    status = i2c_wait_state(I2C_STAT_RX_DATA_ACK,0x4000);
    if(status == I2C_STAT_RX_DATA_ACK)
    {
        *byte = i2c_read_byte();
    }
    return status;
}
/************************************************************************
 * function   : i2c_read_byte_response_nack
 * Description: i2c_read_byte_response_nack
 * input : byte
 * return:  status 1  is ok
 ************************************************************************/
static uint8_t i2c_read_byte_response_nack(uint8_t *byte)
{
    uint8_t status = 0;
    REG_I2C_CLR |= ((uint32_t)1<<2);    /* NCK */
    REG_I2C_CLR |= I2C_CR_IFLG;
    status = i2c_wait_state(I2C_STAT_RX_DATA_NACK,0x4000);
    if(status == I2C_STAT_RX_DATA_NACK)
    {
        *byte = i2c_read_byte();
    }
    return status;
}
/************************************************************************
 * function   : i2c_stop
 * Description: i2c_stop
 * input : none
 * return:  none
 ************************************************************************/
static void i2c_stop(void)
{
 	REG_I2C_CR |= ((uint32_t)1<<4);      /*停止位*/
    REG_I2C_CLR |= I2C_CR_IFLG;
}



/************************************************************************
 * function   : i2c_master_send_data
 * Description:  i2c_master_send_data
 * input : slave_addr  send_addr send_buf send_num 
 * return:  status not 0 is ok 
 ************************************************************************/
uint8_t i2c_master_send_data(uint16_t slave_addr, uint8_t send_addr, uint8_t *send_buf, uint32_t send_num)
{
	 uint8_t status = 0;
    uint32_t cnt;
	
#ifdef I2C_7BIT_ADDR
   
	status = i2c_start();                                   /* 起始信号 */
    if(status==0)
    {   
        i2c_stop();
        return status;
    }
    status = i2c_write_slave_wait_ack(slave_addr);          /* 设备地址+W标志 */
    if(status==0)
    {   
        i2c_stop();
        return status;
    }
    status = i2c_write_byte_wait_ack(send_addr);  		    /* 设备中的寄存器地址 */
    if(status==0)
    {   
        i2c_stop();
        return status;
    }

    for(cnt=0; cnt<send_num; cnt++)                         /* 传输要写数据 */
    {
        status = i2c_write_byte_wait_ack(send_buf[cnt]);
        if(status==0)
        {   
            i2c_stop();
            return status;
        }
    }
    i2c_stop();
    return status;
	
#endif
	
#ifdef I2C_10BIT_ADDR
	
	uint8_t i=0, j=0,test=0;
	uint8_t addr1= 0xF0, addr2;
	addr2 = (uint8_t)slave_addr;
	addr1 |= (uint8_t)((slave_addr >> 7) & 0x06);
	 status = i2c_start();                                        /*START*/ 
    if(status==0)
    {
        i2c_stop();
        return status;
    }
	else
	{
		i2c_clr_func(I2cStart_En);
		i2c_write_byte(addr1);
		REG_I2C_CLR |= I2C_CR_IFLG;		                      //清中断标志
	}
	status=i2c_wait_state(I2C_STAT_TX_ADDR,0x4000);           //18  已经发送slave+w 接收到ACK
	if(j<1)
	{
	   if(status==0)
    {   
        i2c_stop();
        return status;
    }
	else
	{
		i2c_clr_func(I2cStart_En);
	    i2c_write_byte(addr2);
		REG_I2C_CLR |= I2C_CR_IFLG;		                    //清中断标志
    }
}
	status=i2c_wait_state(I2C_STAT_SECOND_ADD_ACK,0x4000);  //e0  已发送第二次设备地址，接收到ACK
	   if(status==0)
    {   
        i2c_stop();
        return status;
    }
	else
	{  
		i2c_clr_func(I2cStart_En);
		REG_I2C_CLR |= I2C_CR_IFLG;		                    //清中断标志
	}
	while(1)
	{
	  for(i=0; i<send_num; i++)                              /* 传输要写数据 */
		{
			status = i2c_write_byte_wait_ack(send_buf[i]);
			if(status==0)
			{   
				i2c_stop();
				return status;
			}
		}
		i2c_stop();
		return status;
	}
#endif
}
/************************************************************************
 * function   : i2c_master_recv_data
 * Description:  i2c_master_recv_data
 * input : slave_addr  read_addr recv_buff recv_num 
 * return:  status 1
 ************************************************************************/
uint8_t i2c_master_recv_data(uint16_t slave_addr, uint8_t read_addr, uint8_t *recv_buff, uint32_t recv_num)
{
    uint8_t status = 0;
    uint32_t cnt=0;
#ifdef I2C_7BIT_ADDR	
    status = i2c_start();                                               /*START*/ 
    if(status==0)
    {
        i2c_stop();
        return status;
    }
    status = i2c_write_slave_wait_ack(slave_addr);               	  /*设备地址+R标志*/
    if(status==0)
    {
        i2c_stop();
        return status;
    }
    status = i2c_write_byte_wait_ack(read_addr); 			    	 /*设备中的寄存器地址*/
    if(status==0)
    {
        i2c_stop();
        return status;
    }
    while(1)
    {
		  status = i2c_restart();								     /*RESTART*/
		if(status==0)
		{
			i2c_stop();
			return status;
		}
        status = i2c_read_slave_wait_ack(slave_addr);            	/*设备地址+R标志*/
        if(status != 0)
        {   
            break;
        }
        if(cnt>30)
        { 
            i2c_stop();	                                           /*超时停止*/
            return status;
        }
        cnt++;
    }
    cnt=recv_num-1;                                                /*读取字节数*/
    do{
        if(cnt==0)
        {  
            status = i2c_read_byte_response_nack(recv_buff++);
            if(status==0)
            {  
                i2c_stop();
                return status;
            }
        }
        else
        {   
            status = i2c_read_byte_response_ack(recv_buff++);
            if(status==0)
            { 
                i2c_stop();
                return status;
            }
        }
    }while(cnt--);
    i2c_stop();
    return status;
#endif

#ifdef I2C_10BIT_ADDR
	uint8_t i=0,k=0,test=0;
	uint8_t addr1= 0xF0, addr2;
	uint32_t h=0;
	addr2 = (uint8_t)slave_addr;
	addr1 |= (uint8_t)((slave_addr >> 7) & 0x06);
	
	status=i2c_start();                 		              //发送START位并等待响应
	if(status==0)
	{
		i2c_stop();
		return status;
	}
	else
	{
	    i2c_write_byte(addr1);
		REG_I2C_CLR |= I2C_CR_IFLG;		                     	//清中断标志
	}	
	status=i2c_wait_state(I2C_STAT_TX_ADDR,0x4000);          	//18；发送完slave地址+w标志
	   if(status==0)	
    {   	
        i2c_stop();	
        return status;	
    }	
	else	
	{	
	    i2c_write_byte(addr2);	
		REG_I2C_CR |= I2C_CR_AAK; 	
		REG_I2C_CLR |= I2C_CR_IFLG;		                     	 //清中断标志
    }	
	status=i2c_wait_state(I2C_STAT_SECOND_ADD_ACK,0x4000);   	//e0；已经发送完第二次设备地址已接收ACK
	   if(status==0)
    {   
        i2c_stop();
        return status;
    }
	else
	{
		i2c_set_func(I2cStart_En);
		i2c_write_byte(addr1|0x01);
		REG_I2C_CR |= I2C_CR_AAK; 
		REG_I2C_CLR |= I2C_CR_IFLG;		                         //清中断标志
    }
	status=i2c_wait_state(I2C_STAT_RESTART_BIT_SENT,0x4000); 	 //10；已经发送Restart位
	if(status==0)	
    {   	
        i2c_stop();	
        return status;	
    }	
	else	
	{	
		REG_I2C_CR |= I2C_CR_AAK; 	
		REG_I2C_CLR |= I2C_CR_IFLG;							 	//清中断标志
    }	
		
	status=i2c_wait_state(I2C_STAT_RX_ADDR,0x4000); 		 	//40；已发送Slave地址+R 并受到ACK
	   if(status==0)	
    {   	
        i2c_stop();	
        return status;	
    }	
	else	
	{	
		REG_I2C_CR |= I2C_CR_AAK; 	
		REG_I2C_CLR |= I2C_CR_IFLG;							 	//清中断标志
    }
	cnt=recv_num-1;    
while(1)
{
	do
	{ 
		if(cnt==0)
		{
			status=i2c_read_byte_response_nack(recv_buff++);       //倒数第二个值发送完后发送NACK
			if(status==0)
			{
				i2c_stop();
				return status;
			}
		}
		else
		{
			status = i2c_read_byte_response_ack(recv_buff++);
			if(status==0)
			{ 
				i2c_stop();
				return status;
			}
		}
	}while(cnt--);
	i2c_stop();
	return status;
}
#endif

}

/************************************************************************
 * function   : i2c_slave_recv_data
 * Description: i2c从机接收处理函数
 * input : recv_num
 *        
 * return: status
 ************************************************************************/
uint8_t i2c_slave_recv_data(uint8_t *Buf, uint32_t *recv_num)
{
    uint8_t status = 0;
    uint32_t wait_stat=0;
    uint32_t cnt = 0;
#ifdef I2C_7BIT_ADDR

    wait_stat |= I2C_STAT_SLAVE_RX_DEVADDRW_ACK;                     /* 已接收自身的 SLAVE 寄存器地址加 W 标志， ACK 已发出 */         
    wait_stat |= I2C_STAT_SLAVE_RX_DEVADDR_ACK;                      /* 用作主机时丢失掉仲裁，并且已接收到自身的 SLAVE 寄存器地址加 W 标志， ACK已发出 */
    status = i2c_wait_state(wait_stat,0x4000);                        /* 等待主机寻址 */
    if(status==0)                                                    
    {                                                                
        return status;                                               
    }                                                                
    REG_I2C_CR |= I2C_CR_AAK;                                        /* 应答标志使能 */
    REG_I2C_CLR |= I2C_CR_IFLG;		//清中断标志                     
														             
    wait_stat = 0;                                                   
    wait_stat |= I2C_STAT_SLAVE_LRX_ADDR_ACK;                        /* 前一次寻址使用自身从地址；已接收数据字节；已返回 ACK */
    wait_stat |= I2C_STAT_SLAVE_RX_STP_RSTA;                         /* 当使用从接收/从发送模式中静态寻址时，接收到停止条件或重复起始条件 */
														             
    while(1)                                                         
    {                                                                
        status = i2c_wait_state(wait_stat,0x4000);                   
        if(status==0)                                                /* 超时返回 */
        {                                                            
            return status;                                           
        }                                                            
														             
        else if(status == I2C_STAT_SLAVE_LRX_ADDR_ACK)               /* 如果接收到数据 */
        {                                                            
            *Buf = i2c_read_byte();                                  
            Buf++;                                                   
            cnt++;                                                   
        }                                                            
        else                                                         /* 否则接收到停止条件或重复起始条件 */
        {                                                            
            REG_I2C_CLR |= I2C_CR_IFLG;					             //清中断标志
            *recv_num = cnt;                                         
            break;                                                   
        }                                                            
        REG_I2C_CR |= I2C_CR_AAK;                                    /* 应答标志使能 */
        REG_I2C_CLR |= I2C_CR_IFLG;						             //清中断标志
        
    }
    return status;
#endif 
	
#ifdef I2C_10BIT_ADDR
    status = i2c_wait_state(I2C_STAT_SLAVE_RX_DEVADDRW_ACK,0x4000);   //60；接收到自身地址+W 
	if(status==0)                                   				  /* 超时返回 */
	{
		return status;
	}	 
	else
	{
		REG_I2C_CLR |= I2C_CR_IFLG;
	}
	while(1)
	{

	status = i2c_wait_state(I2C_STAT_SLAVE_LRX_ADDR_ACK,0x4000);   //80；前一次寻址使用自身从地址，已接收到数据字节，已返回ACK
	if(status==0)                                                  /* 超时返回 */
	{
		return status;
	}	 
	else
	{
        *Buf=i2c_read_byte();
		 Buf++;
		REG_I2C_CR |= I2C_CR_AAK;
		REG_I2C_CLR |= I2C_CR_IFLG;
	}
	}
	  return status;
#endif 
}

/************************************************************************
 * function   : i2c_slave_send_data
* Description: i2c从机发送处理函数
 * input : Buf/Cnt
 *        
 * return: status
 ************************************************************************/
uint8_t i2c_slave_send_data(uint8_t *Buf, uint8_t Cnt)
{
	 uint8_t status = 0;
	 uint32_t cnt=0;
#ifdef I2C_7BIT_ADDR	
	 status=i2c_wait_state(I2C_STAT_SLAVE_RX_DEVADDRW_ACK,0x4000);   //60;接收到自身地址+W 
	if(status==0)
	{
		i2c_stop();
	return status;
	}
	else
	{
		 REG_I2C_CR |= I2C_CR_AAK; 
		 REG_I2C_CLR |= I2C_CR_IFLG;
	}
	status=i2c_wait_state(I2C_STAT_SLAVE_LRX_ADDR_ACK,0x4000);     //80；前一次寻址使用自身从地址，已接收到数据字节，已返回ACK
	if(status==0)
	{
		i2c_stop();
		return status;
	}
	else
	{
		REG_I2C_CR |= I2C_CR_AAK; 
		REG_I2C_CLR |= I2C_CR_IFLG;
	}
	status=i2c_wait_state(I2C_STAT_SLAVE_RX_STP_RSTA,0x4000);     //a0；当使用从接受/从发送模式中静态寻址时，接收到停止条件或重复起始条件  
	if(status==0)
	{
		i2c_stop();
		return status;
	}
	else
	{
		REG_I2C_CR |= I2C_CR_AAK; 
		REG_I2C_CLR |= I2C_CR_IFLG;
	}
	status=i2c_wait_state(I2C_STAT_SLAVE_RX_ADDR_ACK,0x4000);    //a8；已接收自身从机地址加R标志，已放回ACK。
	if(status==0)
	{   
		i2c_stop();
		return status;		
	}
	else
	{
		i2c_write_byte(Buf[cnt++]);
		REG_I2C_CR |= I2C_CR_AAK; 
		REG_I2C_CLR |= I2C_CR_IFLG;
	}   
   while(1)
   { 

	   status=i2c_wait_state(I2C_STAT_SLAVE_TX_DATA_ACK,0x4000);   //b8 已发送数据；已经收ACK
	  
	if(status==0)
	{
		i2c_stop();
		return status;
	}
	else
	{
	i2c_write_byte(Buf[cnt++]);
	REG_I2C_CR |= I2C_CR_AAK; 
	REG_I2C_CLR |= I2C_CR_IFLG;
	}
  
   }
#endif

#ifdef I2C_10BIT_ADDR
     status = i2c_wait_state(I2C_STAT_SLAVE_RX_DEVADDRW_ACK,0x4000);   //60；已接收自身Slave寄存器地址+slave+w，ACK已发出
	if(status==0)                                   					/* 超时返回 */
	{
		return status;
	}	 
	else
	{

		REG_I2C_CR |= I2C_CR_AAK;
		REG_I2C_CLR |= I2C_CR_IFLG;
	}
     status = i2c_wait_state(I2C_STAT_SLAVE_RX_STP_RSTA,0x4000);   //a0;当使用从接受/从发送模式中静态寻址时，接收到停止条件或重复起始条件  
	if(status==0)                                  				   /* 超时返回 */
	{
		return status;
	}	 
	else
	{
	    REG_I2C_CR |= I2C_CR_AAK; 
		REG_I2C_CLR |= I2C_CR_IFLG;
	}
     status = i2c_wait_state(I2C_STAT_SLAVE_RX_ADDR_ACK,0x4000);   //a8;已接收自身从机地址加R标志，已放回ACK。
	if(status==0)                                          			 /* 超时返回 */
	{
		return status;
	}	 
	else
	{
       
	    i2c_write_byte(Buf[cnt++]);
	    REG_I2C_CR |= I2C_CR_AAK; 
		REG_I2C_CLR |= I2C_CR_IFLG;
	}
	
while(1)
{ 
	status = i2c_wait_state(I2C_STAT_SLAVE_TX_DATA_ACK,0x4000);   //b8;已发送数据；已经收ACK
	if(status==0)                                                  /* 超时返回 */
	{
		return status;
	}	 
	else
	{
		i2c_write_byte(Buf[cnt++]);
		REG_I2C_CR |= I2C_CR_AAK; 
		REG_I2C_CLR |= I2C_CR_IFLG;
		i++;
	}
	if(i==Cnt-1)
	{
	i2c_wait_state(I2C_STAT_SLAVE_TX_DATA_NACK,0x4000);        //C0;已经发送数据字节，已接受NACK
	if(status==0)                                   		  /* 超时返回 */
	{
		return status;
	}	 
	else
	{   
		break;
	}
}
}
#endif

}



