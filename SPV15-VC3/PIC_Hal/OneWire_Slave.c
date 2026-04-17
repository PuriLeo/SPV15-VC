/*
 * @Description: 
 * @Version: 1.0
 * @Author: leo@purichip.com
 * @Date: 2026-02-06 16:36:56
 * @LastEditors: leo@purichip.com
 * @LastEditTime: 2026-03-21 22:17:11
 */


#include "stdint.h" 


#include "kss.h"
#include "delay.h"  



#define LOG_TAG_CONST       NORM
#define LOG_TAG             "[OW]"
#include "log.h"
#include "app_config.h"

#include "PIC_HalHeader.h"




static  onewire_ctrl_t onewire_ctrl;

onewire_slave_t  ow_slave;

/// @brief capture interrupt entry, used for one wire slave to capture pulse width
__attribute__((interrupt, aligned(4))) void capture0_irq_entry(void);


/// @brief  one wire slave init, used for one wire slave communication initialization, including timer capture configuration and interrupt setup
/// @param  
void OneWire_Init(void)
{

	 //gpio_init_pin(ONEWIRE_PIN,GPIO_Mode_Input_Floating);

	log_info("++one wire slave init\r\n");

    DEV_GPIO->CTL[ONEWIRE_PIN] = DEV_GPIO_CTL_IE_ENABLE | DEV_GPIO_CTL_PU_ENABLE;
	DEV_CMU->CLKEN0 |= DEV_CMU_CLKEN0_TIMER;
	DEV_CMU->TIMERnCLK[0] = DEV_CMU_TIMERnCLK_SEL_OSC_AUDIO | DEV_CMU_TIMERnCLK_EN_ENABLE;
	DEV_RMU->RSTEN0 |= DEV_RMU_RSTEN0_TIMER;


    DEV_TIMER->TIMER[0].CTL =
			(23 << 20) |	//24分频
			DEV_TIMER_CTL_DEBOUNCE_2CYCLE |		//GPIO Debounce Setting:2 Cycle
			(ONEWIRE_PIN << 8) |		//Select GPIO
			(3 << 6) |		//下降沿捕获，上升沿产生中断
			DEV_TIMER_CTL_MODE_CAPTURE |
			(1<<25);		//Capture Mode  

    DEV_TIMER->PD = DEV_TIMER_PD_CAPTURE0;
	DEV_TIMER->IE |= DEV_TIMER_IE_CAPTURE0_ENABLE|DEV_TIMER_IE_TIMER0_ENABLE;


    ECLIC_SetShvIRQ(IRQ_Source_TIMER,ECLIC_VECTOR_INTERRUPT);
	ECLIC_SetTrigIRQ(IRQ_Source_TIMER,ECLIC_LEVEL_TRIGGER);
	ECLIC_SetLevelIRQ(IRQ_Source_TIMER, IRQ_Priority_7);
	ECLIC_EnableIRQ(IRQ_Source_TIMER);

	timer_irq_enable(0,TIMER_Capture_IT);
	hwi_install(IRQ_Source_TIMER,(void (*)())capture0_irq_entry,IRQ_Priority_7);

	DEV_TIMER->TIMER[0].CTL |= DEV_TIMER_CTL_RUN_ENABLE;

	
   

	//onewire slave data init
	ow_slave.flag_write_end = 0 ;
	ow_slave.index = 0;
	memset(ow_slave.data, 0, sizeof(ow_slave.data));
	
	memset(&onewire_ctrl,0,sizeof(onewire_ctrl_t));
	onewire_ctrl.bit_recv_index = 0;
	onewire_ctrl.bit_buffer = 0;
	onewire_ctrl.flag_lead_code = 0;

	User_Timer_Init(OW_TIMER_ID,OW_TIMER_TIMEOUT_US);  //初始化定时器1，设置超时时间，根据实际情况调整，这里假设OW_TIMER_TIMEOUT_US没有接收到新的数据位则认为数据接收完成

}


 /// @brief one wire slave data decode, used for one wire slave to decode received pulse width into data, and set flag when data receive complete
 /// @note  1. only support 8bit data transfer,2. leadcode no use
 /// @param  cap_val capture value from timer, unit is us
 void OneWire_DEC(uint32_t cap_val)
 {

	//log_info("cap val:%d\r\n",cap_val);

#if 0
	if(onewire_ctrl.flag_lead_code == 0	)
	{
		 if((cap_val >= LEAD_BIT_MIN) && (cap_val <= LEAD_BIT_MAX))	 //引导码
		{
			onewire_ctrl.flag_lead_code = 1;
			onewire_ctrl.bit_recv_index = 0;
			onewire_ctrl.bit_buffer = 0;

			return;
		}
	}
#endif

	if(cap_val > LEAD_BIT_MIN) return ;     //不合法的，filter掉


	//if(onewire_ctrl.flag_lead_code == 1)	//未收到引导码，忽略数据
	{

		uint32_t flag_onewire_avalid = 0;
		uint32_t onewire_data = 0;

		if((cap_val >= LOGIC_0_MIN) && (cap_val <= LOGIC_0_MAX))	//逻辑0
		{
			onewire_ctrl.bit_buffer >>= 1;
			onewire_ctrl.bit_recv_index++;
			if(onewire_ctrl.bit_recv_index == ONEWIRE_DATA_WIDTH)//8bit数据
			{

				flag_onewire_avalid = 1;
				onewire_data = onewire_ctrl.bit_buffer;

			}
			User_Timer_Reset(OW_TIMER_ID);  //每接收到一个有效数据位就重置一次定时器，重新计时，等待下一个数据位，如果超时则认为数据接收完成
		}
		else if((cap_val >= LOGIC_1_MIN) && (cap_val <= LOGIC_1_MAX))	//逻辑1
		{
			onewire_ctrl.bit_buffer >>= 1;
#if ONEWIRE_DATA_WIDTH == 8			
			onewire_ctrl.bit_buffer |= 0x80;
#else 
			onewire_ctrl.bit_buffer |= 0x8000;
#endif 
			onewire_ctrl.bit_recv_index++;
			if(onewire_ctrl.bit_recv_index == ONEWIRE_DATA_WIDTH)
			{

				flag_onewire_avalid = 1;
				onewire_data = onewire_ctrl.bit_buffer;
			}
			
			User_Timer_Reset(OW_TIMER_ID);  //每接收到一个有效数据位就重置一次定时器，重新计时，等待下一个数据位，如果超时则认为数据接收完成
		}
		else	//无效脉冲，忽略它
		{
			log_info("unknow cap val:%d\r\n",cap_val);
			onewire_ctrl.flag_lead_code = 0;
		}

		if(flag_onewire_avalid)
		{
			
			ow_slave.data[ow_slave.index++] = onewire_data;    //save data to buffer, and increase index

			onewire_ctrl.bit_recv_index = 0;
			onewire_ctrl.bit_buffer = 0;
			onewire_ctrl.flag_lead_code = 0;	 

		}
	}
 
 }


