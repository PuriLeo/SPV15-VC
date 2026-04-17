/*
 * @Description: 
 * @Version: 1.0
 * @Author: leo@purichip.com
 * @Date: 2026-03-07 00:11:07
 * @LastEditors: leo@purichip.com
 * @LastEditTime: 2026-03-21 00:55:13
 */


 /*C Lib*/
#include "stdint.h"

/*PL lib*/
#include  "kss.h"
#include  "msg.h"


#include "log.h"
#define LOG_TAG_CONST       NORM
#define LOG_TAG             "[TIMER HAL]"
#include "app_config.h"

/*PIC lib*/

#include "timer_hal.h"
#include "PIC_HalHeader.h"



int User_Timer_Init(uint8_t timer_id, uint32_t us)
{
    
    if(timer_id > 1) return 0 ; //TIMER通道号参数范围0-1

    uint16_t  cnt =    160 * us / 32 ; //根据定时器时钟频率和分频计算计数值，时钟频率160MHZ，分频32

     // timer频率 = 时钟频率/分频/计数值
    timer_init_parameter_t timer_param;
    timer_param.mode = TIMER_Timer_Single_Mode;
    if(timer_id == 0)
    {
        timer_param.trigger_pin = 29; //timer0_run
    }
    else
    {
        timer_param.trigger_pin = 30; //timer1_run
    }

     
    timer_param.trigger_pin_debounce = TIMER_Debounce_2CYCLE;
    timer_param.trigger_type = TIMER_Overflow_IT;
    timer_param.pridiv = 32; //分频
    timer_param.counter = cnt; //计数值

    if(timer_get_state(timer_id) == TIMER_State_Running)
    {
        timer_abort(timer_id);
    }
    timer_clock_set(timer_id,TIMER_Clock_OSCCORE); //时钟160MHZ
    timer_deinit(timer_id);
    timer_init(timer_id,&timer_param);
    timer_irq_enable(timer_id,TIMER_Overflow_IT);

     //hwi_install(IRQ_Source_TIMER,timer1_irq_entry,IRQ_Priority_6);
    //timer_start(timer_id);    


    return 1;

}



int User_Timer_Reset(uint8_t timer_id)
{
    
    int sta = timer_get_state(PLUSE_TIMER_ID);
    //log_info("timer state is %d\r\n",sta);
    if( sta == TIMER_State_Running)
    {
        timer_restart(PLUSE_TIMER_ID);  //重启定时器，重新计时
    }
    else 
    {
        timer_start(PLUSE_TIMER_ID);  //启动定时器，开始计时
    }
    return sta;
}