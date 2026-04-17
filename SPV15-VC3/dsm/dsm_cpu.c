/**
* @file  		dsm_cpu.c
* @brief     	无
* @details		无
* @author      	阿木
* @date        	2024-08-12 14:56
* @version     	V0.0
* @copyright    Copyright (c) 2017-2024  SpaceTouch Inc.
*/

#include "dma.h"
#include "app_modules.h"

#include "dsm.h"
#include "dsm_api.h"
#include "platform.h"
#include "heap.h"

#define LOG_TAG_CONST       DSM_CPU
#define LOG_TAG             "[dsm_cpu]"
#include "log.h"
#include "app_config.h"





#define DSM_OUT_BUF_LEN (DSM_PACKET_SIZE*2)
#if defined(DECODER_CH_SEPARATE)&&(DECODER_CH_SEPARATE==1)
u16 double_dsm_buf[DSM_OUT_BUF_LEN*2];
#else
u16 double_dsm_buf[DSM_OUT_BUF_LEN];
#endif

s32 auout_mode_init(void)
{
	bool ret;
	brom_memset(double_dsm_buf,0,sizeof(double_dsm_buf));

	ret = 0;
	dsm_resource_init((u8 *)double_dsm_buf, DSM_OUT_BUF_LEN*sizeof(u16), DSM_CURR_MODE);

	return ret;
}

void auout_init(u32 sr)
{
	dsm_phy_init(dsm_sr_lookup(sr));


}

void auout_sr_api(u32 sr)
{
	dsm_sr_set(dsm_sr_lookup(sr));
}

void auout_off_api()
{

	dsm_phy_off();
}

