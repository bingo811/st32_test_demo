#ifndef __IIC_H
#define __IIC_H
#include "sys.h"
#include "delay.h"
#include "stdbool.h"

   	   		   
//IO方向设置
#define SDA_IN()  {GPIOC->CRH&=0XFFFF0FFF;GPIOC->CRH|=8<<8;}
#define SDA_OUT() {GPIOC->CRH&=0XFFFF0FFF;GPIOC->CRH|=3<<8;}

////IO操作函数	 
//#define IIC_SCL    PAout(1) //SCL
//#define IIC_SDA    PAout(0) //SDA	 
//#define READ_SDA   PAin(0)  //输入SDA 


#define	SCL_H	GPIOC->BSRR = GPIO_Pin_12
#define	SCL_L	GPIOC->BRR = GPIO_Pin_12

//#define	SCL_H	GPIO_SetBits(GPIOA,GPIO_Pin_1)
//#define	SCL_L	GPIO_ResetBits(GPIOA,GPIO_Pin_1) 

#define	SDA_H	GPIOC->BSRR = GPIO_Pin_11
#define	SDA_L	GPIOC->BRR = GPIO_Pin_11

//#define	SDA_H	GPIO_SetBits(GPIOA,GPIO_Pin_2)
//#define	SDA_L	GPIO_ResetBits(GPIOA,GPIO_Pin_2)


#define SCL_read      GPIOC->IDR  & GPIO_Pin_12
#define SDA_read      GPIOC->IDR  & GPIO_Pin_11

void I2C_GPIO_Config(void);
void I2C_delay(void);
void I2C_delay_100us(u32 nCount);
bool I2C_Start(void);
void I2C_Stop(void);
void I2C_Ack(void);
void I2C_NoAck(void);
bool I2C_WaitAck(void);
void I2C_SendByte(u8 SendByte);
u8   I2C_ReceiveByte(void);
bool I2C_WriteByte(u8 SendByte, u16 WriteAddress, u8 DeviceAddress);
bool I2C_ReadByte(u8* pBuffer,u8 length,u16 ReadAddress,u8 DeviceAddress);

#endif
















