/*
 * @Description: 
 * @Version: 1.0
 * @Author: leo@purichip.com
 * @Date: 2026-03-15 23:08:45
 * @LastEditors: leo@purichip.com
 * @LastEditTime: 2026-03-21 00:13:25
 */



 #include "stdint.h"

/*PL lib*/
#include  "kss.h"
#include  "msg.h"
#include  "dsm_api.h"

#include "log.h"
#define LOG_TAG_CONST       NORM
#define LOG_TAG             "[VC PLUSE]"
#include "app_config.h"
#include "VC_Pluse_Slave.h"
#include "PIC_HalHeader.h"
#include "PIC_Common.h"
#include "VC_Comm.h"
#include "PIC_Sleep.h"


static vc_play_param_t  pluse_play_param ;  //plus play param




int VC_Pluse_Slave_Init(void)
{
    Pluse_SlaveInit();   //pluse slave init 
    return 1;

}

void VC_Pluse_ParseData(void)
{


    if(pluse_slave.flag_write_end)   //检查脉冲捕获是否完成，完成则解析数据
    {
         
        pluse_slave.flag_write_end = 0;  //数据正在处理，重置数据准备好标志位
       
        log_info("Pluse data:%d\n",pluse_slave.data);
        
        if(pluse_slave.data == 0)   //如果捕获到的脉冲数为0，说明没有有效脉冲，直接返回
        {
            return ;
        }

        if(pluse_slave.data > 0 && pluse_slave.data <= 40)   //根据实际情况调整有效脉冲范围，这里假设有效脉冲数为1-100
        {
             pluse_play_param.play_index[0] = pluse_slave.data-1;  // 主机发送从1开始的文件索引，voice chip从0开始，所以需要-1
             pluse_play_param.play_cnt = 1;   //播放文件总数
             if(pluse_slave.data == 40)      //如果捕获到的脉冲数为54，说明需要循环播放，循环次数根据实际情况调整，这里假设为3次
             {
                 pluse_play_param.loop_cnt = 0xff;   //always
             }
             else
             {
                 pluse_play_param.loop_cnt = 0;   //默认不循环
             }

              
             VC_Play(&pluse_play_param);   //调用VC_Play接口播放对应文件，
        }
        else
        if(pluse_slave.data == 41)      //alarm loop
        {

             VC_Play_Stop();  //stop current play
              
        }
        else
        {
            log_info("Invalid pluse data:%d\n",pluse_slave.data);
        }
       

    }

}


const vc_interface_t vc_pluse_slave_interface = {
    .init = VC_Pluse_Slave_Init,
    .prase_data = VC_Pluse_ParseData,
    .deinit = NULL,
};




