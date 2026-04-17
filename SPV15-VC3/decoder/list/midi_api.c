/**
* @file  		midi_api.c
* @brief     	TBD
* @details		TBD
* @author      	阿木
* @date        	2024-09-23 11:26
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
#include "app_modules.h"

#include "msg.h"

#define LOG_TAG_CONST       MIDI_API_C
#define LOG_TAG             "[MIDI_api_c]"
#include "log.h"
#include "app_config.h"

void musci_play_noteon_hook(uint32_t ch,uint32_t note,uint32_t velocity)
{

	post_msg(4, MSG_MIDI_NOTEON,ch,note,velocity);
}

void musci_play_noteoff_hook(uint32_t ch,uint32_t note)
{
	post_msg(4, MSG_MIDI_NOTEOFF,ch,note,0);
}


const u8 midi_evt[10] = {

};

dec_obj *dec_midi_hld;
const struct if_decoder_io midi_dec_io0 = {
    &dec_midi_hld,
    mp_input,
    mp_output,
};

#define MIDI_OBUF_SIZE (DSM_PACKET_SIZE*2)
#define MIDI_KICK_SIZE (MIDI_OBUF_SIZE - 2*DSM_PACKET_SIZE)

#define MIDI_CAL_BUF ((void*)&midi_decode_buff[0])

extern char __overlay_midi_start;
extern char __overlay_midi_end;
u32 midi_decode_api(void *p_file,void **p_dec, void *p_dp_buf)
{
	u16 *obuf_midi;
	u32 *midi_decode_buff;
	u32 buff_len,i;
	decoder_ops_t *ops;
	log_info("midi_decode_api\r\n");

	int32_t over_size = (int32_t)(&__overlay_midi_end-&__overlay_midi_start);
	over_size = (over_size+(sizeof(void*)-1UL))&(~(sizeof(void*)-1UL));
	kss_heap_revise_size(-over_size);//修改heap的位置，暂放此处

	dec_midi_hld=NULL;
	dec_midi_hld = (dec_obj *)kss_calloc(1,sizeof(dec_obj));
	if(dec_midi_hld==NULL)
	{
		log_error("dec_midi_hld is NULL\r\n");
		return -1;
	}

	obuf_midi=NULL;
	obuf_midi = (u16 *)kss_calloc(MIDI_OBUF_SIZE/sizeof(s16),sizeof(s16));
	if(obuf_midi==NULL)
	{
		log_error("obuf_midi is NULL\r\n");
		return -2;
	}

    dec_midi_hld->type = D_TYPE_MIDI;
    dec_midi_hld->function = DEC_FUNCTION_FF_FR;

    ops = get_midi_ops();

    //设置midi最大polyphony
    ops->dec_confing(0,SET_MIDI_POLYPHONY_LEN,(void*)DECODER_MIDI_POLYPHONY);

    buff_len = ops->need_dcbuf_size();
    buff_len = (buff_len+3)&(~3UL);
    log_debug("buff_len:%d\r\n",buff_len);
    midi_decode_buff = NULL;
    midi_decode_buff = (u32 *)kss_calloc(buff_len/sizeof(u32),sizeof(u32));
	if(midi_decode_buff == NULL)
	{
		log_error("midi_decode_buff is NULL\r\n");
		return -3;
	}

	dec_midi_hld->p_file       = p_file;				//文件句柄
	dec_midi_hld->sound.p_obuf = obuf_midi;				//音频输出地址
	dec_midi_hld->sound.p_obuf_len = MIDI_OBUF_SIZE/sizeof(s16);
	dec_midi_hld->sound.para   = MIDI_KICK_SIZE;		//音频参数
	dec_midi_hld->p_dbuf       = MIDI_CAL_BUF;			//解码信息缓存
	dec_midi_hld->dec_ops      = ops;					//解码操作接口
	dec_midi_hld->event_tab    = (u8 *)&midi_evt[0];	//可用事件表
	dec_midi_hld->p_dp_buf     = p_dp_buf;			//断点信息buf

    u32 ret=ops->open(MIDI_CAL_BUF, &midi_dec_io0, p_dp_buf);
    log_debug("open:%d\r\n",ret);
    if(ops->format_check(MIDI_CAL_BUF))
    {
    	log_error("file isnt MIDI\r\n");
    	return -4;
    }

    ops->dec_confing(MIDI_CAL_BUF,SET_MIDI_NOTEON_HOOK,
    		(void*)musci_play_noteon_hook);
    ops->dec_confing(MIDI_CAL_BUF,SET_MIDI_NOTEOff_HOOK,
    		(void*)musci_play_noteoff_hook);

    regist_dsm_channel(&dec_midi_hld->sound, kick_decoder);//注册到DAC;
    i = ops->get_dec_inf(MIDI_CAL_BUF)->sr;                //获取采样率
    dec_midi_hld->sr = i;
    *p_dec = (void *)dec_midi_hld;

    return 0;
}

void midi_decode_release()
{

	if(dec_midi_hld!=NULL)
	{
		int32_t over_size = (int32_t)(&__overlay_midi_end-&__overlay_midi_start);
		over_size = (over_size+(sizeof(void*)-1UL))&(~(sizeof(void*)-1UL));
		kss_heap_revise_size(over_size);//修改heap的位置，暂放此处
		if(dec_midi_hld->p_dbuf!=NULL)
		{
			kss_free(dec_midi_hld->p_dbuf);
		}
		if(dec_midi_hld->sound.p_obuf!=NULL)
		{
			kss_free(dec_midi_hld->sound.p_obuf);
		}
		unregist_dsm_channel(&dec_midi_hld->sound);
		kss_free(dec_midi_hld);
		dec_midi_hld=NULL;
	}
}


