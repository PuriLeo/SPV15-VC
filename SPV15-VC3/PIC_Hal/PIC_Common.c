/*
 * @Description: 
 * @Version: 1.0
 * @Author: leo@purichip.com
 * @Date: 2026-02-07 00:13:12
 * @LastEditors: leo@purichip.com
 * @LastEditTime: 2026-02-07 01:27:53
 */

   /*C Lib*/
#include "stdint.h"

/*PL lib*/
#include  "kss.h"
#include  "msg.h"


#include "log.h"
#define LOG_TAG_CONST       NORM
#define LOG_TAG             "[PIC Common]"
#include "app_config.h"

/*PIC lib*/
#include "PIC_Common.h"

pic_timeout_t    SoftTimer[MAX_SOFT_TIMER_NUM];   //soft timer define,10ms tick timer base


/// @brief SoftTimer stop
/// @param index  soft Timer index
void SoftTimer_Stop(uint8_t index)
{
    if(index < MAX_SOFT_TIMER_NUM)
    {
        SoftTimer[index].cnt =0 ;
        SoftTimer[index].timeout_ms =0 ;
        SoftTimer[index].start_flag =0 ;
        SoftTimer[index].timeout_flag =0 ;
    }
}

/// @brief Soft Timer Start
/// @param index  soft Timer index
/// @param timeout_ms  soft timer timeout value,unit is ms
void SoftTimer_Start(uint8_t index,uint32_t timeout_ms)
{
    if(index < MAX_SOFT_TIMER_NUM)
    {
        SoftTimer[index].cnt =0 ;
        SoftTimer[index].timeout_ms =timeout_ms/10 ;   //10ms tick timer base
        SoftTimer[index].start_flag =1 ;
        SoftTimer[index].timeout_flag =0 ;
    }
}

uint32_t SoftTimer_Get_Remain_Time(uint8_t index)
{
    uint32_t remain_time =0 ;
    if(index < MAX_SOFT_TIMER_NUM)
    {
        if(SoftTimer[index].start_flag ==1)
        {
            remain_time = (SoftTimer[index].timeout_ms - SoftTimer[index].cnt)*10 ;   //10ms tick timer base
        }
    }
    return remain_time ;
}


uint32_t SoftTimer_IsTimeout(uint8_t index)
{
    uint32_t timeout_flag =0 ;
    if(index < MAX_SOFT_TIMER_NUM)
    {
        timeout_flag = SoftTimer[index].timeout_flag ;
    }
    return timeout_flag ;
}


void SoftTimer_Process(void)
{
    for(uint8_t i=0;i<MAX_SOFT_TIMER_NUM;i++)
    {
        if(SoftTimer[i].start_flag == 1)
        {
            SoftTimer[i].cnt++;
            if(SoftTimer[i].cnt >= SoftTimer[i].timeout_ms)
            {
                SoftTimer[i].start_flag =0 ;
                SoftTimer[i].cnt =0 ;
                SoftTimer[i].timeout_ms =0 ;
                SoftTimer[i].timeout_flag =1 ;
            }
        }
    }
}


