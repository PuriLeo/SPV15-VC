/*
 * @Description: 
 * @Version: 1.0
 * @Author: leo@purichip.com
 * @Date: 2026-02-06 04:26:55
 * @LastEditors: leo@purichip.com
 * @LastEditTime: 2026-02-09 08:54:12
 */
/**
* @file  		app_modules.h
* @brief     	TBD
* @details		TBD
* @author      	阿木
* @date        	2024-09-27 11:40
* @version     	V0.0
* @copyright    Copyright (c) 2017-2024  SpaceTouch Inc.
*/
#ifndef SRC_APP_MODULES_H_
#define SRC_APP_MODULES_H_

//软件虚拟通道，实现混播使用
#define DSM_CHANNEL_NUMBER 2


#define  DECODER_MP3_EN 0
#define  DECODER_S1A_EN 1

#define  DECODER_MIDI_EN 0
#if DECODER_MIDI_EN==1
#define DECODER_MIDI_POLYPHONY	8
#else
#define DECODER_MIDI_POLYPHONY	0
#endif

#define	 DECODER_MIDI_CTRL_EN 0
#if DECODER_MIDI_EN==1 && DECODER_MIDI_CTRL_EN==1
#error "MIDI,only can enable one"
#endif

#define  DECODER_IMA_EN 		0
#define  DECODER_WAV_EN 		0
#define  DECODER_VBS_EN 		0

#define  DECODER_CLT_EN 		0

#define  DECODER_SRC_EN 		1 ///<只支持[1,2]倍的上采样

#if DECODER_MIDI_CTRL_EN==1
#define  DECODER_TSPS_EN 		0 ///<当使能midi ctrl ,变速变调必须关闭，不然空间不够
#else
#define  DECODER_TSPS_EN 		0 //只作用在一个通道上
#if defined(DECODER_TSPS_EN) && (DECODER_TSPS_EN)
#define  DECODER_TSPS_CH 		0 ///<选择作用的通道，当通道0播放midi，不可选择通道1使能TSPS，空间不够
#endif
#endif


#if DECODER_TSPS_EN==0 && DSM_CHANNEL_NUMBER==2
//双通道下，在不影响另一通道数据情况下，缩短切歌时间间隔，通道间独立淡入淡出
#define DECODER_CH_SEPARATE		0
#endif


#define DECODER_COMB_EN			0


//continuously smoothly playing
#define DECODER_CSP				1

#define SIMPLE_DEC_EN 			1 ///<简单解码应用模式

#define FADEIN_EN				1
#define FADEOUT_EN				1


#define D_MBOX_SDK 0

#endif /* SRC_APP_MODULES_H_ */
