/***********************************************************************
 * Copyright (c)  2017 - 2020, Unicmicro Co.,Ltd .
 * All rights reserved.
 * Filename    : dma.c
 * Description : dma driver source file
 * Author(s)   : Dan
 * version     : V1.0
 * Modify date : 2019-04-21
 ***********************************************************************/
 #include  "dma.h"

volatile uint8_t flag_dma_end_int[DMA_NUMBER] = { 0 };
 /************************************************************************
 * function   : DMA_IRQHandler
 * Description: dma interrupt handling
 * input : none
 * return: none
 ************************************************************************/
 void DMA_IRQHandler(void)
 {
	uint8_t i;

	for(i = 0; i < DMA_NUMBER; i++)
	{
		if((REG_DMA_RAWBLOCK & (0x01 << i)) == (0x01 << i)) //CH0/CH1
		{
			REG_DMA_CLEARBLOCK = (0x01 << i);
			flag_dma_end_int[i] = 1;
		}
	}
 }
 
 /************************************************************************
 * function   : dma_init
 * Description: dma initial
 * input : none
 * return: none
 ************************************************************************/
void dma_init(void)
{
	/******DMA clk init, module reset*******/
	REG_SCU_PERICLKEN |= (1<<22);		//开DMA时钟使能	
	REG_SCU_PERIRESET |= (1<<22);		//DMA正常工作
	
	//Enable interrupt 
	NVIC_ClearPendingIRQ(DMA_IRQn);
    NVIC_EnableIRQ(DMA_IRQn);
}

/************************************************************************
 * function   : dma_transfer
 * Description: dma transfer data
 * input :
 *         uint8_t channel_index: DMA channel index , 0/1
 *         uint32_t dest_addr: destination address
 *         uint32_t src_addr: source address
 *  	   uint32_t length: data length, unit is byte
 * return: none
 ************************************************************************/
void dma_transfer(uint8_t channel_index, uint32_t dest_addr, uint32_t src_addr, uint32_t length)
{
	REG_DMA_CTLL(channel_index) &= ~(0xffffffff<<0);
	REG_DMA_CTLH(channel_index) &= ~(0xffffffff<<0);
	REG_DMA_CFGL(channel_index) &= ~(0xffffffff<<0);
	REG_DMA_CFGH(channel_index) &= ~(0xffffffff<<0);
	/***********源数据地址******************/				//注：FLASH仅可作为源地址
	REG_DMA_SAR(channel_index) = (uint32_t)src_addr;	
	/**************目标地址*****************/						
	REG_DMA_DAR(channel_index) = (uint32_t)dest_addr;
	
	REG_DMA_CTLL(channel_index) = 	(DMA_INT_EN | DMA_DST_TR_WIDTH_32 | DMA_SRC_TR_WIDTH_32\
									| DMA_DINC_INC | DMA_SINC_INC | DMA_DST_MSIZE_8\
									| DMA_SRC_MSIZE_8 | DMA_MEM_TO_MEM);
	//BLOCK_TS	
	REG_DMA_CTLH(channel_index) |= length;
	
	REG_DMA_CFGL(channel_index) |= ( DMA_HW_HS_DST | DMA_HW_HS_DST\
									| DMA_SRC_HS_POLH | DMA_SRC_HS_POLH);
	
	REG_DMA_CFGH(channel_index) |= (DMA_FCMODE_PREFETCH | DMA_FIFO_MODE_HALF\
									| DMA_PROTCTL | DMA_SRC_PER_SPI0_TX | DMA_DEST_PER_SPI0_TX);

    //Enable DMA and block interrupt at LAST!!! 
	REG_DMA_MASKBLOCK |= MASKBLOCK(channel_index) | MASKBLOCK_WE(channel_index);
	REG_DMA_DMACFG |= DMA_EN;

    //enable dma channel_index
	REG_DMA_CHEN |= (CH_EN(channel_index) | CH_EN_WE(channel_index));	
	
}
