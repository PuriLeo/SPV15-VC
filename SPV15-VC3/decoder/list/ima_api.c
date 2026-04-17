/**
* @file  		ima_api.c
* @brief     	TBD
* @details		TBD
* @author      	阿木
* @date        	2024-09-25 17:57
* @version     	V0.0
* @copyright    Copyright (c) 2017-2024  SpaceTouch Inc.
*/
#ifndef DSM_IMA_API_C_
#define DSM_IMA_API_C_

#include "dsm.h"
#include "if_decoder_ctrl.h"
#include "decoder_mge.h"
#include "decoder_api.h"
#include "decoder_msg_tab.h"
#include "dsm_api.h"
#include "heap.h"

#define LOG_TAG_CONST       IMA_API_C
#define LOG_TAG             "[ima_api_c]"
#include "log.h"
#include "app_config.h"



const u8 ima_evt[10] = {

};

dec_obj *dec_ima_hld;
const struct if_decoder_io ima_dec_io0 = {
    &dec_ima_hld,
    mp_input,
    mp_output,
};

#if defined(DECODER_SRC_EN) && (DECODER_SRC_EN)
#define IMA_OBUF_SIZE 		(DSM_PACKET_SIZE*6)//6的由来，当不足一帧，计算出一帧并长采样
#else
#if defined(DECODER_TSPS_CH) && (DECODER_TSPS_CH==1)
#if defined(__TSNPS) && (__TSNPS==1)
#define IMA_OBUF_SIZE 		(DSM_PACKET_SIZE*4)
#else
#define IMA_OBUF_SIZE 		(DSM_PACKET_SIZE*3)
#endif
#else
#define IMA_OBUF_SIZE 		(DSM_PACKET_SIZE*2)
#endif
#endif

#define IMA_KICK_SIZE		(IMA_OBUF_SIZE - 2*DSM_PACKET_SIZE)


#define IMA_CAL_BUF ((void *)&ima_decode_buff[0])

u32 ima_decode_api(void *p_file, void **p_dec, void *p_dp_buf)
{
	u16* obuf_ima;
	u32* ima_decode_buff;
	u32 buff_len, i;
	decoder_ops_t *ops;
	log_info("ima_decode_api\r\n");
	dec_ima_hld =*p_dec;
	brom_memset(dec_ima_hld, 0, sizeof(dec_obj));

	if(dec_ima_hld==NULL)
	{
		log_error("dec_ima_hld is NULL\r\n");
		return -1;
	}

	obuf_ima=(u16 *)((u8*)(*p_dec)+sizeof(dec_obj));
	if(obuf_ima==NULL)
	{
		log_error("obuf_ima is NULL\r\n");
		return -2;
	}

	dec_ima_hld->type = D_TYPE_IMA;
	dec_ima_hld->function = DEC_FUNCTION_FF_FR;
	ops = get_ima_ops();
	buff_len = ops->need_dcbuf_size();
	buff_len = (buff_len+3)&(~3UL);

	ima_decode_buff=(u32 *)((u8*)(*p_dec)+sizeof(dec_obj)+IMA_OBUF_SIZE);
	if(ima_decode_buff==NULL)
	{
		log_error("ima_decode_buff is NULL\r\n");
		return -3;
	}

    dec_ima_hld->p_file       = p_file;				//文件句柄
    dec_ima_hld->sound.p_obuf = obuf_ima;			//音频输出地址
    dec_ima_hld->sound.p_obuf_len = IMA_OBUF_SIZE/sizeof(s16);
    dec_ima_hld->sound.para   = IMA_KICK_SIZE;		//音频参数
    dec_ima_hld->p_dbuf       = IMA_CAL_BUF;			//解码信息缓存
    dec_ima_hld->dec_ops      = ops;					//解码操作接口
    dec_ima_hld->event_tab    = (u8 *)&ima_evt[0];	//可用事件表
    dec_ima_hld->p_dp_buf     = p_dp_buf;			//断点信息buf

    ops->open(IMA_CAL_BUF, &ima_dec_io0, p_dp_buf);

    if (ops->format_check(IMA_CAL_BUF))
    {
    	log_error("file isnt ima\r\n");
    	//格式检查
		return -4;
	}

    regist_dsm_channel(&dec_ima_hld->sound, kick_decoder);//注册到DAC;
    i = ops->get_dec_inf(IMA_CAL_BUF)->sr;                //获取采样率
    dec_ima_hld->sr = i;
    *p_dec = (void *)dec_ima_hld;
    return 0;
}

void ima_decode_release()
{
	if(dec_wav_hld!=NULL)
	{
		unregist_dsm_channel(&dec_ima_hld->sound);
		dec_wav_hld=NULL;
	}
}

#endif /* DSM_IMA_API_C_ */
