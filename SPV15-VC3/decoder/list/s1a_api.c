/**
* @file  		s1a_api.c
* @brief     	TBD
* @details		TBD
* @author      	阿木
* @date        	2024-09-06 15:00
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
#include "vfs.h"

#define LOG_TAG_CONST       S1A_API_C
#define LOG_TAG             "[s1a_api_c]"
#include "log.h"
#include "app_config.h"

const u8 s1a_evt[10] = {

};


dec_obj *dec_s1a_hld;//s1a 解码器操作
const struct if_decoder_io s1a_dec_io0 = {
    &dec_s1a_hld,
    mp_input,
    mp_output,
};
#if defined(DECODER_SRC_EN) && (DECODER_SRC_EN)
#define S1A_OBUF_SIZE (DSM_PACKET_SIZE*6)
#else
#if defined(DECODER_TSPS_CH) && (DECODER_TSPS_CH==0)
#define S1A_OBUF_SIZE (DSM_PACKET_SIZE*4)
#else

#if defined(DECODER_CSP) && (DECODER_CSP)
#define S1A_OBUF_SIZE (DSM_PACKET_SIZE*2)
#else
#define S1A_OBUF_SIZE (DSM_PACKET_SIZE*4)
#endif

#endif
#endif


#define S1A_KICK_SIZE (S1A_OBUF_SIZE - 2*DSM_PACKET_SIZE)


#define S1A_CAL_BUF ((void *)&s1a_decode_buff[0])

u32 s1a_decode_api(void *p_file,void **p_dec, void *p_dp_buf)
{
	u16 *obuf_s1a;;
	u32 *s1a_decode_buff;;
	u32 buff_len,i;

	decoder_ops_t *ops;
	log_info("s1a_decode_api\r\n");

	dec_s1a_hld=NULL;
	dec_s1a_hld = (dec_obj *)kss_calloc(1,sizeof(dec_obj));
	if(dec_s1a_hld==NULL)
	{
		log_error("dec_s1a_hld is NULL\r\n");
		return -1;
	}

	obuf_s1a=NULL;
//	obuf_s1a = (u16 *)kss_calloc(S1A_OBUF_SIZE/sizeof(s16),sizeof(s16));
	obuf_s1a = (u16 *)kss_malloc(S1A_OBUF_SIZE);
	if(obuf_s1a==NULL)
	{
		log_error("obuf_s1a is NULL\r\n");
		return -2;
	}


    dec_s1a_hld->type = D_TYPE_S1A;
    dec_s1a_hld->function = DEC_FUNCTION_FF_FR;

    ops = get_s1a_ops();

    buff_len = ops->need_dcbuf_size();
    buff_len = (buff_len+3)&(~3UL);
    log_debug("buff_len:%d\r\n",buff_len);

    s1a_decode_buff=NULL;
    s1a_decode_buff = (u32 *)kss_calloc(buff_len/sizeof(u32),sizeof(u32));
	if(s1a_decode_buff==NULL)
	{
		log_error("s1a_decode_buff is NULL\r\n");
		return -3;
	}



    dec_s1a_hld->p_file       = p_file;				//文件句柄
    dec_s1a_hld->sound.p_obuf = obuf_s1a;			//音频输出地址
    dec_s1a_hld->sound.p_obuf_len = S1A_OBUF_SIZE/sizeof(s16);
    dec_s1a_hld->sound.para 	 = S1A_KICK_SIZE;		//音频参数
    dec_s1a_hld->p_dbuf       = S1A_CAL_BUF;			//解码信息缓存
    dec_s1a_hld->dec_ops      = ops;					//解码操作接口
    dec_s1a_hld->event_tab    = (u8 *)&s1a_evt[0];	//可用事件表
    dec_s1a_hld->p_dp_buf     = p_dp_buf;			//断点信息buf

    u32 ret=ops->open(S1A_CAL_BUF, &s1a_dec_io0, p_dp_buf);
    log_info("open:%d\r\n",ret);
    if (ops->format_check(S1A_CAL_BUF))
    {
    	log_error("file isnt s1a\r\n");
    	return -4;
    }
    vfs_attr_t s1a_attr;
    vfs_get_attrs(p_file,&s1a_attr);
    AUDIO_FLEN_PARA s1a_flen;
    s1a_flen.flen = s1a_attr.fsize;
    log_info("fsize:%d\r\n", s1a_flen.flen);
    ops->dec_confing(S1A_CAL_BUF, SET_FILE_TOTAL_LEN, &s1a_flen);   //配置解码输出通道

    regist_dsm_channel(&dec_s1a_hld->sound, kick_decoder);//注册到DAC;
    i = ops->get_dec_inf(S1A_CAL_BUF)->sr;                //获取采样率
    dec_s1a_hld->sr = i;
    *p_dec = (void *)dec_s1a_hld;

    return 0;
}

void s1a_decode_release()
{
	if(dec_s1a_hld!=NULL)
	{


		if(dec_s1a_hld->p_dbuf!=NULL)
		{
			kss_free(dec_s1a_hld->p_dbuf);
		}
		if(dec_s1a_hld->sound.p_obuf!=NULL)
		{
			kss_free(dec_s1a_hld->sound.p_obuf);
		}
		unregist_dsm_channel(&dec_s1a_hld->sound);
		kss_free(dec_s1a_hld);
		dec_s1a_hld=NULL;
	}
}
