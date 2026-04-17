/**
* @file  		decoder_api.h
* @brief     	TBD
* @details		TBD
* @author      	阿木
* @date        	2024-08-13 15:34
* @version     	V0.0
* @copyright    Copyright (c) 2017-2024  SpaceTouch Inc.
*/
#ifndef DSM_DECODER_API_H_
#define DSM_DECODER_API_H_

#include "typedef.h"
#include "decoder_mge.h"
#include "app_modules.h"


typedef enum
{
	D_TYPE_MP3,
	D_TYPE_S1A,
	D_TYPE_MIDI,
	D_TYPE_IMA,
    D_TYPE_WAV,

	D_TYPE_VBS,
	D_TYPE_CLT,
} DECOER_TYPE ;
#define DEC_FUNCTION_FF_FR		BIT(0)	// 快进快退功能

typedef struct _dp_buff {

    u32 findex;
    u16 crc;
    u16 len;
    union {
        u8 buff[1];
#if defined(DECODER_MP3_EN) && (DECODER_MP3_EN)
        u8 mp3[4];
#endif
#if defined(DECODER_S1A_EN) && (DECODER_S1A_EN)
        u8 s1a[12];
#endif
#if defined(DECODER_MIDI_EN) && (DECODER_MIDI_EN)
        u8 midi[4];
#endif
#if defined(DECODER_IMA_EN) && (DECODER_IMA_EN)
        u8 ima[4];
#endif
#if defined(DECODER_WAV_EN) && (DECODER_WAV_EN)
        u8 wav[4];
#endif
#if defined(DECODER_CLT_EN) && (DECODER_CLT_EN)
        u8 clt[4];
#endif
    };
} dp_buff;

extern dec_obj *dec_mp3_hld;
extern dec_obj *dec_s1a_hld;
extern dec_obj *dec_midi_hld;
extern dec_obj *dec_midi_ctrl_hld;
extern dec_obj *dec_ima_hld;
extern dec_obj *dec_wav_hld;
extern dec_obj *dec_vbs_hld;
extern dec_obj *dec_clt_hld;

//断点函数
bool get_dp(dec_obj *obj, dp_buff *dbuff);
void *check_dp(dp_buff *dbuff);
void clear_dp(dp_buff *dbuff);
void clear_dp_buff(void *buff);


int mp_input(void *priv, u32 addr, void *buf, int len);
int mp_output(void *priv, void *data, int len);
int mp_getsize(void *priv);

int effect_output(void *priv, void *data, int len);
void decoder_init(void);
u32 decoder_set_sr(dec_obj *d_obj);


typedef enum  {//停止解码时，是否需要将DAC中剩余的样点消耗完
    NO_WAIT = 0,
    NEED_WAIT = 1,
} DEC_STOP_WAIT;


extern u32 dec_hld_tab[];
extern const u32 decoder_tab[];

bool dsm_cbuff_active(void *sound_hld);


void decoder_soft0_isr();
void decoder_channel_set(u8 dc);

u32 if_decoder_is_run(dec_obj *obj);
u32 if_decoder_pause(dec_obj *obj);
void decoder_pause(dec_obj *obj);
void decoder_stop(dec_obj *obj, DEC_STOP_WAIT wait);
void decoder_stop_now(dec_obj *obj);


dec_obj *decoder_io(void *pfile, u32 dec_ctl, dp_buff *dbuff, u8 loop);


void decoder_set_file_size(dec_obj *obj, u32 size);	// 设置解码文件长度

#endif /* DSM_DECODER_API_H_ */
