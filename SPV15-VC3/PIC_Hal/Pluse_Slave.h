/*
 * @Description: 
 * @Version: 1.0
 * @Author: leo@purichip.com
 * @Date: 2026-03-15 22:58:12
 * @LastEditors: leo@purichip.com
 * @LastEditTime: 2026-03-21 21:54:20
 */

#ifndef __PLUSE_SLAVE_H__
#define __PLUSE_SLAVE_H__

typedef struct
{

    uint32_t pluse_num;        //脉冲数量
 
       
} pluse_ctrl_t;


typedef struct 
{
    uint8_t   flag_write_end;
    uint32_t  data;

}pluse_slave_t ;



#define RST_PLUSE_PIN      GPIO_Pin_01
#define PLUSE_PIN          GPIO_Pin_00

#define RST_PLUSE_HIGH      gpio_set_pin_output(RST_PLUSE_PIN)
#define RST_PLUSE_LOW       gpio_reset_pin_output(RST_PLUSE_PIN)
#define PLUSE_HIGH          gpio_set_pin_output(PLUSE_PIN)
#define PLUSE_LOW           gpio_reset_pin_output(PLUSE_PIN)

//Wake pin mode and edge define
#define PLUSE_WAKE_PIN      RST_PLUSE_PIN          //如果使能了脉冲接口，则睡眠唤醒引脚默认为脉冲引脚，上升沿触发唤醒
#define PLUSE_WAKE_EDGE     ONOFF_Event_Edge_Rise
#define PLUSE_WAKE_PULL_MODE    ONOFF_Pull_Down_100K



#define RST_PLUSE_TIME       1000 //us
#define PLUSE_TIME           100  //us


#define PLUSE_TIMER_TIMEOUT_US  320     //us 
#define PLUSE_TIMER_ID          1       //定时器1，定时器0被捕获模式占用，定时器1用于判断脉冲捕获超时完成


void Pluse_SlaveInit(void);



extern pluse_slave_t pluse_slave ;



#endif  // __PLUSE_SLAVE_H__
