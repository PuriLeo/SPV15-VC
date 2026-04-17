/*
 * @Description: 
 * @Version: 1.0
 * @Author: leo@purichip.com
 * @Date: 2026-02-06 15:42:01
 * @LastEditors: leo@purichip.com
 * @LastEditTime: 2026-03-21 23:19:33
 */

   /*C Lib*/
#include "stdint.h"

/*PL lib*/
#include  "kss.h"
#include  "msg.h"
#include  "dsm_api.h"
#include "simple_play_file.h"
#include "decoder_api.h"
#include "app_modules.h"




#include "log.h"
#define LOG_TAG_CONST       NORM
#define LOG_TAG             "[VC Comm]"
#include "app_config.h"

/*PIC lib*/
#include "VC_IIC_Slave.h"
#include "VC_OneWire_Slave.h"
#include "VC_Comm.h"
#include "VC_Uart_Slave.h"
#include "PIC_Sleep.h"
#include "PIC_Common.h"
#include "VC_Pluse_Slave.h"





extern play_control  *get_dec_pctl(void);
static play_control* vc_dec_pctl;   //解码控制结构体指针，指向toy_music.c中的全局变量dec_pctl，方便VC_Comm.c调用
static uint8_t vc_free_flag = 1;      // 0 busy 1 busy,用于标志VC是否空闲，正在播放时为0，空闲时为1

static uint8_t TestPlayIndex = 0;   //测试播放索引，循环播放用
static vc_play_param_t test_play_param;   //测试播放参数，循环播放用

/// @brief Voice Chip  initalize interface ptr 
const vc_interface_t *vc_interface_ptr = 
{

#if VC_INTERFACE_IIC_EN       //选择IIC接口
    &vc_iic_slave_interface,
#endif

#if VC_INTERFACE_OW_EN       //选择单线接口
    &vc_onewire_slave_interface,
#endif
#if VC_INTERFACE_UART_EN     //选择UART接口
    &vc_uart_slave_interface,
#endif

#if VC_INTERFACE_PLUSE_EN     //选择脉冲接口
    &vc_pluse_slave_interface,  
#endif

};

#if  VC_SLEEP_EN

/// @brief  软件定时器开始，定时VC_ENTER_SLEEP_DELAY_MS
/// @param  none
void VC_TimerStart(void)
{   
    SoftTimer_Start(VC_SOFTTIMER_ID,VC_ENTER_SLEEP_DELAY_MS);
}
/// @brief  软件定时器停止，清零定时器，避免进入睡眠模式
/// @param  
void VC_TimerStop(void)
{
    SoftTimer_Stop(VC_SOFTTIMER_ID);
}

/// @brief  检查Voice Chip是否进入睡眠模式，如果超时VC_ENTER_SLEEP_DELAY_MS，进入睡眠模式
/// @param  
/// @return 
uint8_t  VC_Sleep(void)
{
     if(SoftTimer_IsTimeout(VC_SOFTTIMER_ID))
     {
         SoftTimer_Stop(VC_SOFTTIMER_ID); 
         
         user_power_down();   //forever in sleep, no return
     }

     return 0;
   
}

#endif


/// @brief 初始化Voice Chip通信接口，根据VC_INTERFACE_IIC_EN、VC_INTERFACE_OW_EN、VC_INTERFACE_UART_EN等宏定义选择接口，并调用对应接口的初始化函数
/// @param  none
void VC_Comm_Init(void)
{
    if(vc_interface_ptr != NULL)
    {
    	VC_SetPA(0);
        vc_interface_ptr->init();
#if VC_SLEEP_EN                           //如果使能睡眠，初始化完成后启动SoftTimer，等待进入睡眠模式
        SoftTimer_Start(VC_SOFTTIMER_ID,VC_ENTER_SLEEP_DELAY_MS);
#endif 
        VC_SetFreeFlag(1);   //初始化完成，设置空闲标志，表示没有文件正在播放


    }
      
}
/// @brief 反向初始化，Sleep时调用，反初始化通信接口，进入睡眠模式
/// @param  none
/// @return none
void VC_Comm_Deinit(void)
{
    if(vc_interface_ptr != NULL && vc_interface_ptr->deinit != NULL)
    {
        vc_interface_ptr->deinit();
    }
}   



/// @brief 解析主机发送的数据，根据VC_INTERFACE_IIC_EN、VC_INTERFACE_OW_EN、VC_INTERFACE_UART_EN等宏定义选择接口，并调用对应接口的解析函数
/// @param    none
/// @return   none
void VC_Comm_Prase_Data(void)
{
    if(vc_interface_ptr != NULL)
    {
        vc_interface_ptr->prase_data();
    }

}

