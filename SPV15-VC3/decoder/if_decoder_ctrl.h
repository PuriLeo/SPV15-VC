/**
* @file  		if_decoder_ctrl.h
* @brief     	TBD
* @details		TBD
* @author      	阿木
* @date        	2024-08-13 14:20
* @version     	V0.0
* @copyright    Copyright (c) 2017-2024  SpaceTouch Inc.
*/
#ifndef __IF_DECODER_CTRL_H__
#define __IF_DECODER_CTRL_H__

#include "typedefs.h"



typedef struct _PARM_RECOVERMODE_ {
    u32  RECOVER_MODE_value;
} PARM_RECOVERMODE;

typedef struct _AUDIO_DECODE_PARA {
    u32 mode;
} AUDIO_DECODE_PARA;

typedef struct _PARM_DECODE_STEPV_ {
    u32  ff_fr_step;
} PARM_DECODE_STEPV;

typedef struct _AUDIO_FLEN_PARA {
    u32 flen;
} AUDIO_FLEN_PARA;

typedef struct _AUDIO_FADE_PARA {
    u32 mode;//0表示不进行任何处理,1代表要fade到0
} AUDIO_FADE_PARA;

#define GET_FILE_DEC_OVER	0X70	//获取文件是否解码完毕

#define SET_FILE_TOTAL_LEN	0x84

#define SET_MIDI_POLYPHONY_LEN	0x94

//  void (*func)(uint32_t ,uint32_t ,uint32_t) 三个参数分别表示通道ch，琴键号note，按下的速度velocity
#define SET_MIDI_NOTEON_HOOK	0XA0	//设置note on钩子函数
//  void (*func)(uint32_t ,uint32_t )	两个参数分别表示通道ch，琴键号note
#define SET_MIDI_NOTEOff_HOOK	0XA1	//设置note off钩子函数



struct if_decoder_io {
    void *priv;
    int(*input)(void *priv, u32 addr, void *buf, int len);
    int(*output)(void *priv, void *data, int len);
//    int(*getsize)(void *priv);
};
typedef struct if_decoder_io IF_DECODER_IO;

typedef struct decoder_inf {
    u16 sr;            ///< sample rate
    u16 br;            ///< bit rate
    u32 nch;           ///<声道
    u32 total_time;     ///<总时间
} dec_inf_t;

typedef struct __audio_decoder_ops {
    char *name;                                                            ///< 解码器名称
    u32(*open)(void *work_buf, const struct if_decoder_io *decoder_io, u8 *bk_point_ptr);  ///<打开解码器
    u32(*format_check)(void *work_buf);						///<格式检查
    u32(*run)(void *work_buf, u32 type);					///<主循环
    dec_inf_t *(*get_dec_inf)(void *work_buf);				///<获取解码信息
    u32(*get_playtime)(void *work_buf);						///<获取播放时间
    u32(*get_bp_inf)(void *work_buf);						///<获取断点信息															//u32 (*need_workbuf_size)() ;							///<获取整个解码所需的buffer
    u32(*need_dcbuf_size)();		                       ///<获取解码需要的buffer
    u32(*need_bpbuf_size)();				                ///<获取保存断点信息需要的buffer
    u32(*dec_confing)(void *work_buf, u32 cmd, void *parm);
} audio_decoder_ops, decoder_ops_t;

audio_decoder_ops *get_mp3_ops();
audio_decoder_ops *get_s1a_ops();
audio_decoder_ops *get_midi_ops();
audio_decoder_ops *get_midi_ctrl_ops();

audio_decoder_ops *get_ima_ops();
audio_decoder_ops *get_wav_ops();

audio_decoder_ops *get_vbs_ops();

audio_decoder_ops *get_clt_ops();
#endif /* __IF_DECODER_CTRL_H__ */
