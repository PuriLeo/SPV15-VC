/*
 * @Description: 
 * @Version: 1.0
 * @Author: leo@purichip.com
 * @Date: 2026-02-06 16:49:20
 * @LastEditors: leo@purichip.com
 * @LastEditTime: 2026-03-21 23:22:03
 */

 #include "stdint.h" 


#include "kss.h"
#include "delay.h"  
#include "msg.h"


#define LOG_TAG_CONST       NORM
#define LOG_TAG             "[VC OW]"
#include "log.h"
#include "app_config.h"

#include "OneWire_Slave.h"
#include "VC_OneWire_Slave.h"
#include  "VC_Comm.h"
#include  "dsm_api.h"

#include "PIC_Common.h"



static vc_play_param_t  ow_play_param ;  //one wire play param


/// @brief init onewire slave
/// @param  none
/// @return 1:success, 0:fail
int VC_OneWire_Slave_Init(void)
{
    OneWire_Init();   //onewire slave init 

    ow_play_param.play_cnt = 0;  //clear continuous play index
    ow_play_param.loop_cnt = 0;  //default not loop
    
    return 1;
}

/// @brief prase onewire data
/// @param  none
/// @return none    
void PraseOneWireData(void)
{

    if(ow_slave.flag_write_end == 1)
    {
         ow_slave.flag_write_end = 0 ;

          // log_info("one wire data:%d\r\n",ow_slave.data[0]);

        if(ow_slave.index == 1)   //只有一个数据，直接播放或者控制音量
        {
              if(ow_slave.data[0] <= OW_PLAY_MAX_INDEX)        //播放命令，支持唯创知音协议
              {
                   ow_play_param.play_index[0] = ow_slave.data[0];   
                   ow_play_param.play_cnt = 1;
                   ow_play_param.loop_cnt = 0;  //默认不循环 
                   VC_Play(&ow_play_param);  //play it      

              }
              else //音量设置
              if( (ow_slave.data[0] >= OW_VOL_MIN_VALUE )&& (ow_slave.data[0] <= OW_VOL_MAX_VALUE))  // volume control ，16 steps
              {
                   // log_info("set volume:%d\r\n",(ow_slave.data[0]-OW_VOL_MIN_VALUE));
                    VC_SetVolume((ow_slave.data[0])-OW_VOL_MIN_VALUE);  //set volume
              }
              else  //Loop play control
              if(ow_slave.data[0] == OW_LOOP_PLAY_CMD)     //循环播放，仅支持是与不是两种状态 
              {
                    ow_play_param.loop_cnt = !ow_play_param.loop_cnt;  //toggle loop play flag  
                    VC_Play_LoopCrtl(ow_play_param.loop_cnt?0xff:0x00);  //loop play control
              }
              else //Stop play control
              if(ow_slave.data[0] == OW_STOP_PLAY_CMD)     //停止播放
              {
                   
                    ow_play_param.play_cnt = 0;  //clear continuous play index
                    ow_play_param.loop_cnt = 0;  //clear loop play flag
                    VC_Play_Stop();  //stop play immediately
                    
              }

        }
        else 
        if(ow_slave.index > 1)   //有多个数据，按照连续播放处理，连续播放的索引数量根据实际情况调整，这里假设最多支持16个索引的连续播放
        {
             if(ow_slave.data[0] == OW_CONTINUOUSLY_PLAY_CMD)    //连续播报,格式为0xf3 0x01 0xf3 0x3 0xf3,0x0a ...
             {
                     
                    uint32_t cnt = ow_slave.index/2;
                    cnt = cnt>OW_MAX_INDEX_CNT?OW_MAX_INDEX_CNT:cnt;  //连续播放索引数量超过最大值，按照最大值处理
                    for(uint32_t i=0;i<cnt;i++)
                    {
                         ow_play_param.play_index[i] = ow_slave.data[2*i+1];  //连续播放索引数据在奇数位，偶数位为0xf3
                    }
                    ow_play_param.play_cnt = cnt;
                    ow_play_param.loop_cnt = 0;  //默认不循环 
                    VC_Play(&ow_play_param);  //play it

             }
             else
             {
                 log_info("Invalid command for multiple data:%d\r\n",ow_slave.data[0]);
             }

        }

        ow_slave.index = 0;
    }
}

/// @brief onewire slave interface
const vc_interface_t vc_onewire_slave_interface = {
    .init = VC_OneWire_Slave_Init,
    .deinit =NULL,
    .prase_data = PraseOneWireData,
};
