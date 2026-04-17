/**
* @file  		key_touch.c
* @brief     	TBD
* @details		TBD
* @author      	阿木
* @date        	2025-09-15 15:04
* @version     	V0.0
* @copyright    Copyright (c) 2017-2025  SpaceTouch Inc.
*/
#include "gpadc.h"
#include "key_touch.h"

#define LOG_TAG_CONST       NORM
#define LOG_TAG             "[key_touch]"
#include "log.h"
#include "app_config.h"

//按键引脚列表
static const uint8_t touchkey_pins[] =
{
	GPIO_Pin_00,
	GPIO_Pin_01,
//	GPIO_Pin_02,
//	GPIO_Pin_03,
//	GPIO_Pin_04,
//	GPIO_Pin_05,
//	GPIO_Pin_06,
//	GPIO_Pin_07,
//	GPIO_Pin_08,
};

//按键引脚和键值映射表
static const uint8_t touchkey_pins2bitmap[] =
{
	Key_val_0,
	Key_val_1,
//	Key_val_2,
//	Key_val_3,
//	Key_val_4,
//	Key_val_5,
//	Key_val_6,
//	Key_val_7,
//	Key_val_8,
};

static volatile char touchkey_first;
static volatile uint16_t touchkey_bitmap;
static uint32_t touch_svalue[9]={0};


void touch_data_init(uint32_t ch_mask, volatile uint32_t * reg_ptr);
void touch_update(volatile uint32_t * reg_ptr);
int32_t touch_get_event_pressing();
void touch_set_threshold_up(uint32_t* threshold,int cnt);
void touch_set_threshold_down(uint32_t* threshold,int cnt);


/*----------------------------------------------------------------------------*/
/**@brief   按键初始化
   @param   void
   @param   void
   @return  void
   @note    void touch_key_init(void)
*/
/*----------------------------------------------------------------------------*/
static int32_t touch_key_init(void)
{
	gpadc_signal_source_t signal=0;
	touchkey_bitmap=0;
	for(uint32_t i=0;i<(sizeof(touchkey_pins)/sizeof(touchkey_pins[0]));i++)
	{
//		gpio_deinit_pin(touchkey_pins[i]);
		gpio_init_pin(touchkey_pins[i],GPIO_Mode_Output_DS_8mA);
		gpio_reset_pin_output(touchkey_pins[i]);

		signal |= TOUCH_Signal_GPIO00 << touchkey_pins[i];
		touchkey_bitmap |= 1<<i;
	}




	int32_t ret = adc_touch_init(signal);

	touchkey_first=0;
	return ret;
}

int32_t touch_set_threshold(uint32_t *down_threshold,uint32_t* up_threshold)
{
	touch_set_threshold_up(up_threshold,sizeof(touchkey_pins)/sizeof(touchkey_pins[0]));
	touch_set_threshold_down(down_threshold,sizeof(touchkey_pins)/sizeof(touchkey_pins[0]));
	return 0;
}

/*----------------------------------------------------------------------------*/
/**@brief   获取按键电平值
   @param   void
   @param   void
   @return  key_num:io按键号
   @note    uint8_t get_iokey_value(void)
*/
/*----------------------------------------------------------------------------*/
static void touch_key_scan(uint32_t *bitmap_buf)
{

	uint32_t event_pressing=0;
	int32_t ret = touch_get_value(touch_svalue,
			sizeof(touchkey_pins)/sizeof(touchkey_pins[0])
			);

	(void)ret;

	if(touchkey_first>=2)
	{
		touch_update(touch_svalue);
		event_pressing = touch_get_event_pressing();

	}

	else if(touchkey_first==1)
	{
		touch_data_init(touchkey_bitmap, &touch_svalue[0]);
		touchkey_first++;
	}
	else if(touchkey_first==0)
	{
		touchkey_first++;

	}


	for(uint32_t i=0;i<(sizeof(touchkey_pins)/sizeof(touchkey_pins[0]));i++)
	{
		uint32_t bmp_idx = touchkey_pins2bitmap[i] / 32;
		uint32_t bit_idx = touchkey_pins2bitmap[i] % 32;
		if(event_pressing&(1<<touchkey_pins2bitmap[i]))
		{
			bitmap_buf[bmp_idx] |= (1u << bit_idx);
		}
		else
		{
			bitmap_buf[bmp_idx] &= ~(1u << bit_idx);
		}
	}

	gpio_deinit_pin(touchkey_pins[0]);
}

const key_interface_t key_touch_info = {
    .key_type = Key_Type_Touch,
    .key_init = touch_key_init,
    .key_scan = touch_key_scan,
};

