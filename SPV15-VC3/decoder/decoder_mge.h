/**
* @file  		decoder_mge.h
* @brief     	TBD
* @details		TBD
* @author      	阿木
* @date        	2024-08-13 15:30
* @version     	V0.0
* @copyright    Copyright (c) 2017-2024  SpaceTouch Inc.
*/
#ifndef DSM_DECODER_MGE_H_
#define DSM_DECODER_MGE_H_

#include "if_decoder_ctrl.h"
#include "sound_effect_api.h"

typedef struct _dec_obj {
    void *p_file;			//文件句柄
    void *dec_ops;			//解码器的操作接口地址
    void *p_dbuf;			//解码信息buf
    void *p_dp_buf;			//断点信息buf
    u8 *event_tab;			//
    u32 sr;
    sound_out_obj sound;
    void *src_effect;		//采样率控制buf
    u32(*eq)(u32);
    u8 loop;
    u8 type; 				// DECOER_TYPE
    u8 function;			// 解码器支持的功能
    char ff_fr_step;		// 快进快退步长。正数-快进；负数-快退。单位-秒
} dec_obj;

void kick_decoder(void);
void dsm_kick_decoder(void *sound_hld, void *pkick);

#endif /* DSM_DECODER_MGE_H_ */
