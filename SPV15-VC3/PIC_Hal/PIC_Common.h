/*
 * @Description: 
 * @Version: 1.0
 * @Author: leo@purichip.com
 * @Date: 2026-02-07 00:13:22
 * @LastEditors: leo@purichip.com
 * @LastEditTime: 2026-02-09 15:06:06
 */
#ifndef __PIC_COMMON_H__
#define __PIC_COMMON_H__


typedef struct 
{
     
    uint32_t  cnt ;
    uint32_t  start_flag ;
    uint32_t  timeout_ms ;
    uint32_t  timeout_flag ;
    

} pic_timeout_t;


#define  MAX_SOFT_TIMER_NUM    3


void SoftTimer_Stop(uint8_t index);
void SoftTimer_Start(uint8_t index,uint32_t timeout_ms);
uint32_t SoftTimer_IsTimeout(uint8_t index);
uint32_t SoftTimer_Get_Remain_Time(uint8_t index);
void SoftTimer_Process(void);





#endif /* __PIC_COMMON_H__ */
