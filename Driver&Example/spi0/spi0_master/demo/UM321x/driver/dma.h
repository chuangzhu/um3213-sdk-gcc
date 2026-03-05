/***********************************************************************
 * Copyright (c)  2017 - 2020, Unicmicro Co.,Ltd .
 * All rights reserved.
 * Filename    : dma.h
 * Description : dma head file
 * Author(s)   : will
 * version     : V1.0
 * Modify date : 2019-11-21
 ***********************************************************************/
#ifndef __DMA_H__
#define __DMA_H__

#include  "um321x.h"

#define DMA_NUMBER          			2

/**********DMA_EN************/
#define DMA_EN                          (uint32_t)(1<<0)

/***********CH_EN**********/
#define CH_EN(x)		     		 	(uint32_t)(1<<x)

/***********CH_EN_WE**********/
#define CH_EN_WE(x)		     		 	(uint32_t)(1<<(x+8))

/************ TT_FC **********/
#define DMA_MEM_TO_MEM                  (uint32_t)(0<<20)			//memory to memory
#define DMA_MEM_TO_PERIP                (uint32_t)(1<<20)			//memory to periphrie
#define DMA_PERIP_TO_MEM                (uint32_t)(2<<20)			//periphrie to memory
#define DMA_PERIP_TO_MEM                (uint32_t)(2<<20)			//memory to periphrie

/***********SRC_MSIZE**********/
#define DMA_SRC_MSIZE_1                 (uint32_t)(0<<14)			//Source Burst Transaction Length
#define DMA_SRC_MSIZE_4                 (uint32_t)(1<<14)			//0x0: 1 byte; 0x1: 4 byte; 0x2: 8 byte
#define DMA_SRC_MSIZE_8                 (uint32_t)(2<<14)	

/***********DST_MSIZE**********/
#define DMA_DST_MSIZE_1               	(uint32_t)(0<<11)			//Destination Burst Transaction Length
#define DMA_DST_MSIZE_4               	(uint32_t)(1<<11)			//0x0: 1 byte; 0x1: 4 byte; 0x2: 8 byte
#define DMA_DST_MSIZE_8               	(uint32_t)(2<<11)

/***********SINC**********/
#define DMA_SINC_INC		            (uint32_t)(0<<9)			//Source Addr Inc	
#define DMA_SINC_DEC		            (uint32_t)(1<<9)			//0x0: Increment; 0x1: Decrement; 0x2/0x3: No change	
#define DMA_SINC_NOC		            (uint32_t)(3<<9)			//0x0: Increment; 0x1: Decrement; 0x2/0x3: No change												
/***********DINC**********/																
#define DMA_DINC_INC		            (uint32_t)(0<<7)			//Destination Addr Inc	
#define DMA_DINC_DEC		            (uint32_t)(1<<7)			//0x0: Increment; 0x1: Decrement; 0x2/0x3: No change
#define DMA_DINC_NOC		            (uint32_t)(3<<7)			//0x0: Increment; 0x1: Decrement; 0x2/0x3: No change

/***********SRC_TR_WIDTH**********/	
#define DMA_SRC_TR_WIDTH_8             	(uint32_t)(0<<4)			//Source Transfer Width 
#define DMA_SRC_TR_WIDTH_16             (uint32_t)(1<<4)			//0x0: 8 bits; 0x1: 16 bits; 0x2: 32 bits
#define DMA_SRC_TR_WIDTH_32             (uint32_t)(2<<4)

/***********DST_TR_WIDTH**********/	
#define DMA_DST_TR_WIDTH_8             	(uint32_t)(0<<1)			//Destination Transfer Width
#define DMA_DST_TR_WIDTH_16             (uint32_t)(1<<1)			//0x0: 8 bits; 0x1: 16 bits; 0x2: 32 bits
#define DMA_DST_TR_WIDTH_32             (uint32_t)(2<<1)			

/***********INT_EN**********/
#define DMA_INT_EN		                (uint32_t)(1<<0)			//Enable interrupt


//0: hardware handshaking; 1: software handshaking
#define DMA_HW_HS_DST			         (uint32_t)(0<<10)
#define DMA_HW_HS_SRC			         (uint32_t)(0<<11)

//Handshaking interface polarity, 0: active high; 1: active low
#define DMA_SRC_HS_POLH			         (uint32_t)(0<<18)
#define DMA_DST_HS_POLH			         (uint32_t)(0<<19)