/**
* @brief      	进入touch低功耗扫描状态
* @details		进入touch低功耗扫描状态，检测到touch按下后退出
* @param[in]	period:扫描周期，参考alarm_time_t
* @param[in]	touch_cycle:touch采样周期，0~15
* @return		none
* @note			函数会阻塞（中断也会停止响应），直到检测到touch按下。
*/
void touch_key_wakeup(alarm_time_t period,uint32_t touch_cycle)
{
	cpu_enter_critical();

	int32_t touch_press_mask = 0;
	for(uint32_t i=0;i<ARRAY_LEN(touchkey_pins);i++)
	{
		touch_press_mask |= 1 << touchkey_pins[i];
	}

	//备份系统时钟设置
	uint32_t sysclk_back = DEV_CMU->SYSCLK;

	//使用AUDIO时钟作为系统时钟
	DEV_CMU->SYSCLK = DEV_CMU_SYSCLK_DIV_1 | DEV_CMU_SYSCLK_SEL_OSC_AUDIO;

	//关闭core时钟
	if(DEV_OSC->CORE_CTL_f.EN)
	{
		DEV_OSC->CORE_CTL_f.EN = 0;
	}

	//去初始化GPADC（ADC&TOUCH）
	DEV_RMU->RSTEN0_f.GPADC = 0;
	DEV_RMU->RSTEN0_f.GPADC = 1;

	//重新初始化TOUCH通道
	DEV_GPADC->CTL_f.GPADC_SH_TSEL = 0;
	DEV_GPADC->CTL_f.TOUCH_CYCLE = touch_cycle;	//16
	DEV_GPADC->CTL_f.TOUCH_EN = 1;

	//设置touch扫描间隔
	lpm_set_alarm(period);

	//DVDD设置为1.05V
	DEV_PMU->VOLT_CTL_f.DVDD_VOLT = 1;

	for(uint32_t i=0;i<ARRAY_LEN(touchkey_pins);i++)
	{
		//初始化为输出，默认输出低
		gpio_init_pin(touchkey_pins[i],GPIO_Mode_Output_DS_8mA);
	}

	do
	{
		DEV_GPIO->CTL[16] = 0x210;
		lpm_standby_enter();
		DEV_GPIO->CTL[16] = 0x10;

		DEV_CMU->SYSCLK = DEV_CMU_SYSCLK_DIV_32 | DEV_CMU_SYSCLK_SEL_OSC_AUDIO;

		//扫描所有touch通道(阻塞式)
		for(uint32_t i=0;i<ARRAY_LEN(touchkey_pins);i++)
		{
			gpio_init_pin(touchkey_pins[i],GPIO_Mode_Floating);
			DEV_GPADC->SEL =  TOUCH_Signal_GPIO00 << touchkey_pins[i];
			DEV_GPADC->CTL_f.SAMPLE_RUN = 1;
			while(DEV_GPADC->CTL_f.SAMPLE_RUN);
			touch_svalue[i] = DEV_GPADC->DAT;
			log_debug("touch_svalue[%d] = %d",i,touch_svalue[i]);
			gpio_init_pin(touchkey_pins[i],GPIO_Mode_Output_DS_8mA);
		}

		DEV_CMU->SYSCLK = DEV_CMU_SYSCLK_DIV_1 | DEV_CMU_SYSCLK_SEL_OSC_AUDIO;

		if(touchkey_first >= 2)
		{
			//数据送入touch_update()
			touch_update(touch_svalue);

			//通过touch_get_event_pressing()获取触摸按键状态
			int32_t touch_press_result = touch_get_event_pressing();
			log_debug("touch_get_event_pressing() = %08X",touch_press_result);

			//如果有触摸按键按下，则break。否则continue。
			if(touch_press_result & touch_press_mask)
			{
				break;
			}
		}
		else if(touchkey_first == 1)
		{
			touch_data_init(touch_press_mask, touch_svalue);
			touchkey_first++;
		}
		else if(touchkey_first == 0)
		{
			touchkey_first++;
		}
	}while(1);

	//DVDD恢复为1.2V
	DEV_PMU->VOLT_CTL_f.DVDD_VOLT = 2;

	//如果之前系统时钟使用了core时钟，则开启core时钟
	if((sysclk_back & DEV_CMU_SYSCLK_SEL_MASK) == DEV_CMU_SYSCLK_SEL_OSC_CORE)
	{
		DEV_OSC->CORE_CTL_f.EN = 1;
	}

	//恢复系统时钟设置
	DEV_CMU->SYSCLK = sysclk_back;

	//去初始化GPADC（ADC&TOUCH）
	DEV_RMU->RSTEN0_f.GPADC = 0;
	DEV_RMU->RSTEN0_f.GPADC = 1;

	//重新初始化GPADC（ADC&TOUCH）
#if (KEY_AD_EN||KEY_TOUCH_EN)
    gpadc_irq_init(IRQ_Priority_4);
    gpadc_touch_init(touch_cycle);
#endif

	//重新初始化AD key和touch key
#if KEY_AD_EN
	extern int32_t ad_key_init(void);
	ad_key_init();
#endif
	touch_key_init();

	cpu_exit_critical();
}
