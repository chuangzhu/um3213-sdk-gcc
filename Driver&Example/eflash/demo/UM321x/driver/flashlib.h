/***********************************************************************
 * Copyright (c)  2017 - 2020, Unicmicro Co.,Ltd .
 * All rights reserved.
 * Filename    : lib.b
 * Description : lib header file
 * Author(s)   : Dan
 * version     : V1.0
 * Modify date : 2020-4-8
 ***********************************************************************/
#ifndef __FLASHLIB_H__
#define __FLASHLIB_H__

#include  "um321x.h"

#define EFlashMainBaseAddr			(0x00000000)
#define PAGE_SIZE                   512

#define eflash_read_word(addr)      (*(volatile uint32_t *)(addr))      //read by word
#define eflash_read_halfword(addr)  (*(volatile uint16_t *)(addr))      //read by half word
#define eflash_read_byte(addr)      (*(volatile uint8_t *)(addr))       //read by byte
/************************************************************************
 * function   : eflash_init
 * Description: eflash initialization function
 * input : cpu_mhz
 * return: none
 ************************************************************************/
void eflash_init(uint32_t cpu_hz);

/************************************************************************
 * function   : eflash_erase_page
 * Description: erase the eflash memory of specific page
 * input : page_addr
 * return: 
 *          1 : eflash erase page success
 *			0 : eflash erase page  fail
 ************************************************************************/
uint8_t eflash_erase_page(uint32_t page_addr);

/************************************************************************
 * function   : eflash_rewrite_byte
 * Description: rewrite byte to eflash memory
 * input : addr, value
 * return: none
 ************************************************************************/
uint8_t eflash_rewrite_word(uint32_t addr, uint32_t value);

/************************************************************************
 * function   : eflash_write_word
 * Description: write word to eflash memory
 * input : addr, value
 * return: 
 *          1 : eflash_write_word success
 *			0 : eflash_write_word fail
 ************************************************************************/
uint8_t eflash_write_word(uint32_t addr,uint32_t value);

/************************************************************************
 * function   : eflash_write_halfword
 * Description: write halfword to eflash memory
 * input : addr, value
 * return: none
 ************************************************************************/
uint8_t eflash_write_halfword(uint32_t addr,uint16_t value);

/************************************************************************
 * function   : eflash_write_byte
 * Description: write byte to eflash memory
 * input : addr, value
 * return: none
 ************************************************************************/
uint8_t eflash_write_byte(uint32_t addr,uint8_t value);
/************************************************************************
 * function   : read_sequence
 * Description: read unique SN£¨16bytes£©
 * input :
 *         uint8_t * buff£ºSN buff pointer 
 * return: 0£ºCRC pass£¬ 
           1£ºCRC fail
 ************************************************************************/
 uint16_t read_sequence(uint8_t *buff);
 /************************************************************************
 * function   : read_UID
 * Description: read_UID£¨8bytes£©
 * input :
 *         uint8_t * buff£ºUID buff pointer
 * return: 0£ºCRC pass£¬ 
           1£ºCRC fail
 ************************************************************************/

uint16_t read_UID(uint8_t *buff);
#endif
