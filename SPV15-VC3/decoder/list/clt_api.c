/**
* @file  		clt_api.c
* @brief     	TBD
* @details		TBD
* @author      	阿木
* @date        	2025-06-23 10:37
* @version     	V0.0
* @copyright    Copyright (c) 2017-2025  SpaceTouch Inc.
*/

#include "dsm.h"
#include "if_decoder_ctrl.h"
#include "decoder_mge.h"
#include "decoder_api.h"
#include "decoder_msg_tab.h"
#include "dsm_api.h"
#include "heap.h"

#define LOG_TAG_CONST       CLT_API_C
#define LOG_TAG             "[clt_api_c]"
#include "log.h"
#include "app_config.h"

#define CMD_RELEASE_HEAP  0x91


dec_obj *dec_clt_hld;
const struct if_decoder_io clt_dec_io0 = {
    &dec_clt_hld,      //input跟output函数的第一个参数，解码器不做处理，直接回传，可以为NULL
    mp_input,
    mp_output,
};

//#if defined(DECODER_SRC_EN) && (DECODER_SRC_EN)
//#define CLT_OBUF_SIZE (DSM_PACKET_SIZE*6)
//#else
//#if defined(DECODER_TSPS_CH) && (DECODER_TSPS_CH==0)
//#define CLT_OBUF_SIZE (DSM_PACKET_SIZE*4)
//#else
#define CLT_OBUF_SIZE (DSM_PACKET_SIZE*2)
//#endif
//#endif


u32 clt_decode_api(void *p_file,void **p_dec, void *p_dp_buf)
{
	u16 *obuf_clt;
	u32 *clt_decode_buff;
	u32 buff_len,i;
	decoder_ops_t *ops;
	log_info("clt_decode_api\r\n");

#define CLT_CAL_BUF ((void*)&clt_decode_buff[0])


	dec_clt_hld=NULL;
	dec_clt_hld = (dec_obj *)kss_calloc(1,sizeof(dec_obj));
	if(dec_clt_hld==NULL)
	{
		log_error("dec_clt_hld is NULL\r\n");
		return -1;//E_S1A_DBUF;
	}

	obuf_clt=NULL;
	obuf_clt = (u16 *)kss_calloc(CLT_OBUF_SIZE/sizeof(s16),sizeof(s16));
	if(obuf_clt==NULL)
	{
		log_error("obuf_mp3 is NULL\r\n");
		return -2;//E_S1A_DBUF;
	}

    dec_clt_hld->type = D_TYPE_CLT;
    dec_clt_hld->function = DEC_FUNCTION_FF_FR;

    ops = get_clt_ops();
	log_debug("ops:%x\r\n",ops);
    buff_len = ops->need_dcbuf_size();
    buff_len = (buff_len+3)&(~3UL);
    log_debug("buff_len:%d\r\n",buff_len);
    clt_decode_buff=NULL;
    clt_decode_buff = (u32 *)kss_calloc(buff_len/sizeof(u32),sizeof(u32));
	if(clt_decode_buff==NULL)
	{
		log_error("clt_decode_buff is NULL\r\n");
		return -3;//E_S1A_DBUF;
	}

    dec_clt_hld->p_file       = p_file;				//文件句柄
    dec_clt_hld->sound.p_obuf = obuf_clt;			//音频输出地址
    dec_clt_hld->sound.p_obuf_len = CLT_OBUF_SIZE/sizeof(s16);
    dec_clt_hld->sound.para   = 0;		//音频参数
    dec_clt_hld->p_dbuf       = CLT_CAL_BUF;			//解码信息缓存
    dec_clt_hld->dec_ops      = ops;					//解码操作接口
    dec_clt_hld->event_tab    = NULL;	//可用事件表
    dec_clt_hld->p_dp_buf     = p_dp_buf;			//断点信息buf

    u32 ret=ops->open(CLT_CAL_BUF, &clt_dec_io0, p_dp_buf);
    log_info("open:%d\r\n",ret);
    if (ops->format_check(CLT_CAL_BUF))
    {
    	log_error("file isnt clt\r\n");
    	return -4;//E_S1A_FORMAT;
    }

    regist_dsm_channel(&dec_clt_hld->sound, kick_decoder);//注册到DAC;
    i = ops->get_dec_inf(CLT_CAL_BUF)->sr;                //获取采样率
    dec_clt_hld->sr = i;
    *p_dec = (void *)dec_clt_hld;

    return 0;
}


void clt_decode_release()
{
	if(dec_clt_hld!=NULL)
	{
		decoder_ops_t *ops;
		ops = get_clt_ops();
		ops->dec_confing(dec_clt_hld->p_dbuf,CMD_RELEASE_HEAP,NULL);

		if(dec_clt_hld->p_dbuf!=NULL)
		{
			kss_free(dec_clt_hld->p_dbuf);
		}
		if(dec_clt_hld->sound.p_obuf!=NULL)
		{
			kss_free(dec_clt_hld->sound.p_obuf);
		}
		unregist_dsm_channel(&dec_clt_hld->sound);
		kss_free(dec_clt_hld);
		dec_clt_hld=NULL;
	}
}
