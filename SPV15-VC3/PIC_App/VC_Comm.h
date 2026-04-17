/*
 * @Description: 
 * @Version: 1.0
 * @Author: leo@purichip.com
 * @Date: 2026-02-06 15:42:08
 * @LastEditors: leo@purichip.com
 * @LastEditTime: 2026-03-16 21:42:10
 */

 #ifndef __VC_COMM_H__
 #define __VC_COMM_H__


#include "stdint.h"
#include "simple_play_file.h"



typedef struct 
{
    uint16_t play_index[16];  //播放文件索引数组，支持同时播放多个文件，如csp格式的多文件播放
    uint8_t  loop_cnt;     //循环次数
    uint8_t  play_cnt;     //播放文件总数

} vc_play_param_t;


typedef struct
{
    int (*init)();
    void (*deinit)();
    void (*prase_data)();
   

}  vc_interface_t;


// ===========================================Voice chip config===========================================
#define  VC_EN                      1     //Voice chip enable
#define  VC_TEST_EN                 0

//接口选择，单选
#define  VC_INTERFACE_IIC_EN        1   //IIC接口使能
#define  VC_INTERFACE_OW_EN         0    //单线接口使能
#define  VC_INTERFACE_UART_EN       0   //UART接口使能
#define  VC_INTERFACE_TWO_WIRE_EN   0    //双线接口使能
#define  VC_INTERFACE_PLUSE_EN      0    //脉冲接口使能

#define  VC_SLEEP_EN                1   //睡眠使能
#define  VC_ENTER_SLEEP_DELAY_MS   3000  //进入睡眠前的延时，单位ms
#define  VC_SOFTTIMER_ID            0   //VC使用的软定时器ID，建议设置为0，避免与其他模块冲突
#define  VC_COMM_SOFTTIMER_ID       1   //VC通用软定时器ID，建议设置为1，避免与其他模块冲突



void VC_Comm_Init(void);
void VC_Comm_Deinit(void);
void VC_Comm_Prase_Data(void);

#if VC_SLEEP_EN
void VC_TimerStart(void);
void VC_TimerStop(void);
uint8_t VC_Sleep(void);
#endif

void VC_Play( vc_play_param_t *play_param);
void VC_Play_Stop(void);
void VC_Play_LoopCrtl(uint8_t loop_cnt);
void VC_SetVolume(uint8_t vol);
void VC_SetFreeFlag(uint8_t flag);
uint8_t VC_GetFreeFlag(void);
void VC_SetPA(bool en);
void VC_PlayFileEnd_Callback(void);
void VC_CheckSleep(void);
void VC_Test(void);

#endif //__VC_COMM_H__
