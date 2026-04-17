/*
 * @Description: 
 * @Version: 1.0
 * @Author: leo@purichip.com
 * @Date: 2026-02-06 04:48:46
 * @LastEditors: leo@purichip.com
 * @LastEditTime: 2026-03-07 18:49:48
 */



  /*C Lib*/
#include "stdint.h"

/*PL lib*/
#include  "kss.h"
#include  "msg.h"
#include  "dsm_api.h"

#include "log.h"
#define LOG_TAG_CONST       NORM
#define LOG_TAG             "[VC IIC]"
#include "app_config.h"

/*PIC lib*/
#include "iic_slave.h"
#include "VC_IIC_Slave.h"

#include "VC_Comm.h"


static iic_slave_t *iic_slave_handle;  //iic slave handle
static vc_play_param_t  iic_play_param ;  //iic play param


/// @brief Get IIC play parameters
/// @param  none
/// @return  pointer to IIC play parameters
vc_play_param_t *IIC_Get_Play_Param(void)
{
    return &iic_play_param;
}

/// @brief IIC slave read callback function
/// @param reg register address
/// @return none
void  VC_IIC_Slave_Read_Callback(uint8_t reg)
{

      switch (reg)
      {
        case VC_REG_ID:
            iic_slave_handle->rw_buf[0] = 0x15;   //voice chip id high byte
            iic_slave_handle->rw_buf[1] = 0xA6;   //voice chip id low byte,flash size
        
           break;
        case VC_REG_STATUS:
            iic_slave_handle->rw_buf[0] = 0;   
            iic_slave_handle->rw_buf[1] = VC_GetFreeFlag();   //0 busy 1 free
            break;
             
        default:
            break;
      }

}

/// @brief  IIC stop后，开始解析主机发来的数据，根据寄存器地址执行对应的操作，如播放文件、设置音量等
/// @param  none
/// @return none
void PraseIICData(void)
{

    if(iic_slave_handle->flag_write_end == 1)
    {
        iic_slave_handle->flag_write_end = 0 ;

        uint8_t curReg = iic_slave_handle->reg_index;    //Reg address 8bit

        switch(curReg)
        {
            case VC_REG_PLAY:
               
                 for(uint32_t i=0;i<iic_slave_handle->index/2 ;i++)  //最多支持16个文件索引
                 {
                    iic_play_param.play_index[i] = ((iic_slave_handle->rw_buf[2*i]<<8) | iic_slave_handle->rw_buf[2*i+1]);  //File index 16bit,主机从1开始，voice chip从0开始，所以需要-1
                 }

                 iic_play_param.play_cnt = iic_slave_handle->index/2; 
                 iic_play_param.loop_cnt = 0;   //默认不循环，主机可以通过写VC_REG_LOOP寄存器来控制循环
                 VC_Play(&iic_play_param);

                break;
            case VC_REG_VOL:
                 uint16_t vol = iic_slave_handle->rw_buf[0] <<8 | iic_slave_handle->rw_buf[1];    //Volume 0~15
                 VC_SetVolume(vol&0xff);  //Volume 0~15
                break;
            case VC_REG_STOP:   //stop play
                 VC_Play_Stop();
                 break;
            case  VC_REG_LOOP:   //loop play
                 uint8_t is_loop = iic_slave_handle->rw_buf[0]<<8 | iic_slave_handle->rw_buf[1];  //Loop control,0 for no loop, non-0 for loop times, 0xff for loop always
                 VC_Play_LoopCrtl(is_loop&0xff);  
                 break;
            default:
                break;
        }
    }
  
}

/// @brief VC IIC从机初始化
/// @param  none
/// @return  0:not init , 1:init success
int VC_IIC_Slave_Init(void)
{
    iic_slave_init(VC_SLAVE_ADDR, VC_IIC_Slave_Read_Callback);   //iic slave init 
    iic_slave_handle = get_iic_slave_handle();  //get iic slave handle

    if(iic_slave_handle == NULL)
    {
        return 0;
    }
   
    return 1;
}

/// @brief VC IIC从机接口
const vc_interface_t vc_iic_slave_interface = 
{
    .init = VC_IIC_Slave_Init,
    .deinit = iic_slave_deinit,
    .prase_data = PraseIICData,
    
};











