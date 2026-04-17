/**
* @file  		midi_ctrl_api.c
* @brief     	TBD
* @details		TBD
* @author      	阿木
* @date        	2024-10-15 13:49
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

#include "errno-base.h"

#define LOG_TAG_CONST       NORM
#define LOG_TAG             "[midi_ctrl_api]"
#include "log.h"
#include "app_config.h"


dec_obj *dec_midi_ctrl_hld;
u32* midi_ctrl_decode_buff;

#define MIDI_CTRL_CAL_BUF ((void *)&midi_ctrl_decode_buff[0])


const struct if_decoder_io midi_ctrl_io0 = {
    &dec_midi_ctrl_hld,
    mp_input,
    mp_output,
};

#define MIDI_CTRL_OBUF_SIZE (DSM_PACKET_SIZE*2)

extern char __overlay_midi_start;
extern char __overlay_midi_end;
u32 midi_ctrl_api(void *p_file, void **ppdec, void *p_dp_buf)
{
    if (p_file != NULL)
    {
        return E_MIDI_FILEHDL;
    }
    u16* obuf_midi_ctrl;
    decoder_ops_t *ops;
    u32 buff_len;
    u32 *midi_ctrl_decode_buff;

    int32_t over_size = (int32_t)(&__overlay_midi_end-&__overlay_midi_start);
	over_size = (over_size+(sizeof(void*)-1UL))&(~(sizeof(void*)-1UL));
	kss_heap_revise_size(-over_size);//修改heap的位置，TBD 暂放此处

	dec_midi_ctrl_hld=NULL;
	dec_midi_ctrl_hld = (dec_obj *)kss_calloc(1,sizeof(dec_obj));
	if(dec_midi_ctrl_hld==NULL)
	{
		log_error("dec_midi_ctrl_hld is NULL\r\n");
		return -1;
	}

	obuf_midi_ctrl=NULL;
	obuf_midi_ctrl = (u16 *)kss_calloc(MIDI_CTRL_OBUF_SIZE/sizeof(s16),sizeof(s16));
	if(obuf_midi_ctrl==NULL)
	{
		log_error("obuf_midi_ctrl is NULL\r\n");
		return -2;
	}

	dec_midi_ctrl_hld->type = D_TYPE_MIDI;
	dec_midi_ctrl_hld->function = 0;

    ops = get_midi_ctrl_ops();
    buff_len = ops->need_dcbuf_size();
    buff_len = (buff_len+3)&(~3UL);
    midi_ctrl_decode_buff = NULL;
    midi_ctrl_decode_buff = (u32 *)kss_calloc(buff_len/sizeof(u32),sizeof(u32));
	if(midi_ctrl_decode_buff == NULL)
	{
		log_error("midi_decode_buff is NULL\r\n");
		return -3;
	}

	dec_midi_ctrl_hld->p_file       = p_file;				//文件句柄
	dec_midi_ctrl_hld->sound.p_obuf = obuf_midi_ctrl;				//音频输出地址
	dec_midi_ctrl_hld->sound.p_obuf_len = MIDI_CTRL_OBUF_SIZE/sizeof(s16);
	dec_midi_ctrl_hld->sound.para   = 0;		//音频参数
	dec_midi_ctrl_hld->p_dbuf       = MIDI_CTRL_CAL_BUF;			//解码信息缓存
	dec_midi_ctrl_hld->dec_ops      = ops;					//解码操作接口
	dec_midi_ctrl_hld->event_tab    = 0;	//可用事件表
	dec_midi_ctrl_hld->p_dp_buf     = p_dp_buf;			//断点信息buf

	u32 ret=ops->open(MIDI_CTRL_CAL_BUF, &midi_ctrl_io0, p_dp_buf);
	log_debug("open:%d\r\n",ret);
	if(ret!=0)
	{
		log_error(" MIDI keyboard fail\r\n");
		return -4;
	}
	regist_dsm_channel(&dec_midi_ctrl_hld->sound, kick_decoder);
	dec_midi_ctrl_hld->sr = 32000;
	*ppdec = (void *)dec_midi_ctrl_hld;

	return 0;
}

void midi_ctrl_release()
{

	if(dec_midi_ctrl_hld!=NULL)
	{
		int32_t over_size = (int32_t)(&__overlay_midi_end-&__overlay_midi_start);
		over_size = (over_size+(sizeof(void*)-1UL))&(~(sizeof(void*)-1UL));
		kss_heap_revise_size(over_size);//修改heap的位置， 暂放此处
		if(dec_midi_ctrl_hld->p_dbuf!=NULL)
		{
			kss_free(dec_midi_ctrl_hld->p_dbuf);
		}
		if(dec_midi_ctrl_hld->sound.p_obuf!=NULL)
		{
			kss_free(dec_midi_ctrl_hld->sound.p_obuf);
		}
		unregist_dsm_channel(&dec_midi_ctrl_hld->sound);
		kss_free(dec_midi_ctrl_hld);
		dec_midi_ctrl_hld=NULL;
	}
}
