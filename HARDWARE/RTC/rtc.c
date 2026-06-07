#include "rtc.h"

// 自午夜(00:00:00)开始的秒数
volatile u32 g_rtc_sec_counter = 0;

// 闹钟设置
Alarm_TypeDef g_alarm = {8, 0, 0};    // 默认闹钟 08:00, 关闭

// 闹钟触发标志
volatile u8 g_alarm_triggered = 0;

// 获取当前时间(从秒数转换)
void RTC_GetTime(RTC_TimeTypeDef *t)
{
    u32 secs = g_rtc_sec_counter;
    t->hour = secs / 3600;
    t->min  = (secs % 3600) / 60;
    t->sec  = secs % 60;
}

// 设置当前时间(时、分、秒)
void RTC_SetTime(u8 hour, u8 min, u8 sec)
{
    g_rtc_sec_counter = (u32)hour * 3600 + (u32)min * 60 + sec;
}

// 从秒数设置时间
void RTC_SetTimeFromCounter(u32 sec)
{
    g_rtc_sec_counter = sec % 86400;   // 限制在一天内
}

// TIM3中断中每秒调用一次
void RTC_SecondTick(void)
{
    g_rtc_sec_counter++;
    if (g_rtc_sec_counter >= 86400) {  // 24*3600 = 86400
        g_rtc_sec_counter = 0;         // 过午夜自动回零
    }
}

// 设置闹钟
// hour: 时(0-23), min: 分(0-59), enable: 0-关闭, 1-开启
void Alarm_Set(u8 hour, u8 min, u8 enable)
{
    g_alarm.hour   = hour;
    g_alarm.min    = min;
    g_alarm.enable = enable;
}

// 检查闹钟是否触发(在main循环中调用)
void Alarm_Check(void)
{
    if (!g_alarm.enable || g_alarm_triggered) return;

    RTC_TimeTypeDef t;
    RTC_GetTime(&t);

    // 到达闹钟时间且秒数为0(1分钟内只触发一次)
    if (t.hour == g_alarm.hour && t.min == g_alarm.min && t.sec == 0) {
        g_alarm_triggered = 1;
    }
}

// 停止闹钟(按键关闭)
void Alarm_Stop(void)
{
    g_alarm_triggered = 0;
}

// 初始化RTC(默认时间 12:00:00)
void RTC_Init(void)
{
    RTC_SetTime(12, 0, 0);
}
