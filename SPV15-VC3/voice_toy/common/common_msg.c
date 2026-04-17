/*
 * @Description: 
 * @Version: 1.0
 * @Author: leo@purichip.com
 * @Date: 2026-03-21 15:52:53
 * @LastEditors: leo@purichip.com
 * @LastEditTime: 2026-03-21 22:29:33
 */
/**
* @file  		common_msg.c
* @brief     	TBD
* @details		TBD
* @author      	阿木
* @date        	2024-10-10 17:06
* @version     	V0.0
* @copyright    Copyright (c) 2017-2024  SpaceTouch Inc.
*/

#include "typedef.h"
#include "dsm_api.h"
#include "toy_main.h"
#include "msg.h"
#include "errno-base.h"
#include "vm_api.h"
#include "key.h"

#define LOG_TAG_CONST       NORM
#define LOG_TAG             "[common_msg]"
#include "log.h"
#include "app_config.h"

void music_vol_update(void)
{
#if VM_EN
	u32 vol = g_vm_dat.user.user_abc;

	if (vol != dsm_vol('r', 0)) {
		vol = dsm_vol('r', 0);
		g_vm_dat.user.user_abc = vol;
		vm_modified(&g_vm_obj);	//标记VM数据已更改
		vm_write(&g_vm_obj);	//写入VM数据
		log_info("vol update to vm : %d\n", vol);
	}
#endif
}

int common_msg_deal(int *msg)
{
	switch (*msg)
	{
	case MSG_DECODER_IDLE:

		music_vol_update();		//在解码器空闲时操作VM保存音量
		//log_info("decoder idle 10-15ms \n");
		break;
	case MSG_20MS:
		key_scan();
		break;
	case MSG_500MS:
        //wdt_clear();
		break;
	case MSG_VOL_UP:
		dsm_vol('+', 255);
		log_info("vol:%d \n", dsm_vol('r', 0));
		break;
	case MSG_VOL_DOWN:
        dsm_vol('-', 255);
        log_info("vol:%d \n", dsm_vol('r', 0));
        break;
	case MSG_NEXT_WORKMODE:
        log_info("MSG_NEXT_WORKMODE\n");
        //app_next_mode();
//        post_msg(1, MSG_CHANGE_WORK_MODE);
		break;
	case MSG_LOW_POWER:
	case MSG_POWER_OFF:
        log_info("MSG_POWER_OFF\n");
        work_mode = TOY_SOFTOFF;
//        post_msg(1, MSG_CHANGE_WORK_MODE);
		break;
	default:
		break;
	}

	return -1;
}
