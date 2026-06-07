#include "iic.h"
#include "ls981x.h"
#include "usart.h"
#include "delay.h"

void ls981x_init(void)
{   
	printf("\r\n ls981x init\r\n");
uint8_t reg_value=0;
	uint8_t regs[22] =  {0x10,0x15,0x62,0x63,0x29,0x19,0x1b,LS981X_WCRTL_REG,LS981X_LIGHT_AWT_REG,
        LS981X_LIGHT_AITL_REG,LS981X_LIGHT_AITH_REG,LS981X_LIGHT_AGAIN_REG,LS981X_LIGHT_DGAIN_REG,
        LS981X_PROX_INT1EN_REG,LS981X_PROX_INT2EN_REG,
        LS981X_PROX_PWT_REG,LS981X_PROX_PGAIN_REG,LS981X_PROX_PPULSE_REG,LS981X_PROX_PIT_REG,
        LS981X_PROX_PDRV_REG,LS981X_PROX_PCTRL1_REG,LS981X_PROX_PCTRL3_REG};
    
	uint8_t value[22] = {0x23,0x01,0x0d,0x01,0x51,0x4c,0x4a,LS981X_WCRTL_VALUE,LS981X_LIGHT_AWT_VALUE,
        LS981X_LIGHT_AITL_VALUE,LS981X_LIGHT_AITH_VALUE,LS981X_LIGHT_AGAIN_VALUE,LS981X_LIGHT_DGAIN_VALUE,
        LS981X_PROX_INT1EN_VALUE,LS981X_PROX_INT2EN_VALUE,
        LS981X_PROX_PWT_VALUE,LS981X_PROX_PGAIN_VALUE,LS981X_PROX_PPULSE_VALUE,LS981X_PROX_PIT_VALUE,
        LS981X_PROX_PDRV_VALUE,LS981X_PROX_PCTRL1_VALUE,LS981X_PROX_PCTRL3_VALUE};
	uint8_t i = 0;
				
	I2C_WriteByte(0x80 , 0x02,0xA8);
	delay_ms(50);		
	for(i = 0;i< sizeof(regs);i++)
	{
		I2C_WriteByte(value[i] , regs[i],0xA8);
	}
	I2C_WriteByte(0x67, 0x00,0xA8);
	/*delay_ms(100);
		for(i = 0;i< sizeof(regs);i++)
	{
		I2C_ReadByte(&reg_value ,1, regs[i],0xA8);
		printf("\r\n ls981x init read reg[%x] : %x \r\n",regs[i],reg_value);
	}
		I2C_ReadByte(&reg_value ,1, 0x00,0xA8);
		printf("\r\n ls981x init read reg[00] : %x \r\n",reg_value);
				*/
}

bool ls981x_Get_PS(u16* val)
{
	u8 Data_h[1],Data_l[1];

	I2C_ReadByte(Data_l, 1, LS981X_PROX_RAW_REG_L, 0xA8);
	I2C_ReadByte(Data_h, 1, LS981X_PROX_RAW_REG_H, 0xA8);
	
	*val = Data_l[0] |(Data_h[0]<<8);
	printf("\r\n ls981x init read ps : %d  ,%d,%d \r\n",*val,Data_h[0],Data_l[0]);
	
  return(true);
}
bool ls981x_Get_ALS(u32* val)
{
	u8 Data[2];
	I2C_ReadByte(&Data[1], 1, LS981X_LIGHT_RAW_REG_L, 0xA8);
	I2C_ReadByte(&Data[0], 1, LS981X_LIGHT_RAW_REG_H, 0xA8);
	*val = Data[0] | ((Data[1])<<8);
	
  return(true);
}



