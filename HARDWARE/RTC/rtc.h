#ifndef __RTC_H
#define __RTC_H
#include "sys.h"

// 时间结构体
typedef struct {
    u8 hour;
    u8 min;
    u8 sec;
} RTC_TimeTypeDef;

// 闹钟结构体
typedef struct {
    u8 hour;
    u8 min;
    u8 enable;   // 0-关闭, 1-开启
} Alarm_TypeDef;

// 状态变量
extern volatile u32 g_rtc_sec_counter;    // 自午夜0点开始的秒数
extern Alarm_TypeDef g_alarm;             // 闹钟设置
extern volatile u8 g_alarm_triggered;     // 闹钟触发标志

// RTC 函数
void RTC_Init(void);                      // 初始化RTC(默认时间12:00:00)
void RTC_GetTime(RTC_TimeTypeDef *t);     // 获取当前时间
void RTC_SetTime(u8 hour, u8 min, u8 sec);// 设置当前时间
void RTC_SecondTick(void);                // 每秒调用一次(TIM3中断中调用)
void RTC_SetTimeFromCounter(u32 sec);     // 从秒数设置时间(用于校准)

// 闹钟函数
void Alarm_Set(u8 hour, u8 min, u8 enable);   // 设置闹钟
void Alarm_Check(void);                        // 检查闹钟是否触发
void Alarm_Stop(void);                         // 停止闹钟响铃

#endif
