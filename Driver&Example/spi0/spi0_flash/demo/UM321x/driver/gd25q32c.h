/***********************************************************************
 * Copyright (c)  2017 - 2020, Unicmicro Co.,Ltd .
 * All rights reserved.
 * Filename    : gd25q32c.h
 * Description : gd25q32c header file
 * Author(s)   : neil
 * version     : V1.0
 * Modify date : 2020-03-24
 ***********************************************************************/
#ifndef __gd25q32c_H__
#define __gd25q32c_H__

#include "spi0.h"

#define GD25Q32C_FLASH_ID				 		0xc84016			//GD25Q32C
//GD25Q32C command to control the flash
#define WRITE_ENABLE   					 		0x06
#define SECTOR_ERASE   					 		0x20
#define READ_FLASH_STATUS   			 		0x05  				
#define DUMY_BYTE                        		0xFF
#define READ_DATA_BYTES           		 		0x03
#define PAGE_PROGRAM					 		0x02
#define SPI_FLASH_PER_WRITE_PAGESIZE     		256
#define SPI_FLASH_PAGESIZE               		256
#define WRITE_DISABLE                 	 		0x04
#define	WRITE_ENABLE_FOR_VOLATILE_STATUS_REG  	0x50
#define	WRITE_STATUS_REG              			0x01     			
#define	READ_DATA_BYTES                    		0x03
#define	DUAL_OUTPUT_FAST_READ               	0x3B
#define	QUAD_OUTPUT_FAST_READ               	0x6B
#define	DUAL_IO_FAST_READ                   	0xBB
#define	QUAD_IO_FAST_READ                   	0xEB
#define QUAD_IO_WORD_FAST_READ                	0xE7
#define	SET_BURST_WITH_WRAP                 	0x77
#define	PAGE_PROGRAM                      		0x02
#define QUAD_PAGE_PROGRAM                  		0x32
#define BLOCK_ERASE_32KB                   		0x52
#define BLOCK_ERASE_64KB                  		0xD8
#define CHIP_ERASE                        		0x60 				
#define DEEP_POWER_DOWN                    		0xB9
#define RELEASE_FROM_DEEP_POWER_DOWN         	0xAB         		
#define READ_DEVICE_ID        			 		0x90
#define DUAL_IO_READ_DEVICE_ID   		 		0x92
#define QUAD_IO_READ_DEVICE_ID  		 		0x94
#define FLASH_ID               			 		0x9F
#define HIGH_PERFORMANCE_MODE            		0xA3
#define PROGRAM_ERASE_SUSPEND            		0x75
#define PROGRAM_ERASE_RESUME             		0x7A
#define ERASE_SECURITY_REG           	 		0x44
#define PROGRAM_SECURITY_REG             		0x42
#define READ_SECURITY_REG                		0x48
#define ENABLE_RESET_RESET               		0x99

/************************************************************************
 * function   : spi_flash_read_device_id
 * Description: spi_flash_read_device_id
 * input : none
 * return: manufacture_id
 ************************************************************************/	
uint32_t spi_flash_read_device_id(void);

/************************************************************************
 * function   : spi_flash_read_id
 * Description: spi_flash_read_id
 * input : none
 * return: flash_id
 ************************************************************************/
uint32_t spi_flash_read_id(void);

/************************************************************************
 * function   : erase_flash_sector
 * Description: erase_flash_sector
 * 擦除芯片扇区
 * input : erase_add
 * return: none
 ************************************************************************/
void erase_flash_sector(uint32_t erase_add);

/************************************************************************
 * function   : flash_write_enable
 * Description: flash_write_enable
 * 对flash写使能
 * input : none
 * return: none
 ************************************************************************/
void flash_write_enable(void);

/************************************************************************
 * function   : wait_flash_idle
 * Description: wait_flash_idle
 * wait flash not in write/erase/read mode
 * input : none
 * return: Flash_status
 ************************************************************************/
uint32_t wait_flash_idle(void);

/************************************************************************
 * function   : wait_no_busy
 * Description: wait_no_busy
 * wait_no_busy
 * input : none
 * return: none
 ************************************************************************/
void wait_no_busy(void);

/************************************************************************
 * function   : gd25q32c_write
 * Description: gd25q32c_write
 * 写SPI FLASH  
 * 在指定地址开始写入指定长度的数据
 * 该函数带擦除操作!
 * input : buffer:数据存储区
		   write_addr:开始写入的地址(24bit)
		   len:要写入的字节数(最大65535)
 * return: none
 ************************************************************************/
void gd25q32c_write(uint8_t* buffer,uint32_t write_addr,uint16_t len);

/************************************************************************
 * function   : gd25q32c_read
 * Description: gd25q32c_read
 * 读取SPI FLASH 
 * 在指定地址开始读取指定长度的数据
 * buffer:数据存储区
 * input : buffer:数据存储区
		   write_addr:开始读取的地址(24bit)
		   len:要写入的字节数(最大65535)
 * return: none
 ************************************************************************/
void gd25q32c_read(uint8_t* buffer,uint32_t read_addr,uint16_t len);

/************************************************************************
 * function   : gd25q32c_write_nocheck
 * Description: gd25q32c_write_nocheck
 * 无检验写SPI FLASH 
 * 必须确保所写的地址范围内的数据全部为0XFF,否则在非0XFF处写入的数据将失败!
 * 具有自动换页功能 
 * 在指定地址开始写入指定长度的数据,但是要确保地址不越界! buffer:数据存储区
 * input : buffer:数据存储区
		   write_addr:开始写入的地址(24bit)
		   len:要写入的字节数(最大65535)
 * return: none
 ************************************************************************/
void gd25q32c_write_nocheck(uint8_t* buffer,uint32_t write_addr,uint16_t len);void gd25q32c_write_page(uint8_t* buffer,uint32_t write_addr,uint16_t len);

/************************************************************************
 * function   : gd25q32c_write_page
 * Description: gd25q32c_write_page
 * SPI在一页(0~65535)内写入少于256个字节的数据
 * 在指定地址开始写入最大256字节的数据
 * input : buffer:数据存储区
		   write_addr:开始写入的地址(24bit)
		   len:要写入的字节数(最大256),该数不应该超过该页的剩余字节数!!!	 
 * return: none
 ************************************************************************/ 
void gd25q32c_write_page(uint8_t* buffer,uint32_t write_addr,uint16_t len);

/************************************************************************
 * function   : gd25q32c_release_flash
 * Description: gd25q32c_release_flash
 *  Release from Deep Power-Down 唤醒flash读不到ID的时候可能误操作进入掉电模式了
 * input : none
 * return: none
 ************************************************************************/
void gd25q32c_release_flash(void);

/************************************************************************
 * function   : gd25q32c_deep_power_down
 * Description: gd25q32c_deep_power_down
 *  深度低功耗模式
 * input : none
 * return: none
 ************************************************************************/
void gd25q32c_deep_power_down(void);


#endif