/// @brief 播放play_param来播放文件
/// @param play_param  播放参数，包括文件索引数组、循环次数等
/// @return none
void VC_Play( vc_play_param_t *play_param)
{
     vc_dec_pctl = get_dec_pctl();   //获取toy_music.c中dec_pctl的指针，方便后续控制播放

     if(play_param == NULL || vc_dec_pctl == NULL) return ;
     
    
    
  #if VC_SLEEP_EN
      VC_TimerStop();   //有文件播放，清空SoftTimer，避免进入Sleep模式
  #endif

     decoder_stop(vc_dec_pctl[0].p_dec_obj,NO_WAIT);   //stop decode 

#if defined(DECODER_CSP) && (DECODER_CSP)
 	
    vc_dec_pctl[0].csp_index	= 0;
    vc_dec_pctl[0].csp_array 	= play_param->play_index;
    vc_dec_pctl[0].csp_total	= play_param->play_cnt;
    vc_dec_pctl[0].loop = play_param->loop_cnt;    //255 for loop play always
    
    VC_SetPA(1);
    play_one_file_csp(&vc_dec_pctl[0]);
    VC_SetFreeFlag(0);   //设置正在播放标志，表示有文件正在播放
	
#else  //only play one file 
     simple_play_file_byindex(&vc_dec_pctl[0], play_param->play_index[0] );  //用户序列从0开始
#endif
}

/// @brief 停止播放
/// @param  none
/// @return none
void VC_Play_Stop(void)
{
     vc_dec_pctl = get_dec_pctl();   //获取toy_music.c中dec_pctl的指针，方便后续控制播放
    if(vc_dec_pctl == NULL) return ;
    
    decoder_stop(vc_dec_pctl[0].p_dec_obj,NO_WAIT);   //stop decode
    VC_PlayFileEnd_Callback();   //调用播放结束回调函数，设置空闲标志，启动SoftTimer等待进入睡眠模式，关闭PA输出等
    
}

/// @brief 控制播放循环
/// @param  loop_cnt  循环次数，0表示不循环，0xff表示一直循环
/// @return none
void VC_Play_LoopCrtl(uint8_t loop_cnt)
{
     vc_dec_pctl = get_dec_pctl();   //获取toy_music.c中dec_pctl的指针，方便后续控制播放
    if(vc_dec_pctl == NULL) return ;
    
    vc_dec_pctl[0].p_dec_obj->loop = loop_cnt;    //0 for no loop play, 0xff for loop play always 1~254 for loop play times
    vc_dec_pctl[0].loop = loop_cnt;


    if(loop_cnt == 0xff)  //一直循环播放，不考虑Sleep模式
    {
        #if VC_SLEEP_EN   
        VC_TimerStop();  
        #endif
    }
   
}


/// @brief  设置音量，音量范围0~15，如果超过15，自动设置为15
/// @param vol  音量值，范围0~15
/// @return none
void VC_SetVolume(uint8_t vol)
{
     vol = vol > 15 ? 15 : vol;   //Volume 0~15
     dsm_vol('w',(vol<<1)+1);   //Volume 0~15,but pl 0~31,so need to multiply 2
     post_msg(1, MSG_DECODER_IDLE);
    
}

/// @brief 设置正在播放的标志，供其他模块查询当前是否有文件正在播放
/// @param flag  0  playing 1 free
/// @return none
void VC_SetFreeFlag(uint8_t flag)
{
    vc_free_flag = flag;
}


/// @brief 获取正在播放的标志，供其他模块查询当前是否有文件正在播放
/// @param none
/// @return 0表示没有正在播放，1表示正在播放
uint8_t VC_GetFreeFlag(void)
{
    return vc_free_flag;
}

/// @brief 关闭或打开PA输出，控制是否有声音输出 ，如果不这样设置，会导致工作电流60ma
/// @param en  true表示打开PA输出，false表示关闭PA输出
/// @return none
void VC_SetPA(bool en)
{
    if(en)
    {
       DEV_GPIO->CTL[GPIO_Pin_24] = 0x03 ;
	   DEV_GPIO->CTL[GPIO_Pin_25] = 0x03 ;
    }
    else
    {

       DEV_GPIO->CTL[GPIO_Pin_24] = 0x00;
	   DEV_GPIO->CTL[GPIO_Pin_25] = 0x00;

    }
}


/// @brief 播放文件结束回调函数
/// @param  none
/// @return none
void VC_PlayFileEnd_Callback(void)
{
    VC_SetFreeFlag(1);   //播放结束，设置空闲标志，表示没有文件正在播放
    #if VC_SLEEP_EN
    VC_TimerStart();   //文件播放结束，启动SoftTimer ，等待进入睡眠模式
    #endif
    VC_SetPA(0);   //关闭PA输出，进入睡眠模式后没有声音输出，节省电流

}

/// @brief VC检查是否需要进入睡眠模式，供主循环调用，建议每10ms调用一次
/// @param  none
/// @return none
void VC_CheckSleep(void)
{


    SoftTimer_Process();  //10ms处理一次SoftTimer

#if VC_SLEEP_EN
	VC_Sleep();           //检查是否需要进入Sleep模式

#endif

}

#if VC_TEST_EN

void VC_Test(void)
{
    test_play_param.play_index[0] = TestPlayIndex;   //测试播放索引，循环播放0~9
    test_play_param.play_cnt = 1;
    test_play_param.loop_cnt = 0;  //默认不循环
    VC_Play(&test_play_param);  //play it

    TestPlayIndex ++;
    if(TestPlayIndex >50)
    {
        TestPlayIndex = 0;
    }
      
}



#endif
