#include "iic.h"
//初始化IIC
void I2C_GPIO_Config(void)
{
	GPIO_InitTypeDef  GPIO_InitStructure; 
	RCC_APB2PeriphClockCmd(	RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOC, ENABLE );	
	/* Configure I2C1 pins: SCL and SDA */
	GPIO_InitStructure.GPIO_Pin =  GPIO_Pin_12;//SCL
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_OD;  
	GPIO_Init(GPIOC, &GPIO_InitStructure);
	
		
	GPIO_InitStructure.GPIO_Pin =  GPIO_Pin_11;//SDA
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_OD;  
	GPIO_Init(GPIOC, &GPIO_InitStructure);
	
	GPIO_SetBits(GPIOC,GPIO_Pin_12|GPIO_Pin_11); 
}

void I2C_delay(void)
{	
   u8 i=5; //这里可以优化速度，经测试最低到5还可以写入
   while(i) 
   { 
     i--; 
   } 
}

void I2C_delay_100us(u32 nCount)
{	
	volatile int i = 450;
    while(nCount) 
    { 
		nCount--; 
		for(; i; i--);
	} 
}

bool I2C_Start(void)
{
	SDA_H;
	SCL_H;
	I2C_delay();
	if(!SDA_read)
	{
		return false;	
	}
	SDA_L;
	I2C_delay();
	if(SDA_read)
	{
		return false;	
	}
	SDA_L;
	I2C_delay();
	return true;
}

void I2C_Stop(void)
{
	SCL_L;
	I2C_delay();
	SDA_L;
	I2C_delay();
	SCL_H;
	I2C_delay();
	SDA_H;
	I2C_delay();
}

void I2C_Ack(void)
{	
	SCL_L;
	I2C_delay();
	SDA_L;
	I2C_delay();
	SCL_H;
	I2C_delay();
	SCL_L;
	I2C_delay();
}

void I2C_NoAck(void)
{	
	SCL_L;
	I2C_delay();
	SDA_H;
	I2C_delay();
	SCL_H;
	I2C_delay();
	SCL_L;
	I2C_delay();
}

bool I2C_WaitAck(void) 	 //返回为=1有ACK,=0无ACK
{
	SCL_L;
	I2C_delay();
	SDA_H;			
	I2C_delay();
	SCL_H;
	I2C_delay();
	if(SDA_read)
	{
      SCL_L;
      return false;
	}
	SCL_L;
	return true;
}

void I2C_SendByte(u8 SendByte) //数据从高位到低位//
{
    u8 i=8;
    while(i--)
    {
        SCL_L;
        I2C_delay();
      if(SendByte&0x80)
        SDA_H;  
      else 
        SDA_L;   
        SendByte<<=1;
        I2C_delay();
		SCL_H;
        I2C_delay();
    }
    SCL_L;
}

u8 I2C_ReceiveByte(void) //数据从高位到低位//
{ 
    u8 i=8;
    u8 ReceiveByte=0;

    SDA_H;				
    while(i--)
    {
      ReceiveByte<<=1;      
      SCL_L;
      I2C_delay();
	  SCL_H;
      I2C_delay();	
      if(SDA_read)
      {
        ReceiveByte|=0x01;
      }
    }
    SCL_L;

    return ReceiveByte;
}


//写入1字节数据       待写入数据    待写入地址      器件类型
bool I2C_WriteByte(u8 SendByte, u16 WriteAddress, u8 DeviceAddress)
{		
    if(!I2C_Start())return false;
    I2C_SendByte(DeviceAddress);//I2C_SendByte(((WriteAddress & 0x0700) >>7) | DeviceAddress & 0xFFFE);//设置高起始地址+设备地址
    if(!I2C_WaitAck())
			{
				I2C_Stop(); 
				return false;
			}
    I2C_SendByte(WriteAddress);//I2C_SendByte((u8)(WriteAddress & 0x00FF));   //设置低起始地址  
    I2C_WaitAck();	
    I2C_SendByte(SendByte);
    I2C_WaitAck();   
    I2C_Stop(); 
    return true;
}

//读出1串数据       存放读出数据  待读出长度     带读出地址       器件类型
bool I2C_ReadByte(u8* pBuffer,u8 length,u16 ReadAddress,u8 DeviceAddress)
{		
    if(!I2C_Start())
	{
		return false;
	}
    I2C_SendByte(DeviceAddress);
  if(!I2C_WaitAck())
	{
		I2C_Stop(); 
		return false;
	}
    I2C_SendByte(ReadAddress); 
    I2C_WaitAck();
    I2C_Start();
    I2C_SendByte(DeviceAddress|0x0001);
    I2C_WaitAck();
//    I2C_delay_100us(300);
    while(length)
    {
      *pBuffer = I2C_ReceiveByte();
      if(length == 1)
	  {
		  I2C_NoAck();
	  }
      else
	  {
		  I2C_Ack(); 
	  }
      pBuffer++;
      length--;
    }
    I2C_Stop();
    return true;
}

