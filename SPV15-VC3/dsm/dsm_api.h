/**
* @file  		dsm_api.h
* @brief     	TBD
* @details		TBD
* @author      	阿木
* @date        	2024-08-16 14:25
* @version     	V0.0
* @copyright    Copyright (c) 2017-2024  SpaceTouch Inc.
*/
#ifndef DSM_DSM_API_H_
#define DSM_DSM_API_H_

#include "typedefs.h"
#include "dsm.h"

#define DSM_PACKET_SIZE         (32*8)

#define DSM_MODE_AD				1
#define DSM_MODE_BD				0
#define DSM_CURR_MODE			DSM_MODE_AD


bool dsm_mute(bool mute);
s32 dsm_mode_init(u16 vol);
void dsm_init_api(u32 sr);
void dsm_sr_api(u32 sr);
void dsm_off_api(void);
u32 fill_dsm_fill(u8 *buf, u32 len, AUDIO_TYPE type);
u8 dsm_vol(char set, u8 vol);
void dsm_kick_decode();
bool regist_dsm_channel(void *sound, void *kick);
bool unregist_dsm_channel(void *dec_hld);
int32_t dsm_get_framelen();
u8* dsm_get_addr();
void printf_dsm_mge();
/*---------DAC FADE IN & OUT Configuration---------------*/
#ifdef D_MBOX_SDK
#define 	DAC_FADE_ENABLE		0
#else
#define 	DAC_FADE_ENABLE		0
#endif


#if DAC_FADE_ENABLE
void dsm_fade(void);
void dsm_fade_in(void);
void dsm_fade_out(u32 delay);
#define dsm_fade_api        dsm_fade
#define dsm_fade_in_api     dsm_fade_in
#define dsm_fade_out_api    dsm_fade_out

#else

//#define dsm_fade_api()
//#define dsm_fade_in_api()
//#define dsm_fade_out_api(...)

void dsm_fade_in();
void dsm_fade_out(int32_t delay);
#define DSM_FADE_LEN		32
#define dsm_fade_api()
#define dsm_fade_in_api		dsm_fade_in
#define dsm_fade_out_api	dsm_fade_out

#endif

#endif /* DSM_DSM_API_H_ */
