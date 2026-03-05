/***********************************************************************
 * Copyright (c)  2017 - 2019, Unicmicro Co.,Ltd .
 * All rights reserved.
 * Filename    : i2c.c
 * Description : i2c driver header file
 * Author(s)   : Chloe
 * version     : V1.0
 * Modify date : 2019-05-21
 ***********************************************************************/
#ifndef _I2C_H_
#define _I2C_H_

#include  "stdint.h"

/** generic error codes */
typedef enum en_result
{
    Ok                          = 0u,  ///< No error
    Error                       = 1u,  ///< Non-specific error code
    ErrorAddressAlignment       = 2u,  ///< Address alignment does not match
    ErrorAccessRights           = 3u,  ///< Wrong mode (e.g. user/system) mode is set
    ErrorInvalidParameter       = 4u,  ///< Provided parameter is not valid
    ErrorOperationInProgress    = 5u,  ///< A conflicting or requested operation is still in progress
    ErrorInvalidMode            = 6u,  ///< Operation not allowed in current mode
    ErrorUninitialized          = 7u,  ///< Module (or part of it) was not initialized properly
    ErrorBufferFull             = 8u,  ///< Circular buffer can not be written because the buffer is full
    ErrorTimeout                = 9u,  ///< Time Out error occurred (e.g. I2C arbitration lost, Flash time-out, etc.)
    ErrorNotReady               = 10u, ///< A requested final state is not reached
    OperationInProgress         = 11u  ///< Indicator for operation in progres
} en_result_t;

typedef enum en_i2c_func
{
    I2cMode_En  = 0, 													///<I2C从机使能
    I2cStart_En = 1, 													///<开始信号
    I2cStop_En  = 2, 													///<结束信号
    I2cAck_En   = 3, 													///<应答信号
	I2cIrq_En   = 4, 													///<中断使能
}en_i2c_func_t;

#define MASTER 1
#define SLAVE 0

#define I2C_7BIT 1
#define I2C_10BIT 0

//7bit/10bit
#define I2C_SLAVE_ADDR 0x20
#define I2C_SLAVE_10BIT_ADDR      0x123

#define I2C_7BIT_ADDR                  								    //7BIT地址模式下工作的代码
//#define I2C_10BIT_ADDR                  								//10BIT地址模式下工作的代码
								
#define I2C_MASTER_7bit_SEND_TEST       								//7BIT地址主机发送模式
//#define I2C_MASTER_7bit_RECIVE_TEST									//7BIT地址从机接收模式
//#define I2C_MASTER_10bit_SEND_TEST									//10BIT地址主机发送模式
//#define I2C_MASTER_10bit_RECIVE_TEST									//10BIT地址从机接收模式


//SYSCFG REG (PERI_CLKEN) I2C 时钟选择(test)
#define I2C_CLKEN  	            				(uint32_t)(0x1<<15)
			
//I2C复位(test)			
#define I2C_RESET  	            				(uint32_t)(0x1<<15)
			
//Slave Addr广播地址应答使能			
#define I2C_SAD_GC  	           				(uint32_t)(1<<0)

/*------------REG I2C_CR----------------*/
#define I2C_CR_GCAVAL  	           				(uint32_t)(1<<8)			//General Call使能
#define I2C_CR_IEN  	           				(uint32_t)(1<<7)			//I2C中断使能
#define I2C_CR_ENAB  	           				(uint32_t)(1<<6)			//I2C模块从模式使能位
#define I2C_CR_STA  	           				(uint32_t)(1<<5)			//发送START标志
#define I2C_CR_STP  	           				(uint32_t)(1<<4)			//发送STOP标志
#define I2C_CR_IFLG  	           				(uint32_t)(1<<3)			//中断标志位
#define I2C_CR_AAK  	           				(uint32_t)(1<<2)			//发送ACK标志
#define I2C_CR_SLAV10M  	       				(uint32_t)(1<<1)			//从模式时，收到的数据与SLAVE拓展地址寄存器中的数值相匹配
#define I2C_CR_SLAV7M	  	       				(uint32_t)(1<<0)			//从模式时，收到的数据与SLAVE地址寄存器中的数值相匹配

