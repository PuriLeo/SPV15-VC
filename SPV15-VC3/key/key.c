/**
* @file  		key.c
* @brief     	TBD
* @details		TBD
* @author      	Aamu
* @date        	2023-08-10 14:23
* @version     	V0.0
* @copyright    Copyright (c) 2017-2023  SpaceTouch Inc.
*/
#include "key.h"
#include "msg.h"
#include "circular_buf.h"
#if KEY_IO_EN
#include "key_io.h"
#endif
#if KEY_AD_EN
#include "key_ad.h"
#endif
#if KEY_MATRIX_EN
#include "key_matrix.h"
#endif
#if KEY_TOUCH_EN
#include "key_touch.h"
#endif

#define LOG_TAG_CONST       NORM
#define LOG_TAG             "[key]"
#include "log.h"
#include "app_config.h"

static u16 (*key_msg_filter)(u8, u8) = NULL;

#define	KEY_BITMAP_LEN	((KEY_NUM + 31) / 32)

static uint32_t key_bitmap_buf[KEY_BITMAP_LEN] = {0};
static uint8_t key_down_cnt[KEY_NUM] = {0};

#if (KEY_DOUBLE_CLICK_EN > 0)
static uint8_t key_gap_cnt[KEY_NUM] = {0};
#endif

static const key_interface_t *key_list[] = {
#if KEY_IO_EN
	&key_io_info,
#endif
#if KEY_AD_EN
    &key_ad_info,
#endif
#if KEY_MATRIX_EN
	&key_matrix_info,
#endif
#if KEY_IR_EN

#endif
#if KEY_TOUCH_EN
	&key_touch_info,
#endif
};

void key_table_sel(void *msg_filter)
{
	cpu_enter_critical();
    key_msg_filter = msg_filter;
    cpu_exit_critical();
}

void key_init(void)
{
#if (KEY_IO_EN || KEY_AD_EN || KEY_MATRIX_EN || KEY_IR_EN||KEY_TOUCH_EN)


#if (KEY_AD_EN||KEY_TOUCH_EN)
    gpadc_irq_init(IRQ_Priority_4);
    gpadc_touch_init(0xf);
#endif

    for (int i = 0; i < (sizeof(key_list) / sizeof(key_list[0])); i++)
    {
        if (key_list[i]->key_init) {
            key_list[i]->key_init();
        }
    }




#endif
}

/*----------------------------------------------------------------------------*/
/**@brief   按键-消息转换函数
   @param   key_status：按键状态
   @param   key_num：最后按键值
   @return  void
   @note
*/
/*----------------------------------------------------------------------------*/
static void key2msg_emit(u8 key_status, u8 key_num)
{
	key_printf("key_status:%d key_num:%d\n", key_status, key_num);

	if (key_msg_filter)
	{
		u16 msg = key_msg_filter(key_status, key_num);
		if (msg != NO_MSG)
		{
//			d_key_voice_kick();
			int ret = post_msg(1, msg);
			if (ret != 0)
			{
				key_printf("error !!! msg pool full \n");
			}
		}
	}
}

//采样率16khz
//有按键按，<630cycles
//无按键按下 <450cycles
void key_scan(void)
{
    for (uint32_t i = 0; i < (sizeof(key_list) / sizeof(key_list[0])); i++)
    {
        if (key_list[i]->key_scan)
        {
            key_list[i]->key_scan(key_bitmap_buf);
        }
    }

#if (KEY_AD_EN||KEY_TOUCH_EN)
    gpadc_touch_start();
#endif

    uint32_t key_idx = 0;
    for(uint32_t bmp_idx=0;bmp_idx<KEY_BITMAP_LEN;bmp_idx++)
    {
    	uint32_t key_bitmap = key_bitmap_buf[bmp_idx];
    	for(uint32_t bit_idx=0;bit_idx<32;bit_idx++)
    	{
    		uint32_t key_status = Key_Status_None;
    		if(key_bitmap & (1u << bit_idx))
    		{
    			if(key_down_cnt[key_idx] < UINT8_MAX)
    			{
    				key_down_cnt[key_idx]++;
    			}

				if(key_down_cnt[key_idx] == KEY_SHORT_CNT)
				{
					key_status = Key_Status_Short;	//短按
				}
				else if(key_down_cnt[key_idx] == KEY_LONG_CNT)
				{
					key_status = Key_Status_Long;	//长按
				}
				else if(key_down_cnt[key_idx] == (KEY_LONG_CNT + KEY_HOLD_CNT))
				{
					key_status = Key_Status_Hold;	//连按
					key_down_cnt[key_idx] = KEY_LONG_CNT;
				}
    		}
    		else
    		{
    			if(key_down_cnt[key_idx] >= KEY_LONG_CNT)
				{
					key_status = Key_Status_Long_Up;	//长按抬起
				}
    			else if(key_down_cnt[key_idx] >= KEY_SHORT_CNT)
				{
					key_status = Key_Status_Short_Up;	//短按抬起
				}
    			key_down_cnt[key_idx] = 0;
    		}

#if (KEY_DOUBLE_CLICK_EN > 0)
			if(key_status == Key_Status_Short_Up)
			{
				if(key_gap_cnt[key_idx] == 0)	//启动双击间隔计数
				{
					key_status = Key_Status_None;	//进入双击判断，不上报此次短按抬起
					key_gap_cnt[key_idx] = 1;
				}
				else if(key_gap_cnt[key_idx] < KEY_DOUBLE_CLICK_CNT)	//判断间隔是否符合双击条件
				{
					key_status = Key_Status_Double;	//双击
					key_gap_cnt[key_idx] = 0;
				}
			}
			else
			{
				if(key_gap_cnt[key_idx] > 0)	//如果双击间隔计数已启动，则无按键按下时，也进行间隔计数
				{
					if(key_gap_cnt[key_idx] < KEY_DOUBLE_CLICK_CNT)
					{
						key_gap_cnt[key_idx]++;
					}
					if(key_gap_cnt[key_idx] >= KEY_DOUBLE_CLICK_CNT)	//计数值已超出双击间隔，不可能符合双击条件
					{
						key_status = Key_Status_Short_Up;	//上报上次的短按抬起
						key_gap_cnt[key_idx] = 0;
					}
				}
			}
#endif
			if(key_status != Key_Status_None)
			{
				key2msg_emit(key_status,key_idx);
			}

    		key_idx++;
    		if(key_idx >= KEY_NUM)
    		{
    			break;
    		}
    	}
    }
}
