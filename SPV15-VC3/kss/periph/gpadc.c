/**
* @file  		gpadc.c
* @brief     	GPADC使用API
* @details		GPADC正常工作建立在sys_init中初始化ADC
* @author      	Aamu
* @date        	2025-08-27 14:50
* @version     	V0.0
* @copyright    Copyright (c) 2017-2023  SpaceTouch Inc.
*/
#include "gpio.h"
#include "gpadc.h"
#include "hwi.h"

static void (*gpadc_irq_handle_p)() = 0;

__attribute__((interrupt,aligned(4)))
void gpadc_handle_entry()
{

	if(gpadc_irq_handle_p!=0)
	{
		gpadc_irq_handle_p();
	}
}

/**
* @brief      	GPADC采集初始化
* @details		none
* @param		gpadc_init_param		：初始化参数：gpadc_init_parameter_t
* @return		none
* @note			none
*/
void gpadc_init(gpadc_init_parameter_t *gpadc_init_param)
{
	DEV_CMU->GPADCCLK = (1ul << 4) | DEV_CMU_GPADCCLK_SEL_OSC_AUDIO;
	DEV_CMU->CLKEN0_f.GPADC = 1;
	DEV_RMU->RSTEN0_f.GPADC = 1;

	DEV_GPADC->CTL_f.TIMER_EN = Reset;///<关闭连续采样
	DEV_GPADC->CTL_f.SAMPLE_RUN = Reset;///<关闭单次采样
	//配置采样通道
	DEV_GPADC->SEL = gpadc_init_param->signal;

	DEV_GPADC->CTL_f.TIMER_SEL = gpadc_init_param->time_ch;
	DEV_GPADC->CTL_f.TIMER_EN = gpadc_init_param->transfer_mode;

	DEV_GPADC->CTL_f.DRQ_EN = gpadc_init_param->dma_en;

	DEV_GPADC->CTL_f.TOUCH_CYCLE = gpadc_init_param->touch_cycle;
	if(gpadc_init_param->irq_handle)
	{
		gpadc_irq_handle_p = gpadc_init_param->irq_handle;
		gpadc_irq_enable();
		touch_irq_enable();
	}
	if(DEV_GPADC->SEL_f.GPADC_CHN_SEL!=0)
	{
		DEV_GPADC->CTL_f.GPADC_EN = 1;
	}
	else
	{
		DEV_GPADC->CTL_f.GPADC_EN= 0 ;
	}
	if(DEV_GPADC->SEL_f.TOUCH_CHN_SEL!=0)
	{
		DEV_GPADC->CTL_f.TOUCH_EN = 1;
	}
	else
	{
		DEV_GPADC->CTL_f.TOUCH_EN = 0;
	}
}

/**
* @brief      	GPADC通道配置
* @details		none
* @param		signal_source	：gpadc_signal_source_t枚举，可以多个端口或
* @return		none
* @note			none
*/
void gpadc_config_channel(gpadc_signal_source_t signal_source)
{
	DEV_GPADC->SEL = signal_source;

	while(DEV_GPADC->SEL!=signal_source) {;}

	if(DEV_GPADC->SEL_f.GPADC_CHN_SEL!=0)
	{
		DEV_GPADC->CTL_f.GPADC_EN = 1;
	}
	else
	{
		DEV_GPADC->CTL_f.GPADC_EN= 0 ;
	}
	if(DEV_GPADC->SEL_f.TOUCH_CHN_SEL!=0)
	{
		DEV_GPADC->CTL_f.TOUCH_EN = 1;
	}
	else
	{
		DEV_GPADC->CTL_f.TOUCH_EN = 0;
	}
}

/**
* @brief      	GPADC通道开始运行
* @details		none
* @param		none
* @return		none
* @note			none
*/
void gpadc_start(void)
{
	if(DEV_GPADC->CTL_f.TIMER_EN == Reset)
	{

		DEV_GPADC->CTL_f.SAMPLE_RUN = Set;

	}
}

/**
* @brief      	获取GPADC通道状态
* @details		none
* @param		none
* @return		0 ： 未采集
* 				1 ：正在采集
* @note			none
*/
uint32_t gpadc_get_state(void)
{
	uint32_t ret=0;

	ret = DEV_GPADC->CTL_f.SAMPLE_RUN;

	return ret;
}

/**
* @brief      	获取GPADC通道采集数据
* @details		对应 GPADC 电压值计算公式为：
* 				原始adc采样值，电压计算
* 				通道0~9 ：  输入电压=GPADC_DAT/1024*3600(mV)
* 				通道10~11 ：输入电压=(GPADC_DAT*4)/1024*3600(mV)
*
* 				对应 TOUCH 电容计算公式为：
*				C=I/U*t
*				其中 I 为 1.839uA，U 为 1.5V，GPADC_DAT 为 cycle 数即 t=GPADC_DAT*Tclk，TOUCH 电容值
*				=1.839uA/1.5V*GPADC_DAT*20.346us
* @param		none
* @return		原始adc采样值
* @note			none
*/
uint16_t gpadc_get_data(void)
{
	return DEV_GPADC->DAT;//&0xffff;
}