/*------------REG I2C_CCR----------------*/
#define I2C_CCR_CCRM  	           (uint32_t)(0x7F<<0)	

/*------------REG I2C_STAT----------------*/
#define I2C_STAT_START_BIT_SENT  	    		(uint8_t)(0x08)			//已发送START
#define I2C_STAT_RESTART_BIT_SENT  	    		(uint8_t)(0x10)			//已发送RESTART
#define I2C_STAT_TX_ADDR 	         			(uint8_t)(0x18)			//已发送SLAVE地址加写标志，并接收ACK
#define I2C_STAT_TX_DATA  	         			(uint8_t)(0x28)
#define I2C_STAT_NAK_REC  	         			(uint8_t)(0x30)
#define I2C_STAT_ID_LOST  	         			(uint8_t)(0x38)
#define I2C_STAT_RX_ADDR  	         			(uint8_t)(0x40)
#define I2C_STAT_RX_ADDR_NACK         			(uint8_t)(0x48)
#define I2C_STAT_RX_DATA_ACK  	        		(uint8_t)(0x50)
#define I2C_STAT_RX_DATA_NACK  	        		(uint8_t)(0x58)
#define I2C_STAT_SLAVE_RX_DEVADDRW_ACK      	(uint8_t)(0x60)
#define I2C_STAT_SLAVE_RX_DEVADDR_ACK      		(uint8_t)(0x68)
#define I2C_STAT_SLAVE_RX_ADDR0			      	(uint8_t)(0x70)
#define I2C_STAT_SLAVE_RX_ADDR0W	      		(uint8_t)(0x78)
#define I2C_STAT_SLAVE_LRX_ADDR_ACK			    (uint8_t)(0x80)
#define I2C_STAT_SLAVE_LRX_ADDR_NACK	      	(uint8_t)(0x88)
#define I2C_STAT_SLAVE_LRX_ADDR0_ACK		    (uint8_t)(0x90)
#define I2C_STAT_SLAVE_LRX_ADDR0_NACK      		(uint8_t)(0x98)
#define I2C_STAT_SLAVE_RX_STP_RSTA      		(uint8_t)(0xA0)
#define I2C_STAT_SLAVE_RX_ADDR_ACK      		(uint8_t)(0xA8)
#define I2C_STAT_SLAVE_RX_ADDR0R		    	(uint8_t)(0xB0)
#define I2C_STAT_SLAVE_TX_DATA_ACK	    		(uint8_t)(0xB8)
#define I2C_STAT_SLAVE_TX_DATA_NACK	    		(uint8_t)(0xC0)
#define I2C_STAT_SLAVE_TX_BYTE_ACK	    		(uint8_t)(0xC8)
#define I2C_STAT_SECOND_ADD_ACK					(uint8_t)(0xe0)
#define I2C_STAT_SECOND_ADD_NOTACK				(uint8_t)(0xe8)





typedef enum
{
    I2C_SPEED_STANDARD=0,
    I2C_SPEED_FAST,
    I2C_SPEED_HIGH
}i2c_speed_typedef;



void i2c_speed(uint8_t speed);
en_result_t i2c_set_func(en_i2c_func_t index_func);
void i2c_init(uint8_t mode,uint8_t speed ,uint16_t addr);
uint8_t i2c_master_send_data(uint16_t slave_addr, uint8_t write_addr, uint8_t *send_buf, uint32_t send_num);
uint8_t i2c_master_recv_data(uint16_t slave_addr, uint8_t read_addr, uint8_t *recv_buff, uint32_t recv_num);
uint8_t i2c_slave_recv_data(uint8_t *Buf, uint32_t *recv_num);
uint8_t i2c_slave_send_data(uint8_t *Buf, uint8_t Cnt);


#endif

