/***********************************************************************
 * Copyright (c)  2017 - 2020, Unicmicro Co.,Ltd .
 * All rights reserved.
 * Filename    : GD25Q32.c
 * Description : GD25Q32 source file
 * Author(s)   : Neil
 * version     : V1.0
 * Modify date : 2019-04-10
 ***********************************************************************/
 #include "gd25q32c.h"

 
/************************************************************************
 * function   : spi_flash_read_device_id
 * Description: spi_flash_read_device_id
 * input : none
 * return: manufacture_id
 ************************************************************************/
uint32_t spi_flash_read_device_id(void)
{
	uint32_t manufacture_id = 0;
	
	spi0_cs0_enable();   									//使能spi
	spi0_write_read_byte(0x90);
	spi0_write_read_byte(0x00);
	spi0_write_read_byte(0x00);
	spi0_write_read_byte(0x00);
	manufacture_id |= spi0_write_read_byte(DUMY_BYTE) << 8;
	manufacture_id |= spi0_write_read_byte(DUMY_BYTE);  	//厂商ID c815

	spi0_cs0_disable();										//失能spi
	return manufacture_id;
}


/************************************************************************
 * function   : spi_flash_read_id
 * Description: spi_flash_read_id
 *读取芯片信号ID
 * input : none
 * return: flash_id
 ************************************************************************/
uint32_t spi_flash_read_id(void)
{
	uint32_t flash_id = 0, Temp0 = 0, Temp1 = 0, Temp2 = 0;
	
	spi0_cs0_enable();									//使能spi
	spi0_write_read_byte(0x9F);
	Temp0 = spi0_write_read_byte(DUMY_BYTE);
	Temp1 = spi0_write_read_byte(DUMY_BYTE);
	Temp2 = spi0_write_read_byte(DUMY_BYTE);

	spi0_cs0_disable();									//失能spi
	flash_id = (Temp0 << 16) | (Temp1 << 8) | Temp2;    //型号ID:c84016
	return flash_id;
}


/************************************************************************
 * function   : erase_flash_sector
 * Description: erase_flash_sector
 * 擦除芯片扇区
 * input : erase_add
 * return: none
 ************************************************************************/
void erase_flash_sector(uint32_t erase_add)
{
	flash_write_enable();
	wait_no_busy();
	spi0_cs0_enable();
	spi0_write_read_byte(SECTOR_ERASE);
	spi0_write_read_byte((erase_add&0xFF0000)>>16); 	//high
	spi0_write_read_byte((erase_add&0xFF00)>>8);   		//midle
	spi0_write_read_byte(erase_add&0xFF);    			//low
	spi0_cs0_disable();				    
	wait_no_busy();
}
 

/************************************************************************
 * function   : flash_write_enable
 * Description: flash_write_enable
 * 对flash写使能
 * input : none
 * return: none
 ************************************************************************/
void flash_write_enable(void)
{
	spi0_cs0_enable();
	spi0_write_read_byte(WRITE_ENABLE);
	spi0_cs0_disable();		
}


/************************************************************************
 * function   : wait_flash_idle
 * Description: wait_flash_idle
 * wait flash not in write/erase/read mode
 * input : none
 * return: Flash_status
 ************************************************************************/
uint32_t wait_flash_idle(void)
{
	uint32_t Flash_status;
    spi0_cs0_enable();
	spi0_write_read_byte(READ_FLASH_STATUS);
	Flash_status=spi0_write_read_byte(DUMY_BYTE);
	spi0_cs0_disable();	
	return  Flash_status;	
}

/************************************************************************
 * function   : wait_no_busy
 * Description: wait_no_busy
 * wait_no_busy
 * input : none
 * return: none
 ************************************************************************/
