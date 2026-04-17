/**
* @file  		mp3_api.c
* @brief     	TBD
* @details		TBD
* @author      	阿木
* @date        	2024-09-19 09:12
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


#define LOG_TAG_CONST       MP3_API_C
#define LOG_TAG             "[mp3_api_c]"
#include "log.h"
#include "app_config.h"



const u8 mp3_evt[10] = {

};

dec_obj *dec_mp3_hld;
const struct if_decoder_io mp3_dec_io0 = {
    &dec_mp3_hld,
    mp_input,
    mp_output,
};
#if defined(DECODER_SRC_EN) && (DECODER_SRC_EN)
#define MP3_OBUF_SIZE (DSM_PACKET_SIZE*6)
#else
#if defined(DECODER_TSPS_CH) && (DECODER_TSPS_CH==0)
#define MP3_OBUF_SIZE (DSM_PACKET_SIZE*4)
#else
#define MP3_OBUF_SIZE (DSM_PACKET_SIZE*2)
#endif
#endif
#define MP3_KICK_SIZE (MP3_OBUF_SIZE - 2*DSM_PACKET_SIZE)


#define MP3_CAL_BUF ((void*)&mp3_decode_buff[0])

u32 mp3_decode_api(void *p_file,void **p_dec, void *p_dp_buf)
{
	u16 *obuf_mp3;
	u32 *mp3_decode_buff;
	u32 buff_len,i;
	decoder_ops_t *ops;
	log_info("mp3_decode_api\r\n");

	dec_mp3_hld=NULL;
	dec_mp3_hld = (dec_obj *)kss_calloc(1,sizeof(dec_obj));
	if(dec_mp3_hld==NULL)
	{
		log_error("dec_mp3_hld is NULL\r\n");
		return -1;
	}

	obuf_mp3=NULL;
	obuf_mp3 = (u16 *)kss_calloc(MP3_OBUF_SIZE/sizeof(s16),sizeof(s16));
	if(obuf_mp3==NULL)
	{
		log_error("obuf_mp3 is NULL\r\n");
		return -2;
	}

    dec_mp3_hld->type = D_TYPE_MP3;
    dec_mp3_hld->function = DEC_FUNCTION_FF_FR;

    ops = get_mp3_ops();
    log_debug("ops:%x\r\n",ops);
    buff_len = ops->need_dcbuf_size();
    buff_len = (buff_len+3)&(~3UL);
    log_debug("buff_len:%d\r\n",buff_len);
    mp3_decode_buff=NULL;
    mp3_decode_buff = (u32 *)kss_calloc(buff_len/sizeof(u32),sizeof(u32));
	if(mp3_decode_buff==NULL)
	{
		log_error("mp3_decode_buff is NULL\r\n");
		return -3;
	}

    dec_mp3_hld->p_file       = p_file;				//文件句柄
    dec_mp3_hld->sound.p_obuf = obuf_mp3;			//音频输出地址
    dec_mp3_hld->sound.p_obuf_len = MP3_OBUF_SIZE/sizeof(s16);
    dec_mp3_hld->sound.para   = MP3_KICK_SIZE;		//音频参数
    dec_mp3_hld->p_dbuf       = MP3_CAL_BUF;			//解码信息缓存
    dec_mp3_hld->dec_ops      = ops;					//解码操作接口
    dec_mp3_hld->event_tab    = (u8 *)&mp3_evt[0];	//可用事件表
    dec_mp3_hld->p_dp_buf     = p_dp_buf;			//断点信息buf

    u32 ret=ops->open(MP3_CAL_BUF, &mp3_dec_io0, p_dp_buf);
    log_info("open:%d\r\n",ret);
    if (ops->format_check(MP3_CAL_BUF))
    {
    	log_error("file isnt MP3\r\n");
    	return -4;
    }

    regist_dsm_channel(&dec_mp3_hld->sound, kick_decoder);//注册到DAC;
    i = ops->get_dec_inf(MP3_CAL_BUF)->sr;                //获取采样率
    dec_mp3_hld->sr = i;
    *p_dec = (void *)dec_mp3_hld;

    return 0;
}

void mp3_decode_release()
{
	if(dec_mp3_hld!=NULL)
	{

		if(dec_mp3_hld->p_dbuf!=NULL)
		{
			kss_free(dec_mp3_hld->p_dbuf);
		}
		if(dec_mp3_hld->sound.p_obuf!=NULL)
		{
			kss_free(dec_mp3_hld->sound.p_obuf);
		}
		unregist_dsm_channel(&dec_mp3_hld->sound);
		kss_free(dec_mp3_hld);
		dec_mp3_hld=NULL;
	}
}