/**
* @brief      	GPADC去初始化
* @details		none
* @param		none
* @return		none
* @note			none
*/
void gpadc_deinit(void)
{
	DEV_RMU->RSTEN0_f.GPADC = 0;
	DEV_CMU->CLKEN0_f.GPADC = 0;
	DEV_CMU->GPADCCLK = 0;
}

void gpadc_irq_init(eclic_irq_priority_t IRQ_Priority_x)
{
	hwi_install(IRQ_Source_GPADC, (void (*)())gpadc_handle_entry, IRQ_Priority_x);

}



/**********************************
 * 应用
 *
 * 对一轮信号采集，以中断的方式
 *
**********************************/
static volatile gpadc_signal_source_t _gpadc_touch_type;///<需要采集信号接口信息

static  uint16_t _gpadc_value[12];///<存放采集到的gpadc数据
static  uint32_t _touch_value[9];///<存放采集到的touch数据

static volatile uint8_t _gpadc_value_cnt=0;///<数据存放的序号
static volatile uint8_t _touch_value_cnt=0;///<数据存放的序号

static volatile  uint8_t _gpadc_touch_cnt;///<单轮采集数据的序号

/**
* @brief      	获取单次轮询方式采集接口
* @details		none
* @param		none
* @return		采集接口
* @note			none
*/
static uint32_t gpadc_touch_get_src()
{
	uint32_t ret =0 ;
	for(int i=_gpadc_touch_cnt;i<25;i++)
	{
		if((_gpadc_touch_type&(1UL<<i))!=0)
		{
			_gpadc_touch_cnt=i+1;
			ret = 1UL<<i;
			break;
		}
	}
	return ret;
}

 void gpadc_irq_use_handle()
{

	if(gpadc_irq_get_flag()==Set)
	{
		gpadc_irq_clear_flag();
		uint32_t adc_value = gpadc_get_data();


		_gpadc_value[_gpadc_value_cnt] = adc_value;
		_gpadc_value_cnt++;


		uint32_t gpadc_source =  gpadc_touch_get_src();
		if(gpadc_source!=0)
		{
			while(DEV_GPADC->CTL_f.SAMPLE_RUN) {;}
			gpadc_config_channel(gpadc_source);

			gpadc_start();
		}

	}

	if(touch_irq_get_flag()==Set)
	{

		touch_irq_clear_flag();
		uint32_t adc_value = gpadc_get_data();


		_touch_value[_touch_value_cnt] = adc_value;
		_touch_value_cnt++;
		//计算到电压值


//		uint32_t gpadc_source =  gpadc_touch_get_src();
		uint32_t gpadc_source=0,gpadc_source_i=0;
		for(int i=_gpadc_touch_cnt;i<25;i++)
		{
			if((_gpadc_touch_type&(1UL<<i))!=0)
			{
				_gpadc_touch_cnt=i+1;
				gpadc_source = 1UL<<i;
				gpadc_source_i = i-16;
				break;
			}
		}

		while(DEV_GPADC->CTL_f.SAMPLE_RUN) {;}

		int n =31-__CLZ(DEV_GPADC->SEL);
		if((n>=16) && (n<=24))
		{
			n = n-16;
			gpio_init_pin(n,GPIO_Mode_Output_DS_8mA);
			gpio_reset_pin_output(n);
		}

		if(gpadc_source!=0)
		{

			gpio_deinit_pin(gpadc_source_i);
			gpadc_config_channel(gpadc_source);



			gpadc_start();

		}

	}
}



/**
* @brief      	GPADC采集初始化
* @details		配置gpadc和touch
* @param		signal		采集的信号接口，选值，gpadc_signal_source_t
* 				touch_cycle touch信号采集的cycle
* @return		0 :成功
* 				-1：失败
* @note			none
*/
int32_t gpadc_touch_init(uint32_t touch_cycle)
{

	int ret = 0;
	_gpadc_touch_cnt = 0;
	gpadc_init_parameter_t gpadc_init_param;
	gpadc_init_param.signal=0;								//信号输入， 值选择gpadc_signal_source_t
	gpadc_init_param.transfer_mode = GPADC_Mode_Single;		//采集模式方式，值选择gpadc_mode_t
	gpadc_init_param.time_ch=0;								//transfer_mode为连续模式时，使用的timer通道，值选择0或1
	gpadc_init_param.dma_en=0;								//dma获取数据使能,参数选择soc_set_t
	gpadc_init_param.irq_handle=gpadc_irq_use_handle;		//中断处理函数入口
	gpadc_init_param.touch_cycle =touch_cycle;				//若采集touch，配置touch cycle参数
	gpadc_deinit();
	gpadc_init(&gpadc_init_param);
	return ret;


}

//int32_t adc_touch_int(gpadc_signal_source_t signal)
//{
//	int ret = 0;
//	_gpadc_touch_type &= ~(TOUCH_Signal_GPIO00|TOUCH_Signal_GPIO01|TOUCH_Signal_GPIO02|TOUCH_Signal_GPIO03
//			|TOUCH_Signal_GPIO04|TOUCH_Signal_GPIO05|TOUCH_Signal_GPIO06|TOUCH_Signal_GPIO07|TOUCH_Signal_GPIO08);
//	_gpadc_touch_type |= signal;
//
//	return ret;
//
//}

