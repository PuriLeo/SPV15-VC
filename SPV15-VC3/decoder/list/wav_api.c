/**
* @file  		wav_api.c
* @brief     	TBD
* @details		TBD
* @author      	阿木
* @date        	2024-08-13 13:54
* @version     	V0.0
* @copyright    Copyright (c) 2017-2024  SpaceTouch Inc.
*/
#include "dsm.h"
#include "if_decoder_ctrl.h"
#include "decoder_mge.h"
#include "decoder_api.h"
#include "decoder_msg_tab.h"
#include "dsm_api.h"
#include "heap.h"


#define LOG_TAG_CONST       WAV_API_C
#define LOG_TAG             "[wav_api_c]"
#include "log.h"
#include "app_config.h"


#define E_WAV_DBUF	  	(0X9050 + 1)
#define E_WAV_FORMAT   	(0X9050 + 2)

#define EVENT_WAV_END       15
#define EVENT_WAV_ERR       16
#define EVENT_WAV_LOOP      17
const u8 wav_evt[10] = {
    EVENT_WAV_END,
    0xff,
    0xff,
    EVENT_WAV_ERR,
    0xff,
    0xff,
    0xff,
    0xff,
    0xff,
    EVENT_WAV_LOOP,
};




dec_obj *dec_wav_hld;//wav 解码器操作
const struct if_decoder_io wav_dec_io0 = {
    &dec_wav_hld,
    mp_input,
    mp_output,
};

#define CMD_SET_DECODE_CH   0x91
typedef struct _PARM_DECODE_CHV_ {
    u32  ch_value;
} PARM_DECODE_CHV;
enum {
    FAST_L_OUT = 0x01,                  //输出左声道
    FAST_R_OUT = 0x02,                  //输出右声道
    FAST_LR_OUT = 0x04                 //输出左右声道混合
};
PARM_DECODE_CHV	parm_nchv;

#if defined(DECODER_SRC_EN) && (DECODER_SRC_EN)
#define WAV_OBUF_SIZE 		(DSM_PACKET_SIZE*6)//6的由来，当不足一帧，计算出一帧并上采样
#else
#if defined(DECODER_TSPS_CH) && (DECODER_TSPS_CH==1)
#define WAV_OBUF_SIZE 		(DSM_PACKET_SIZE*4)
#else
#define WAV_OBUF_SIZE 		(DSM_PACKET_SIZE*4)
#endif
#endif

#define WAV_KICK_SIZE		(WAV_OBUF_SIZE - 2*DSM_PACKET_SIZE)

#define WAV_CAL_BUF ((void *)&wav_decode_buff[0])

u32 wav_decode_api(void *p_file, void **p_dec, void *p_dp_buf)
{
	u16* obuf_wav;
	u32* wav_decode_buff;
	u32 buff_len, i;

	decoder_ops_t *ops;
	log_info("wav_decode_api\r\n");
	dec_wav_hld =*p_dec;
	brom_memset(dec_wav_hld, 0, sizeof(dec_obj));


	if(dec_wav_hld==NULL)
	{
		log_error("dec_wav_hld is NULL\r\n");
		return -1;
	}

	obuf_wav=(u16 *)((u8*)(*p_dec)+sizeof(dec_obj));

	if(obuf_wav==NULL)
	{
		log_error("obuf_wav is NULL\r\n");
		return -2;
	}

	dec_wav_hld->type = D_TYPE_WAV;
	dec_wav_hld->function = DEC_FUNCTION_FF_FR;
	ops = get_wav_ops();
	buff_len = ops->need_dcbuf_size();
	buff_len = (buff_len+3)&(~3UL);

	wav_decode_buff=(u32 *)((u8*)(*p_dec)+sizeof(dec_obj)+WAV_OBUF_SIZE);

	if(wav_decode_buff==NULL)
	{
		log_error("wav_decode_buff is NULL\r\n");
		return -3;
	}

    dec_wav_hld->p_file       = p_file;				//文件句柄
    dec_wav_hld->sound.p_obuf = obuf_wav;			//音频输出地址
    dec_wav_hld->sound.p_obuf_len = WAV_OBUF_SIZE/sizeof(s16);
    dec_wav_hld->sound.para 	 = WAV_KICK_SIZE;		//音频参数
    dec_wav_hld->p_dbuf       = WAV_CAL_BUF;			//解码信息缓存
    dec_wav_hld->dec_ops      = ops;					//解码操作接口
    dec_wav_hld->event_tab    = (u8 *)&wav_evt[0];	//可用事件表
    dec_wav_hld->p_dp_buf     = p_dp_buf;			//断点信息buf

    ops->open(WAV_CAL_BUF, &wav_dec_io0, p_dp_buf);
    if (ops->format_check(WAV_CAL_BUF))
    {
    	log_error("file isnt wav\r\n");
    	//格式检查
		return E_WAV_FORMAT;
	}
    parm_nchv.ch_value = FAST_LR_OUT;
    ops->dec_confing(WAV_CAL_BUF, CMD_SET_DECODE_CH, &parm_nchv);   //配置解码输出通道


    regist_dsm_channel(&dec_wav_hld->sound, kick_decoder);//注册到DAC;
    i = ops->get_dec_inf(WAV_CAL_BUF)->sr;                //获取采样率
    dec_wav_hld->sr = i;
    *p_dec = (void *)dec_wav_hld;
    return 0;
}


void wav_decode_release()
{
	if(dec_wav_hld!=NULL)
	{

		unregist_dsm_channel(&dec_wav_hld->sound);

		dec_wav_hld=NULL;
	}
}
