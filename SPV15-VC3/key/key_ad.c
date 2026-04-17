/**
* @file  		key_ad.c
* @brief     	XXX
* @details		XXX
* @author      	阿木
* @date        	2025-09-30 18:25
* @version     	V0.1
* @copyright    Copyright (c) 2017-2023  SpaceTouch Inc.
*
*
*
* 	   _vol_	       ADC
* 		 |     _____	|  	 __	       _____
*		 |____|_10k_|___|____。 。_____|_10k_|______
*		 		res		 	 key	 	res  	  _|_
*		 										  --
*		 										  GND
*
*	+ 应用场景假设：所有ad pin电路相同
*	（若有不同，可自行参考下续代码，设计软件）
*/

#include "key_ad.h"
#include "gpadc.h"

//需要用户根据实际电路修改，根据此处修改ad_key_value_table_way1表
#define KEY_AD_NUM 4			// 所挂电阻数量
#define KEY_AD_RES_U1 (30.0f)	// 所挂电阻阻值 单位：千欧
#define KEY_AD_RES_U2 (10.0f)
#define KEY_AD_RES_U3 (3.3f)
#define KEY_AD_RES_U4 (0.0f)
#define KEY_AD_RES_B  (10.0f)

#define KYE_AD_VOL	  (3.3f)	//电路的输入电压 单位：伏


//按键引脚列表
static const uint8_t adkey_pins[] =
{
	GPIO_Pin_02,
//	GPIO_Pin_03,
};


//按键引脚和键值映射表
static const uint8_t adkey_pins2bitmap[][KEY_AD_NUM] =
{
		{Key_val_2,Key_val_3,Key_val_4,Key_val_5},
//		{Key_val_6,Key_val_7,Key_val_8,Key_val_9},
};






//adc值的裕度，防止电压噪音引进的误差
#define ADKEY_MARGIN 50


#define NO_KEY 0



static volatile uint16_t adkey_bitmap;
static uint16_t ad_svalue[12]={0};


//voltage 电压 in V(伏)
//resistance_u 分压电阻 in komu(千欧姆)
//resistance_b 上拉电压 in komu(千欧姆)
#define KEY3V3_AD_REG_VAL(voltage,resistance_use,resistance_base) \
((uint32_t)(1024*resistance_use/(resistance_use+resistance_base))*voltage/3.6)

#define KEY5V0_AD_REG_VAL(voltage,resistance_use,resistance_base) \
((uint32_t)(1024*resistance_use/(resistance_use+resistance_base))*voltage/3.6)

const uint16_t ad_key_value_table[][KEY_AD_NUM] =
{
	{
		KEY3V3_AD_REG_VAL(KYE_AD_VOL,KEY_AD_RES_U1,KEY_AD_RES_B),
		KEY3V3_AD_REG_VAL(KYE_AD_VOL,KEY_AD_RES_U2,KEY_AD_RES_B),
		KEY3V3_AD_REG_VAL(KYE_AD_VOL,KEY_AD_RES_U3,KEY_AD_RES_B),
		KEY3V3_AD_REG_VAL(KYE_AD_VOL,KEY_AD_RES_U4,KEY_AD_RES_B)
	},
	{
		KEY5V0_AD_REG_VAL(KYE_AD_VOL,KEY_AD_RES_U1,KEY_AD_RES_B),
		KEY5V0_AD_REG_VAL(KYE_AD_VOL,KEY_AD_RES_U2,KEY_AD_RES_B),
		KEY5V0_AD_REG_VAL(KYE_AD_VOL,KEY_AD_RES_U3,KEY_AD_RES_B),
		KEY5V0_AD_REG_VAL(KYE_AD_VOL,KEY_AD_RES_U4,KEY_AD_RES_B)
	},
};

int32_t adc_value_adj_init();
int32_t adc_value_adj(int32_t svalue);
/**
* @brief      	ad按键初始化
* @details		None
* @param		None
* @return		None
* @note			None
*/
int32_t ad_key_init(void)
{

	gpadc_signal_source_t signal=0;
	adkey_bitmap=0;//记录对应通道位ad key的采集
	for(uint32_t i=0;i<(sizeof(adkey_pins)/sizeof(adkey_pins[0]));i++)
	{
		gpio_deinit_pin(adkey_pins[i]);
		signal |= TOUCH_Signal_GPIO00 << adkey_pins[i];
		adkey_bitmap |= 1<<i;
	}

	adc_value_adj_init();
	int32_t ret = adc_gpadc_init(signal);

	return ret;
}

static uint8_t key_number_bak[12] = {0};
static uint8_t adc_stable_cnt[12] = {0};

static void ad_key_scan(uint32_t *bitmap_buf)
{

	//获取原始ad采集值
//	uint32_t event_pressing=0;
	int32_t ret = gpadc_get_value(ad_svalue,
			sizeof(adkey_pins)/sizeof(adkey_pins[0])
			);

	(void)ret;


	int cnt=0;//gpadc采集值，只有当gpadc只对adkey通道采集，这么做才对，

	//暂只对3.3伏的gpio口处理
	for(int i=0;i<9;i++)
	{
		if(adkey_bitmap&(1<<i)) ///<检测是否采集的通道
		{
			int adjvalue = adc_value_adj(ad_svalue[cnt]);///<采集值校准

			//依次对比采集值是否落在阻值对应电压范围内
			uint8_t key_number = NO_KEY;
			for(key_number = 0;
				key_number< KEY_AD_NUM;
				key_number++)
			{
				int32_t up_margin,low_margin;
				up_margin = ad_key_value_table[0][key_number]+ADKEY_MARGIN;
				low_margin = ad_key_value_table[0][key_number];
				low_margin -= ADKEY_MARGIN;
				if (adjvalue < up_margin
					  && adjvalue > low_margin)
				 {

						break;
				 }
			}

			if(key_number_bak[i] != key_number)
			{
				key_number_bak[i] = key_number;
				adc_stable_cnt[i] = 0;
			}
			else
			{
				if(adc_stable_cnt[i] < UINT8_MAX)
				{
					adc_stable_cnt[i]++;
				}
			}

			//连续三次，以扛干扰
			if(adc_stable_cnt[i] == 3)
			{
				//xxx 若所有bit在一个word内，可以省去循环，直接复制给bitmap_buf
				//此处假定所有bit不在一个word内
				for(uint32_t i=0;i<KEY_AD_NUM;i++)
				{
					uint32_t bmp_idx = adkey_pins2bitmap[cnt][i] / 32;
					uint32_t bit_idx = adkey_pins2bitmap[cnt][i] % 32;
					if(key_number!=i)
					{
						bitmap_buf[bmp_idx] &= ~(1u << bit_idx);
					}
					else
					{
						bitmap_buf[bmp_idx] |= (1u << bit_idx);
					}
				}
			}

			cnt++;///<切换到下一个ad值
		}


	}


}


/**********************************************************************
								结束
***************************************************************/

const key_interface_t key_ad_info = {
    .key_type = Key_Type_AD,
    .key_init = ad_key_init,
    .key_scan = ad_key_scan,
};
