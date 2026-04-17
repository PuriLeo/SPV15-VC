/*
 * @Description: 
 * @Version: 1.0
 * @Author: leo@purichip.com
 * @Date: 2026-02-07 12:39:58
 * @LastEditors: leo@purichip.com
 * @LastEditTime: 2026-03-21 21:54:43
 */

 #ifndef __PIC_SLEEP_H__
 #define __PIC_SLEEP_H__




#if VC_INTERFACE_IIC_EN                              //如果使能了IIC接口，则睡眠唤醒引脚默认为IIC_SCL引脚，下降沿触发唤醒
#define VC_WAKE_PIN          IIC_WAKE_PIN
#define VC_TRIG_EDGE         IIC_WAKE_EDGE
#define VC_WAKE_PIN_MODE     IIC_WAKE_PULL_MODE
#else
#if VC_INTERFACE_OW_EN                              //如果使能了OW接口，则睡眠唤醒引脚默认为OW引脚，上升沿触发唤醒
#define VC_WAKE_PIN          ONEWIRE_PIN
#define VC_TRIG_EDGE         OW_WAKE_EDGE
#define VC_WAKE_PIN_MODE     OW_WAKE_PULL_MODE
#else
#if VC_INTERFACE_UART_EN
#define VC_WAKE_PIN          UART0_RX_PIN          //如果使能了UART接口，则睡眠唤醒引脚默认为UART0_RX引脚，上升沿触发唤醒
#define VC_TRIG_EDGE         ONOFF_Event_Edge_Rise
#define VC_WAKE_PIN_MODE     ONOFF_Pull_Down_100K
#else
#if VC_INTERFACE_PLUSE_EN
#define VC_WAKE_PIN          RST_PLUSE_PIN          //如果使能了脉冲接口，则睡眠唤醒引脚默认为脉冲引脚，上升沿触发唤醒
#define VC_TRIG_EDGE         PLUSE_WAKE_EDGE
#define VC_WAKE_PIN_MODE     PLUSE_WAKE_PULL_MODE
#else
#define VC_WAKE_PIN          GPIO_Pin_23      //如果没有使能任何接口，则睡眠唤醒引脚默认为GPIO23，上升沿触发唤醒
#define VC_TRIG_EDGE         ONOFF_Event_Edge_Rise
#define VC_WAKE_PIN_MODE     ONOFF_Pull_Down_100K
#endif
#endif
#endif
#endif


void user_power_down(void);



 #endif /* __PIC_SLEEP_H__ */
