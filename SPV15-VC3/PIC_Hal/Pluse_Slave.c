/*
 * @Description: 
 * @Version: 1.0
 * @Author: leo@purichip.com
 * @Date: 2026-03-15 22:58:02
 * @LastEditors: leo@purichip.com
 * @LastEditTime: 2026-03-21 20:36:27
 */


#include "stdint.h" 


#include "kss.h"
#include "delay.h"  



#define LOG_TAG_CONST       NORM
#define LOG_TAG             "[PLUSE]"
#include "log.h"
#include "app_config.h"


#include "PIC_HalHeader.h"


static pluse_ctrl_t pluse_ctrl;
pluse_slave_t pluse_slave ;
  


__attribute__((interrupt, aligned(4))) void pluse_capture0_irq_entry(void);



void  Pluse_RstInit(void)
{
	gpio_init_pin(RST_PLUSE_PIN, GPIO_Mode_Floating);
	DEV_GPIO->CTL[RST_PLUSE_PIN] = DEV_GPIO_CTL_IE_ENABLE | DEV_GPIO_CTL_PU_ENABLE;
	
	 
}





void Pluse_SlaveInit(void)
{

    
	log_info("++pluse slave init\r\n");
	
	gpio_init_pin(PLUSE_PIN, GPIO_Mode_Floating);
    DEV_GPIO->CTL[PLUSE_PIN] = DEV_GPIO_CTL_IE_ENABLE | DEV_GPIO_CTL_PU_ENABLE;
	DEV_CMU->CLKEN0 |= DEV_CMU_CLKEN0_TIMER;
	DEV_CMU->TIMERnCLK[0] = DEV_CMU_TIMERnCLK_SEL_OSC_AUDIO | DEV_CMU_TIMERnCLK_EN_ENABLE;
	DEV_RMU->RSTEN0 |= DEV_RMU_RSTEN0_TIMER;


    DEV_TIMER->TIMER[0].CTL =
			(23 << 20) |	//24分频
			DEV_TIMER_CTL_DEBOUNCE_2CYCLE |		//GPIO Debounce Setting:2 Cycle
			(PLUSE_PIN << 8) |		//Select GPIO
			(3 << 6) |		 // Low Rise and High Fall Capture
			DEV_TIMER_CTL_MODE_CAPTURE |
			(0<<25);		// 0 low rise   1 high fall capture

    DEV_TIMER->PD = DEV_TIMER_PD_CAPTURE0;
    DEV_TIMER->PD = 1<<0;
	DEV_TIMER->IE |= DEV_TIMER_IE_CAPTURE0_ENABLE;


    ECLIC_SetShvIRQ(IRQ_Source_TIMER,ECLIC_VECTOR_INTERRUPT);
	ECLIC_SetTrigIRQ(IRQ_Source_TIMER,ECLIC_LEVEL_TRIGGER);
	ECLIC_SetLevelIRQ(IRQ_Source_TIMER, IRQ_Priority_7);
	ECLIC_EnableIRQ(IRQ_Source_TIMER);

	timer_irq_enable(0,TIMER_Capture_IT);
	hwi_install(IRQ_Source_TIMER,(void (*)())pluse_capture0_irq_entry,IRQ_Priority_4);

	DEV_TIMER->TIMER[0].CTL |= DEV_TIMER_CTL_RUN_ENABLE;



	User_Timer_Init(1,PLUSE_TIMER_TIMEOUT_US);  //初始化定时器1，设置超时时间，根据实际情况调整，这里假设PLUSE_TIMER_TIMEOUT_US没有捕获到新的脉冲则认为捕获完成
	//initalize pluse control data
	pluse_ctrl.pluse_num = 0;
	 
    //initalize pluse slave data
	pluse_slave.flag_write_end = 0 ;
	pluse_slave.data = 0 ;
    

    log_info("--pluse slave init\r\n");

}



__attribute__((interrupt, aligned(4))) void pluse_capture0_irq_entry(void)
{
	nested_irq_enter();

	
	//log_info("%x\r\n",DEV_TIMER->PD);
	if(DEV_TIMER->PD &DEV_TIMER_PD_CAPTURE0)  //确认是捕获模式的中断
	{
		uint32_t cap_val = DEV_TIMER->TIMER[0].CAP;    //高电平时间，从上升沿开始捕获，下降沿结束产生中断
		//cap_val >>= 1;	//cap_val /= 2;
		
		pluse_ctrl.pluse_num ++;       //捕获到脉冲，数据加1

		User_Timer_Reset(PLUSE_TIMER_ID);  //重置定时器1，重新计时，等待下一个脉冲，如果超时则认为捕获完成

		DEV_TIMER->PD = DEV_TIMER_PD_CAPTURE0;
		
	}

	else if(DEV_TIMER->PD & (1 << PLUSE_TIMER_ID))  //超时定时器1的时间，产生中断，认为捕获完成
	{

		pluse_slave.flag_write_end = 1;   //因为超时未收到脉冲，认为捕获完成，设置数据准备好标志位 ，开始处理数据
		pluse_slave.data = pluse_ctrl.pluse_num;  //将捕获到的脉冲数量保存到数据变量中，供主程序处理
		pluse_ctrl.pluse_num = 0 ;
		//log_info("pluse capture complete, pluse num:%d\r\n",pluse_slave.data);
		DEV_TIMER->PD = (1u << PLUSE_TIMER_ID) ;

	}
	else if(DEV_TIMER->PD &(1<<0))//防止定时器0的计数溢出中断，虽然不太可能发生，因为定时器0被捕获模式占用，但为了安全起见，还是清除一下中断标志位
	{

		DEV_TIMER->PD = (1u << 0) ;

	}

	nested_irq_exit();
}