int32_t adc_touch_init(gpadc_signal_source_t signal)
{
	int ret = 0;
	_gpadc_touch_type &= ~(TOUCH_Signal_GPIO00
			|TOUCH_Signal_GPIO01
			|TOUCH_Signal_GPIO02
			|TOUCH_Signal_GPIO03
			|TOUCH_Signal_GPIO04
			|TOUCH_Signal_GPIO05
			|TOUCH_Signal_GPIO06
			|TOUCH_Signal_GPIO07
			|TOUCH_Signal_GPIO08);
	_gpadc_touch_type |= signal;

	return ret;

}

int32_t adc_touch_deint()
{
	int ret = 0;
	_gpadc_touch_type &= ~(TOUCH_Signal_GPIO00
			|TOUCH_Signal_GPIO01
			|TOUCH_Signal_GPIO02
			|TOUCH_Signal_GPIO03
			|TOUCH_Signal_GPIO04
			|TOUCH_Signal_GPIO05
			|TOUCH_Signal_GPIO06
			|TOUCH_Signal_GPIO07
			|TOUCH_Signal_GPIO08);

	return ret;

}

int32_t adc_gpadc_init(gpadc_signal_source_t signal)
{
	int ret = 0;
	_gpadc_touch_type &= ~(GPADC_Signal_GPIO00
			|GPADC_Signal_GPIO00
			|GPADC_Signal_GPIO00
			|GPADC_Signal_GPIO00
			|GPADC_Signal_GPIO00
			|GPADC_Signal_GPIO00
			|GPADC_Signal_GPIO00
			|GPADC_Signal_GPIO00
			|GPADC_Signal_GPIO00
			|GPADC_Signal_VERF1P5
			|GPADC_Signal_GPIO22
			|GPADC_Signal_VBUS);
	_gpadc_touch_type |= signal;

	return ret;

}
int32_t adc_gpadc_deint()
{
	int ret = 0;
	_gpadc_touch_type &= ~(GPADC_Signal_GPIO00
			|GPADC_Signal_GPIO00
			|GPADC_Signal_GPIO00
			|GPADC_Signal_GPIO00
			|GPADC_Signal_GPIO00
			|GPADC_Signal_GPIO00
			|GPADC_Signal_GPIO00
			|GPADC_Signal_GPIO00
			|GPADC_Signal_GPIO00
			|GPADC_Signal_VERF1P5
			|GPADC_Signal_GPIO22
			|GPADC_Signal_VBUS);

	return ret;
}

/**
* @brief      	GPADC采集开始
* @details		对gpadc_touch_init()的参数signal经行一轮采集
* @param		none
* @return		0 :成功
* 				-1：失败
* @note			none
*/
int32_t gpadc_touch_start()
{
	int32_t ret=0;
	_gpadc_touch_cnt = 0;
	_gpadc_value_cnt=0;
	_touch_value_cnt=0;
	memset(_gpadc_value,0,sizeof(_gpadc_value[0])*12);
	memset(_touch_value,0,sizeof(_touch_value[0])*9);

	uint32_t gpadc_source =  gpadc_touch_get_src();
	if(gpadc_source!=0)
	{

		while(DEV_GPADC->CTL_f.SAMPLE_RUN) {;}
		gpadc_config_channel(gpadc_source);

		gpadc_start();

	}
	else
	{
		ret=-1;
	}
	return ret;
}

/**
* @brief      	获取GPADC_Signal_GPIOXX接口的数据
* @details		none
* @param		value ：uint16_t *类型指针，存放gpadc数据的数组首地址，长度为配置gpadc端口的个数
* 				cnt 长度为配置gpadc端口的个数
* @return		读取接口数据的数量
* @note			!!!返回16bit数据
*/
int32_t gpadc_get_value(uint16_t *value,int cnt)
{

	cnt = cnt>_gpadc_value_cnt?_gpadc_value_cnt:cnt;
	//0~9 输入电压=GPADC_DAT/1024*3600(mV)

	//10~11 输入电压=(GPADC_DAT*4)/1024*3600(mV)
	memcpy(value,_gpadc_value,sizeof(_gpadc_value[0])*cnt);
	return cnt;
}

/**
* @brief      	获取TOUCH_Signal_GPIOXX接口的数据
* @details		none
* @param		value ：uint32_t *类型指针，存放touch数据的数组首地址，长度为配置touch端口的个数
* 				cnt 长度为配置touch端口的个数
* @return		读取接口数据的数量
* @note			！！！返回32bit数据
*/
int32_t touch_get_value(uint32_t *value,int cnt)
{

	cnt = cnt>_touch_value_cnt?_touch_value_cnt:cnt;

	//TOUCH 电容值=1.839uA/1.5V*GPADC_DAT*20.346us
	//1.839/1.5*20.246*(1<<27) = 0xc78db6a2
	memcpy(value,_touch_value,sizeof(_touch_value[0])*cnt);
	return cnt;
}
