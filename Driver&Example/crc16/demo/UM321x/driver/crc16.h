/***********************************************************************
 * Copyright (c)  2017 - 2020, Unicmicro Co.,Ltd .
 * All rights reserved.
 * Filename    : crc16.h
 * Description : crc16 header file
 * Author(s)   : Dan
 * version     : V1.0
 * Modify date : 2019-02-21
 ***********************************************************************/
#ifndef _CRC_H_
#define _CRC_H_

#include  "um321x.h"

//SYSCFG REG (PERI_CLKEN) CRC16  ±÷”—°‘Ò(test)
#define CRC16_CLKEN  	            (uint32_t)0x1<<11

//CRC16 ∏¥Œª
#define CRC16_RESET  	            (uint32_t)0x1<<11

/************************************************************************
 * function   : crc16_enable
 * Description: crc16 enable 
 * input : none
 * return: none
 ************************************************************************/
void crc16_enable(void);

/************************************************************************
 * function   : crc16_ccitt
 * Description: crc_test soft/hardware mode 
 * input : uint8_t crc_data[]
 *		   uint32_t len
 *		   uint16_t init_data
 * return: REG_CRC16_DATA
 ************************************************************************/
uint16_t crc16_ccitt(uint8_t crc_data[],uint32_t len,uint16_t init_data);

/************************************************************************
 * function   : crc_soft
 * Description: crc_soft calculation
 * input : uint16_t crc
 *         uint8_t data
 * return: crc&0xffff
 ************************************************************************/
uint16_t crc_soft(uint16_t crc,uint8_t data);

/************************************************************************
 * function   : crc16_ccitt_soft
 * Description: crc16_ccitt_soft
 * input : uint8_t crc_data[]
 * 		   uint32_t len
 * 		   uint16_t init_data
 * return: reg_crc
 ************************************************************************/
uint16_t crc16_ccitt_soft(uint8_t crc_data[],uint32_t len,uint16_t init_data);


#endif