/*************FCMODE**************/
#define DMA_FCMODE_PREFETCH			     (uint32_t)(0<<0)			//Data pre-fetching is enable

/*************FIFO_MODE**************/
#define DMA_FIFO_MODE_SIMPLE		     (uint32_t)(0<<1)			//0: Single  1: half the FIFO depth
#define DMA_FIFO_MODE_HALF			     (uint32_t)(1<<1)

/*************PROTCTL**************/
#define DMA_PROTCTL					     (uint32_t)(0<<2)			//AHB HPROT[3:1]

/***********CH_PRIOR**********/
#define DMA_CH0_PRIOR					 (uint32_t)(0<<5)		
#define DMA_CH1_PRIOR					 (uint32_t)(1<<5)		

/*************DEST_PER**************/							//Destination handshaking number
#define DMA_DEST_PER_SPI0_TX			 (uint32_t)(0<<11)		//SPI0 TX
#define DMA_DEST_PER_SPI0_RX			 (uint32_t)(1<<11)		//SPI0 RX
#define DMA_DEST_PER_SPI1_TX			 (uint32_t)(2<<11)		//SPI1 TX
#define DMA_DEST_PER_SPI1_RX			 (uint32_t)(3<<11)		//SPI1 RX
#define DMA_DEST_PER_UART1_TX			 (uint32_t)(4<<11)		//UART1 TX
#define DMA_DEST_PER_UART1_RX			 (uint32_t)(5<<11)		//UART1 RX
#define DMA_DEST_PER_ADC_RX				 (uint32_t)(6<<11)		//ADC RX
#define DMA_DEST_PER_GPIOORGTIMER		 (uint32_t)(7<<11)		//GPIO0 or GTIMER interrupt singal

/*************SRC_PER**************/							//Source Handshaking number
#define DMA_SRC_PER_SPI0_TX				 (uint32_t)(0<<7)			//SPI0 TX
#define DMA_SRC_PER_SPI0_RX				 (uint32_t)(1<<7)			//SPI0 RX
#define DMA_SRC_PER_SPI1_TX				 (uint32_t)(2<<7)			//SPI1 TX
#define DMA_SRC_PER_SPI1_RX				 (uint32_t)(3<<7)			//SPI1 RX
#define DMA_SRC_PER_UART1_TX			 (uint32_t)(4<<7)			//UART1 TX
#define DMA_SRC_PER_UART1_RX			 (uint32_t)(5<<7)			//UART1 RX
#define DMA_SRC_PER_ADC_RX				 (uint32_t)(6<<7)			//ADC RX
#define DMA_SRC_PER_GPIOORGTIMER		 (uint32_t)(7<<7)			//GPIO0 or GTIMER interrupt singal


/*************MaskBlock***************/
#define MASKBLOCK(x)		     		 (uint32_t)(1<<x)

/*************MaskBlock_WE***************/
#define MASKBLOCK_WE(x)		     		 (uint32_t)(1<<(x+8))

extern volatile uint8_t flag_dma_end_int[DMA_NUMBER];

/************************************************************************
 * function   : dma_init
 * Description: dma initial
 * input : none
 * return: none
 ************************************************************************/
void dma_init(void);

 /************************************************************************
 * function   : dma_ch0_init
 * Description: dma ch0 initial
 * input : none
 * return: none
 ************************************************************************/
void dma_ch0_init(void);

 /************************************************************************
 * function   : dma_ch1_init
 * Description: dma ch1 initial
 * input : none
 * return: none
 ************************************************************************/
void dma_ch1_init(void);

 /************************************************************************
 * function   : dma_ch0_enable
 * Description: dma ch0 enable
 * input : 
 *         uint32_t dest_addr: destination address
 *         uint32_t src_addr: source address
 *  	   uint32_t length: data length, unit is byte
 * return: none
 ************************************************************************/
void dma_ch0_enable(uint32_t dest_addr, uint32_t src_addr, uint32_t length);

 /************************************************************************
 * function   : dma_ch1_enable
 * Description: dma ch1 enable
 * input : 
 *         uint32_t dest_addr: destination address
 *         uint32_t src_addr: source address
 *  	   uint32_t length: data length, unit is byte
 * return: none
 ************************************************************************/
void dma_ch1_enable(uint32_t dest_addr, uint32_t src_addr, uint32_t length);
#endif