void wait_no_busy(void)
{
  while((wait_flash_idle()&(1<<0))==0x1);    		// 等待为0
}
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
uint8_t gd25q32c_buffer[4096];		 
void gd25q32c_write(uint8_t* buffer,uint32_t write_addr,uint16_t len)   
{ 
	uint32_t secpos;
	uint16_t secoff;
	uint16_t secremain;	   
 	uint16_t i;    
	uint8_t * GD25Q32C_BUF;	  
   	GD25Q32C_BUF=gd25q32c_buffer;	     
 	secpos = write_addr/4096;//扇区地址  
	secoff = write_addr%4096;//在扇区内的偏移
	secremain=4096-secoff;//扇区剩余空间大小   

 	if(len <= secremain)secremain= len;//不大于4096个字节
	while(1) 
	{	
		gd25q32c_read(GD25Q32C_BUF,secpos*4096,4096);//读出整个扇区的内容
		for(i=0;i<secremain;i++)//校验数据
		{
			if(GD25Q32C_BUF[secoff+i]!=0XFF)break;//需要擦除  	  
		}
		if(i<secremain)//需要擦除
		{
			erase_flash_sector(secpos);		//擦除这个扇区
			for(i=0;i<secremain;i++)	   		//复制
			{
				GD25Q32C_BUF[i+secoff]=buffer[i];	  
			}
			gd25q32c_write_nocheck(GD25Q32C_BUF,secpos*4096,4096);//写入整个扇区  

		}else gd25q32c_write_nocheck(buffer,write_addr,secremain);//写已经擦除了的,直接写入扇区剩余区间. 				   
		if(len==secremain)break;//写入结束了
		else//写入未结束
		{
			secpos++;//扇区地址增1
			secoff=0;//偏移位置为0 	 

		   	buffer+=secremain;  				//指针偏移
			write_addr+=secremain;				//写地址偏移	   
		   	len-=secremain;			//字节数递减
			if(len>4096)secremain=4096;//下一个扇区还是写不完
			else secremain = len;		//下一个扇区可以写完了
		}	 
	};	 
}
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
void gd25q32c_read(uint8_t* buffer,uint32_t read_addr,uint16_t len)   
{ 
 	uint16_t i;   										    
	spi0_cs0_enable();                            	//使能器件   
    spi0_write_read_byte(READ_DATA_BYTES);         	//发送读取命令   
    spi0_write_read_byte((uint8_t)((read_addr)>>16));  	//发送24bit地址    
    spi0_write_read_byte((uint8_t)((read_addr)>>8));   
    spi0_write_read_byte((uint8_t)read_addr);   
    for(i=0;i<len;i++)
	{ 
        buffer[i]=spi0_write_read_byte(0XFF);   	//循环读数  
    }
	spi0_cs0_disable();  				    	      
}  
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
void gd25q32c_write_nocheck(uint8_t* buffer,uint32_t write_addr,uint16_t len)   
{ 			 		 
	uint16_t pageremain;	   
	pageremain=256-write_addr%256; //单页剩余的字节数		 	    
	if(len <= pageremain)pageremain = len;//不大于256个字节
	while(1)
	{	   
		gd25q32c_write_page(buffer,write_addr,pageremain);
		if(len == pageremain)break;//写入结束了
	 	else //NumByteToWrite>pageremain
		{
			buffer+=pageremain;
			write_addr+=pageremain;	

			len-=pageremain;			  //减去已经写入了的字节数
			if(len>256)pageremain=256; //一次可以写入256个字节
			else pageremain=len; 	  //不够256个字节了
		}
	};	    
} 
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
void gd25q32c_write_page(uint8_t* buffer,uint32_t write_addr,uint16_t len)
{
 	uint16_t i;  
    flash_write_enable();                  	//SET WEL 
	spi0_cs0_enable();                            	//使能器件   
    spi0_write_read_byte(PAGE_PROGRAM);      	//发送写页命令   
    spi0_write_read_byte((uint8_t)((write_addr)>>16)); 	//发送24bit地址    
    spi0_write_read_byte((uint8_t)((write_addr)>>8));   
    spi0_write_read_byte((uint8_t)write_addr);   
    for(i=0;i<len;i++)spi0_write_read_byte(buffer[i]);//循环写数  
	spi0_cs0_disable();                            	//取消片选 
	wait_no_busy();					   		//等待写入结束
} 

/************************************************************************
 * function   : gd25q32c_release_flash
 * Description: gd25q32c_release_flash
 *  Release from Deep Power-Down 唤醒flash读不到ID的时候可能误操作进入掉电模式了
 * input : none
 * return: none
 ************************************************************************/
void gd25q32c_release_flash(void)
{
	spi0_cs0_enable();
	spi0_write_read_byte(RELEASE_FROM_DEEP_POWER_DOWN);
	spi0_cs0_disable();

}

/************************************************************************
 * function   : gd25q32c_deep_power_down
 * Description: gd25q32c_deep_power_down
 *  Release from gd25q32c_deep_power_down唤醒flash读不到ID的时候可能误操作进入掉电模式了
 * input : none
 * return: none
 ************************************************************************/
void gd25q32c_deep_power_down(void)
{
	
	spi0_cs0_enable();
	spi0_write_read_byte(DEEP_POWER_DOWN);
	spi0_cs0_disable();
	
}
