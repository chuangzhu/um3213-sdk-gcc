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
#include  "i2c.h"
#include  "sht20.h"
#include  "uart0.h"

volatile uint8_t rx_flag = 0;
uint8_t rval=0;
uint8_t i2c_rev_buf[8]={0};
uint8_t i2c_send_data[8] = {0x02,0x06,0x03,0x04,0x05,0x06,0x07,0x08};
uint32_t i2c_rev_len;

/************************************************************************
 * function   : uart0_rec_pro
 * Description: uart0_rec_pro 串口接收处理回调函数
 * input : none
 * return: none
 ************************************************************************/
void uart0_rec_pro(void)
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
void uart0_send_pro(void)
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
	uart0_init(UART0_BAUD_RATE,uart0_rec_pro,uart0_send_pro);
}

/************************************************************************
 * function   : i2c_test
 * Description: i2c_test
 * input : none
 * return: none
 ************************************************************************/
void i2c_test(void)
{
	printfS("UM321x run at %dHz\n\r", SystemCoreClock);
//	sht20_test();																	//i2c读取温湿度传感器
	i2c_master_slave_communication();												//i2c主从机通信
}

/************************************************************************
 * function   : sht20_test
 * Description: i2c读取温湿度传感器
 * input : 
 * 
 * return: none
 ************************************************************************/
 void sht20_test(void)
{ 
	float T,RH;
	i2c_init(MASTER,I2C_SPEED_STANDARD,I2C_7BIT);
    while(1)
    {
        T = sht20_calculated_temperature(sht20_get_temperature());				//计算温度
        RH = sht20_calculated_relative_humidity(sht20_get_relative_humidity());		//计算相对湿度
        printf("当前室温：%f  ℃\r\n",T);   
        printf("当前湿度：%f  %%\r\n",RH);
        delay_ms(1000);
    }
}

/************************************************************************
 * function   : i2c_master_slave_communication
 * Description: all_mode about  master and slave communication by i2c
 * input : 
 *        
 * return: none
 ************************************************************************/
void i2c_master_slave_communication(void)
{
	
#ifdef I2C_MASTER_7bit_SEND_TEST
   i2c_init(MASTER,I2C_SPEED_STANDARD,I2C_7BIT);          				   //主机模式
    while(1)
    {
		i2c_master_send_data(I2C_SLAVE_ADDR,0x00,i2c_send_data,8);             //7bit地址主机发送模式
        delay_ms(50);
    }
	
//	i2c_init(SLAVE,I2C_SPEED_STANDARD,I2C_7BIT);					           //从机模式
//    while(1)
//    {
//		rval = i2c_slave_recv_data(i2c_rev_buf, &i2c_rev_len);		           //7bit地址从机接收模式
//		recive_data_printf();
//    }
#endif	
	

#ifdef I2C_MASTER_7bit_RECIVE_TEST
//   i2c_init(MASTER,I2C_SPEED_STANDARD,I2C_7BIT);						        //主机模式
//   while(1)
//  {     
//		rval=i2c_master_recv_data(I2C_SLAVE_ADDR,0x00,i2c_rev_buf,8);           //7bit地址主机接收模式
//		recive_data_printf();
//		printf("\n\n");
//		delay_ms(50);
//   }
  
	i2c_init(SLAVE,I2C_SPEED_STANDARD,I2C_7BIT);					            //从机模式
	while(1)
	{    
		i2c_slave_send_data(i2c_send_data,8);					                //7bit地址从机发送模式
		delay_ms(50);
	}
#endif		

	
#ifdef I2C_MASTER_10bit_SEND_TEST
//	i2c_init(MASTER,I2C_SPEED_STANDARD,I2C_10BIT);
//	while(1)
//    {
//		i2c_master_send_data(I2C_SLAVE_10BIT_ADDR,0x00,i2c_send_data,8);        //10bit地址主机发送模式
//        delay_ms(50);
//    }

    i2c_init(slave,I2C_SPEED_STANDARD,I2C_10BIT);						        //从机模式
    while(1)
    {
		rval = i2c_slave_recv_data(i2c_rev_buf, &i2c_rev_len);		            //10bit地址从机接收模式
		recive_data_printf();
		delay_ms(50);
    }
#endif
	
#ifdef I2C_MASTER_10bit_RECIVE_TEST
// i2c_init(MASTER,I2C_SPEED_STANDARD,I2C_10BIT);						            //主机模式
//   while(1)
//  {     
//		rval=i2c_master_recv_data(I2C_SLAVE_10BIT_ADDR,0x00,i2c_rev_buf,8);     //10bit地址主机接收模式
//		recive_data_printf();
//		delay_ms(50);
//   }
  
   i2c_init(SLAVE,I2C_SPEED_STANDARD,I2C_10BIT);					            //从机模式
	while(1)
	{    
		i2c_slave_send_data(i2c_send_data,8);					               //10bit地址从机发送模式
		delay_ms(50);
	}
	
#endif
}
 

/************************************************************************
 * function   : recive_data_printf
 * Description: i2c打印主从机接收数据
 * input : 
 *        
 * return: none
 ************************************************************************/
void recive_data_printf(void)
{
	if(rval)
	{
		printf("i2c_master/slave_recv_data:\n");
		for(int i=0; i<sizeof(i2c_rev_buf); i++)
		{
			printf("0x%X,",i2c_rev_buf[i]);
		}
			printf("\n\n");
		}
	memset(i2c_rev_buf,0,sizeof(i2c_rev_buf));
}