/// @brief capture interrupt entry
/// @param  
__attribute__((interrupt, aligned(4))) void capture0_irq_entry(void)
{
	nested_irq_enter();

	if(DEV_TIMER->PD & DEV_TIMER_PD_CAPTURE0)  //确认是捕获模式的中断
	{
		uint32_t cap_val = DEV_TIMER->TIMER[0].CAP;   //此值为低电平时间,从下降沿开始捕获，上升沿结束产生中断
		cap_val >>= 1;	//cap_val /= 2;
		//log_info("%d\r\n",cap_val);
		OneWire_DEC(cap_val);

		

		DEV_TIMER->PD = DEV_TIMER_PD_CAPTURE0;  //clear interrupt flag
	}
	else 
	if(DEV_TIMER->PD & (1 << OW_TIMER_ID))  //超时定时器1的时间，产生中断，认为数据接收完成
	{

		ow_slave.flag_write_end = 1;   //因为超时未收到数据，认为接收完成，设置数据准备好标志位 ，开始处理数据
	
		//log_info("one wire data receive complete, data:%d\r\n",ow_slave.data);

		DEV_TIMER->PD = (1u << OW_TIMER_ID) ;  //clear timer interrupt flag
	}
	else if(DEV_TIMER->PD &(1<<0))//防止定时器0的计数溢出中断，虽然不太可能发生，因为定时器0被捕获模式占用，但为了安全起见，还是清除一下中断标志位
	{

		onewire_ctrl.bit_recv_index = 0;
		onewire_ctrl.bit_buffer = 0;
		onewire_ctrl.flag_lead_code = 0;	
		ow_slave.index = 0;  //接收过程中如果发生定时器0的计数溢出中断，认为接收数据异常，重置接收状态，丢弃已接收数据
		log_info("one wire data receive timeout, reset receive state\r\n");
		 
		DEV_TIMER->PD = (1u << 0) ;

	}

	nested_irq_exit();
}


