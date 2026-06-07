#ifndef __LS981X__H__
#define __LS981X__H__
#endif
#include "sys.h"
#include "iic.h"
/****************register list****************/
    
#define LS981X_ENABLE_REG               0x00
#define LS981X_WCRTL_REG                0x01
#define LS981X_RESET_REG                0x02
#define LS981X_PROX_INT1EN_REG          0x04
#define LS981X_PROX_INT2EN_REG          0x05
#define LS981X_LIGHT_ILTL_REG           0X08
#define LS981X_LIGHT_ILTH_REG           0X09
#define LS981X_LIGHT_IHTL_REG           0X0A
#define LS981X_LIGHT_IHTH_REG           0X0B
#define LS981X_PROX_PILTL_REG           0x0C
#define LS981X_PROX_PILTH_REG           0x0D
#define LS981X_PROX_PIHTL_REG           0x0E
#define LS981X_PROX_PIHTH_REG           0x0F
#define LS981X_LIGHT_AWT_REG            0x11
#define LS981X_LIGHT_AITL_REG           0x12
#define LS981X_LIGHT_AITH_REG           0x13
#define LS981X_LIGHT_AGAIN_REG          0x16
#define LS981X_LIGHT_DGAIN_REG          0x17
#define LS981X_PROX_PWT_REG             0x1D
#define LS981X_PROX_PIT_REG             0x1E
#define LS981X_PROX_PCTRL1_REG          0x1F
#define LS981X_PROX_PCTRL3_REG          0x21
#define LS981X_PROX_PGAIN_REG           0x22
#define LS981X_PROX_PDRV_REG            0x23
#define LS981X_PROX_PPULSE_REG          0x24
#define LS981X_PROX_PXTALKL_REG         0x25
#define LS981X_PROX_PXTALKH_REG         0x26
#define LS981X_DATA_STATUS_REG          0x2C
#define LS981X_INT_STATUS_REG           0x2D
#define LS981X_LIGHT_RAW_REG_L          0x2F
#define LS981X_LIGHT_RAW_REG_H          0x30
#define LS981X_IR_RAW_REG_L             0x31
#define LS981X_IR_RAW_REG_H             0x32
#define LS981X_PROX_RAW_REG_L           0x33
#define LS981X_PROX_RAW_REG_H           0x34
#define LS981X_PA_RAW_REG_L             0x35
#define LS981X_PA_RAW_REG_H             0x36
#define LS981X_CHECK_ID_REG             0x72
#define LS981X_CHECK_ID_DATA            0x61
    
    /*********************************************
    * Register control                           *
    *********************************************/
#define LS981X_RESET_VALUE              0x80
#define LS981X_WCRTL_VALUE              0x05
    
#define LS981X_LIGHT_ENABLE_VALUE       0x63
#define LS981X_PROX_ENABLE_VALUE        0x64
#define LS981X_LIGHT_DISABLE_VALUE      0x64
#define LS981X_PROX_DISABLE_VALUE       0x63
    

#define LS981X_LIGHT_AWT_VALUE          0x3F
#define LS981X_LIGHT_AITL_VALUE         0xFF
#define LS981X_LIGHT_AITH_VALUE         0x1F
#define LS981X_LIGHT_AGAIN_VALUE        0x77
#define LS981X_LIGHT_DGAIN_VALUE        0x55
    
#define LS981X_LIGHT_DATA_STATUS_VALUE  0x02
#define LS981X_PROX_DATA_STATUS_VALUE   0x08
#define LS981X_PROX_INT1EN_VALUE        0x0A
#define LS981X_PROX_INT2EN_VALUE        0xCC
#define LS981X_PROX_PWT_VALUE           0x2F
#define LS981X_PROX_PGAIN_VALUE         0x66
#define LS981X_PROX_PPULSE_VALUE        0x03
#define LS981X_PROX_PIT_VALUE           0x38
#define LS981X_PROX_PDRV_VALUE          0x3B
#define LS981X_PROX_PCTRL1_VALUE        0x06
#define LS981X_PROX_PCTRL3_VALUE        0x07
#define LS981X_PROX_PAVERG_VALUE        0x07
#define LS981X_PROX_PXTALKH_VALUE       0x00
#define LS981X_PROX_PXTALKL_VALUE       0x00
#define LS981X_IFLAG_P_H                0x80
#define LS981X_IFLAG_P_L                0x40
#define LS981X_PS_DATA_READY            0x08



bool ls981x_Get_ALS(u32* val);
bool ls981x_Get_PS(u16* val);
void ls981x_init();



