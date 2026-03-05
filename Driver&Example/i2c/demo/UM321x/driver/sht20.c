/***********************************************************************
 * Copyright (c)  2017 - 2019, Unicmicro Co.,Ltd .
 * All rights reserved.
 * Filename    : sht20.c
 * Description : 
 * Author(s)   : remo
 * version     : V1.0
 * Modify date : 2020-03-18
 ***********************************************************************/

#include "sht20.h"
#include "i2c.h"
#include "config.h"


void sht20_soft_reset(void)
{
    i2c_master_send_data(SHT20_Addr,SOFT_RESET,0,0);
    delay_ms(10);
}

uint8_t sht20_read_user_reg(void)
{
    uint8_t buf;
    i2c_master_recv_data(SHT20_Addr,USER_REG_R,&buf,1);
    return buf;
}



void sht20_write_user_reg(uint8_t pBuffer)
{
    i2c_master_send_data(SHT20_Addr,USER_REG_W,&pBuffer,1);
}





uint8_t sht20_battery_status(void)
{
    uint8_t reg;
    i2c_master_recv_data(SHT20_Addr,USER_REG_R,&reg,1);
    reg = (reg & 0x40)>>6;
    return reg;
}

uint8_t sht20_get_resolution(void)
{
    uint8_t reg;
    
    i2c_master_recv_data(SHT20_Addr,USER_REG_R,&reg,1);
    reg = ((reg & 0x80)>>6) | (reg & 0x01);
    return reg;
}
/*
计算方法
T = -46.85 + 175.72*(St/2^16)
*/
float sht20_calculated_temperature(uint16_t Temp)
{
    float Temperature;
    
    /*  第二个字节 SDA 上的后两位 LSBs（bit43 和44）用来传输相关的状态信息。
        两个 LSBs 中的 bit1表明测量的类型（’0’温度; ‘1’：湿度）。 bit0 位当前没有赋值。 */
    if(!(Temp & (uint16_t)0x02))
    {
        /* 清除状态位 */
        Temp = Temp & (~(uint16_t)0x03);
        Temperature = (175.72f/65536)*(Temp)-46.85f;
    }
    else
    {
        printf("这不是温度数据,已忽略\n");
    }
    return Temperature;
}



/*
计算方法
RH = -6 + 125*(Srh/2^16)
*/
float sht20_calculated_relative_humidity(uint16_t RH)
{
    float RelativeHumidity;
    /*  第二个字节 SDA 上的后两位 LSBs（bit43 和44）用来传输相关的状态信息。
        两个 LSBs 中的 bit1表明测量的类型（’0’温度; ‘1’：湿度）。 bit0 位当前没有赋值。 */
    if((RH & (uint16_t)0x02))
    {
        /* 清除状态位 */
        RH = RH & (~0x03);
        RelativeHumidity = (125.0f/65536)*(RH)-6.0f;
    }
    else
    {
        printf("这不是湿度数据,已忽略\n");
    }
    return RelativeHumidity;
}






uint16_t sht20_get_temperature(void)
{
    uint8_t status = 0;
   
    uint16_t Temp=0;
    uint8_t rd_data[3];
    status= i2c_master_recv_data(SHT20_Addr, TempMeasur_NonHostMode, rd_data, 3);
    if(status == 0)
    {
        printf("sht20_get_temperature erro\n");
    }
    Temp = ((uint16_t)rd_data[0]<<8)|((uint16_t)rd_data[1]);

    return Temp;
}



uint16_t sht20_get_relative_humidity(void)
{
    uint8_t status = 0;
    uint16_t RH=0;
    
    uint8_t rd_data[3];
    status= i2c_master_recv_data(SHT20_Addr, RHMeasur_NonHostMode, rd_data, 3);
    if(status == 0)
    {
        printf("sht20_get_relative_humidity erro\n");
    }
    RH = ((uint16_t)rd_data[0]<<8)|((uint16_t)rd_data[1]);

    
    return RH;
}

