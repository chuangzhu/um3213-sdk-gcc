/***********************************************************************
 * Copyright (c)  2017 - 2019, Unicmicro Co.,Ltd .
 * All rights reserved.
 * Filename    : sht20.h
 * Description : 
 * Author(s)   : remo
 * version     : V1.0
 * Modify date : 2020-03-18
 ***********************************************************************/
 
#ifndef __SHT20_H__
#define __SHT20_H__

#include "common.h"

#define SHT20_Addr 0x80


typedef enum{
    TempMeasur_HostMode       = 0xE3, /* 温度测量 - 主机模式 */
    RHMeasur_HostMode         = 0xE5, /* 湿度测量 - 主机模式 */
    TempMeasur_NonHostMode    = 0xF3, /* 温度测量 - 非主机模式 */
    RHMeasur_NonHostMode      = 0xF5, /* 湿度测量 - 非主机模式 */
    USER_REG_W                = 0xE6, /* 写用户寄存器 */
    USER_REG_R                = 0xE7, /* 读用户寄存器 */
    SOFT_RESET                = 0xFE  /* 软复位 */
}SHT20_Command;


typedef enum {
    SHT20_RH12_T14            = 0x00, /* RH=12bit, T=14bit */ 
    SHT20_RH08_T12            = 0x01, /* RH= 8bit, T=12bit */ 
    SHT20_RH10_T13            = 0x80, /* RH=10bit, T=13bit */ 
    SHT20_RH11_T11            = 0x81, /* RH=11bit, T=11bit */ 
}SHT20_Resolution;



uint8_t sht20_read_user_reg(void);
void sht20_write_user_reg(uint8_t pBuffer);
void sht20_soft_reset(void);
uint16_t sht20_get_temperature(void);
float sht20_calculated_temperature(uint16_t Temp);
uint16_t sht20_get_relative_humidity(void);
float sht20_calculated_relative_humidity(uint16_t RH);



#endif
