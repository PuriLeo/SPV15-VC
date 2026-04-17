/**
* @file  		decoder_api.c
* @brief     	TBD
* @details		TBD
* @author      	阿木
* @date        	2026-01-13 15:29
* @version     	V1.0
* @copyright    Copyright (c) 2017-2024  SpaceTouch Inc.
* +v1.0
*  增加CSP（连续平滑播放）功能
*  当只有一个音频通道，加快切歌时间间隔（理论最大间隔32ms）
*/
#include "platform.h"
#include "decoder_mge.h"
#include "decoder_api.h"
#include "dsm.h"
#include "dsm_api.h"
#include "decoder_msg_tab.h"
#include "src_api.h"
#include "tsps_api.h"
#include "heap.h"
#include "hwi.h"
#include "vfs.h"
#include "hwi.h"
#include "msg.h"

#include "kss_ae_harmonic_enhancer.h"

#define LOG_TAG_CONST       DECODER_API
#define LOG_TAG             "[decoder_api]"
#include "log.h"
#include "app_config.h"

u32 dec_hld_tab[] =
{
	NULL_LST
	MP3_LST
	S1A_LST
	MIDI_LST
	NULL_LST
	MIDI_CTRL_LST
	NULL_LST
	NULL_LST
	NULL_LST
	NULL_LST
	NULL_LST
	NULL_LST
	NULL_LST
	NULL_LST
	IMA_LST
	NULL_LST
    WAV_LST
	NULL_LST
	NULL_LST
	NULL_LST
	NULL_LST
	NULL_LST
	NULL_LST
	NULL_LST
	NULL_LST
	NULL_LST
	NULL_LST
	NULL_LST
	NULL_LST
	NULL_LST
	NULL_LST
	NULL_LST
	NULL_LST
	VBS_LST
	CLT_LST
};

const u32 decoder_tab[] =
{
	NULL_API
	MP3_API
	S1A_API
	MIDI_API
	NULL_API
	MIDI_CTRL_API
	NULL_API
	NULL_API
	NULL_API
	NULL_API
	NULL_API
	NULL_API
	NULL_API
	NULL_API
	IMA_API
	NULL_API
	WAV_API
	NULL_API
	NULL_API
	NULL_API
	NULL_API
	NULL_API
	NULL_API
	NULL_API
	NULL_API
	NULL_API
	NULL_API
	NULL_API
	NULL_API
	NULL_API
	NULL_API
	NULL_API
	NULL_API
	VBS_API
	CLT_API
};


const u32 decoder_mutual[]=
{
	NULL_MUT_TAB
	MP3_MUT_TAB
	S1A_MUT_TAB
	MIDI_MUT_TAB
	NULL_MUT_TAB
	MIDI_CTRL_MUT_TAB
	NULL_MUT_TAB
	NULL_MUT_TAB
	NULL_MUT_TAB
	NULL_MUT_TAB
	NULL_MUT_TAB
	NULL_MUT_TAB
	NULL_MUT_TAB
	NULL_MUT_TAB
	IMA_MUT_TAB
	NULL_MUT_TAB
	WAV_MUT_TAB
	NULL_MUT_TAB
	NULL_MUT_TAB
	NULL_MUT_TAB
	NULL_MUT_TAB
	NULL_MUT_TAB
	NULL_MUT_TAB
	NULL_MUT_TAB
	NULL_MUT_TAB
	NULL_MUT_TAB
	NULL_MUT_TAB
	NULL_MUT_TAB
	NULL_MUT_TAB
	NULL_MUT_TAB
	NULL_MUT_TAB
	NULL_MUT_TAB
	NULL_MUT_TAB
	VBS_MUT_TAB
	CLT_MUT_TAB
};


void *decoder_p[DSM_CHANNEL_NUMBER];
void *decoder_p_workbuf[DSM_CHANNEL_NUMBER];


void *decoder_src_p[DSM_CHANNEL_NUMBER];

void *decoder_tsps_p;

u8 current_postfix[DSM_CHANNEL_NUMBER];//通道0使用

extern void decoder_kick_dsm();
void decoder_init()
{

	log_debug("decoder_init\r\n");


	for(int i=0;i<DSM_CHANNEL_NUMBER;i++)
	{
		decoder_p[i]=NULL;
		decoder_p_workbuf[i]=NULL;
	}

#if DSM_CHANNEL_NUMBER>1
	log_debug("decoder 1 buf alloc\r\n");
#if defined(DECODER_SRC_EN) && (DECODER_SRC_EN)
	decoder_p_workbuf[1] = kss_malloc(2000);
#else
#if defined(DECODER_TSPS_CH) && (DECODER_TSPS_CH==1)
	decoder_p_workbuf[1] = kss_malloc(1500);
#else
	decoder_p_workbuf[1] = kss_malloc(1000);
#endif
#endif
#endif

#if defined(DECODER_SRC_EN) && (DECODER_SRC_EN)
	log_debug("resample buf alloc\r\n");
	for(int i=0;i<DSM_CHANNEL_NUMBER;i++)
	{
		decoder_src_p[i] = kss_malloc(sizeof(src_buff));
	}
#endif

#if defined(DECODER_TSPS_EN) && (DECODER_TSPS_EN)

	tsps_struct_ops *tsps_ops = get_tsps_context();
	int32_t need_size = tsps_ops->need_buf(DSM_PACKET_SIZE);
	log_debug("tsps buf alloc:%d\r\n",need_size);
	decoder_tsps_p = NULL;
	decoder_tsps_p = kss_malloc(need_size);
	if(decoder_tsps_p==NULL)
	{
		log_error("tsps init error\r\n");
	}
#endif

	hwi_install(IRQ_Source_MSIP, (void (*)())decoder_soft0_isr, IRQ_Priority_0);


	SoC_Runtime->DECODER_SEQ = 0;

	decoder_kick_dsm();
	kick_decoder();
}



dec_obj *decoder_io(void *pfile, u32 dec_ctl, dp_buff *dbuff, u8 loop)
{

	u32(*fun)(void *, void **, void *)=NULL;
	s32 res=-1;
	dec_obj *p_dec = NULL;
	sound_out_obj *p_curr_sound = NULL;
	res = -1;//E_DECODER;

	int dec_ch=0;

	vfs_attr_t attr;
	if(pfile!=NULL)
	{
		int32_t err = vfs_get_attrs(pfile, &attr);
		if(err)
		{
			log_info("get attr err:0x%X\r\n",err);
		}
	}
	else
	{
		attr.type = FileAttribute_KeySoundfont;
	}



	player_file_attribute_t f_atr= attr.type;

	log_info("f_atr:%d\r\n",f_atr);
	for(int i=0;i<DSM_CHANNEL_NUMBER;i++)
	{
		log_info("current_postfix[%d]:%d\r\n",i,current_postfix[i]);
	}


	u32 dec_bit=0;
	switch(f_atr)
	{
	case FileAttribute_MP3:dec_bit = BIT_MP3;break;
	case FileAttribute_S1A:dec_bit = BIT_S1A;break;
	case FileAttribute_MIDI:dec_bit = BIT_MIDI;break;
	case FileAttribute_KeySoundfont:dec_bit = BIT_MIDI_CTRL;break;
	case FileAttribute_IMA:dec_bit = BIT_IMA;break;
	case FileAttribute_WAV:dec_bit = BIT_WAV;break;
	case FileAttribute_VBS:dec_bit = BIT_VBS;break;
	case FileAttribute_CLT:dec_bit = BIT_CLT;break;

	default:dec_bit=0;break;
	}

	log_info("dec_ctl:%x\r\n",dec_ctl);
	log_info("dec_bit:%x\r\n",dec_bit);
	if((dec_ctl&dec_bit)==0)
	{
		f_atr = FileAttribute_None;
	}
	log_info("f_atr:%d\r\n",f_atr);
	if(f_atr==FileAttribute_MP3||
		f_atr==FileAttribute_S1A||
		f_atr==FileAttribute_MIDI||
		f_atr==FileAttribute_KeySoundfont||
		f_atr==FileAttribute_VBS ||
		f_atr==FileAttribute_CLT
		)
	{
		dec_ch=0;

		void (*release_func)(void) ;
		release_func = (void (*)())decoder_mutual[current_postfix[0]];
		if(release_func!=NULL)
		{
			release_func();
		}


		current_postfix[0] = f_atr;

		if(f_atr==FileAttribute_S1A)
		{

#if defined(DECODER_S1A_EN) && (DECODER_S1A_EN)
			dsm_sr_set(16000);
#endif
		}
		else if(f_atr==FileAttribute_MP3)
		{
#if defined(DECODER_MP3_EN) && (DECODER_MP3_EN)
			dsm_sr_set(16000);
#endif
		}
		else if(f_atr==FileAttribute_VBS)
		{
#if defined(DECODER_VBS_EN) && (DECODER_VBS_EN)
			dsm_sr_set(16000);
#endif
		}
		else if(f_atr==FileAttribute_CLT)
		{
#if defined(DECODER_CLT_EN) && (DECODER_CLT_EN)
			dsm_sr_set(32000);
#endif
		}
		else if(f_atr==FileAttribute_MIDI)
		{
#if defined(DECODER_MIDI_EN) && (DECODER_MIDI_EN)
			dsm_sr_set(32000);

#endif
		}
		else if(f_atr==FileAttribute_MIDI)
		{
#if defined(DECODER_MIDI_CTRL_EN) && (DECODER_MIDI_CTRL_EN)
			dsm_sr_set(32000);
#endif
		}

		fun = (u32(*)(void *, void **, void *))decoder_tab[f_atr];
		decoder_p[0]=(void*)dec_hld_tab[f_atr];

	}
#if DSM_CHANNEL_NUMBER>1
	else if(f_atr==FileAttribute_WAV||
			f_atr==FileAttribute_IMA)
	{
		log_info("f_atr:%d\n",f_atr);
		dec_ch=1;

		void (*release_func)(void) ;
		release_func = (void (*)())decoder_mutual[current_postfix[1]];
		if(release_func!=NULL)
		{
			release_func();
		}


		current_postfix[1] = f_atr;


		p_dec = (dec_obj *)decoder_p_workbuf[1];
		if(f_atr==FileAttribute_WAV)
		{
#if defined(DECODER_WAV_EN) && (DECODER_WAV_EN)


#endif
		}
		else if(f_atr==FileAttribute_IMA)
		{
#if defined(DECODER_IMA_EN) && (DECODER_IMA_EN)

#endif
		}

		fun = (u32(*)(void *, void **, void *))decoder_tab[f_atr];
		decoder_p[1]=(void*)dec_hld_tab[f_atr];

	}
#else

#endif

	log_info("dsm sr:%d\r\n",dsm_sr_read());

	if(fun!=NULL)
	{
		res = fun(pfile, (void **)(&p_dec), check_dp(dbuff));
		decoder_p_workbuf[dec_ch] = (void *)p_dec;

		log_info("dec_ch,res:%d,%d\r\n",dec_ch,res);
		if (0 == res)
		{
			uint8_t *soc_addr = (uint8_t *)&SoC_Runtime->DECODER_SEQ;
			soc_addr[dec_ch]++;

		}
		else
		{

		}
	}


	if(res==0)
	{


		uint32_t fsize=attr.fsize;

		if (fsize)
		{
			decoder_set_file_size(p_dec, fsize);
		}

		p_curr_sound = &p_dec->sound;

		p_curr_sound->enable = 0;

#if defined(DECODER_TSPS_EN) && (DECODER_TSPS_EN)
		if(decoder_tsps_p!=NULL
		&& (f_atr!=FileAttribute_MIDI)
		)
		{
			if((dec_ch==DECODER_TSPS_CH) && (  dec_ctl & BIT_TSPS))
			{
				p_curr_sound->effect = tsps_api(decoder_tsps_p,p_dec->sr,DSM_PACKET_SIZE,(1.0f)*(1UL<<29),(1.0f)*(1UL<<29));
				if (NULL != p_curr_sound->effect)
				{
					p_curr_sound->enable |= B_DEC_EFFECT;

				}
			}

		}

#endif

		p_dec->sound.enable |= B_DEC_ENABLE | B_DEC_KICK | B_DEC_FIRST;


		for(int i=0;i<DSM_CHANNEL_NUMBER;i++)
		{

			dec_obj *dec = (dec_obj *)decoder_p_workbuf[i];
			if(dec!=NULL)
			{
				log_info("src i:%d\r\n",i);
				dec->src_effect =decoder_src_p[i];
#if defined(DECODER_SRC_EN) && (DECODER_SRC_EN)
				if(dsm_sr_read()!=dec->sr)//需要上采样
				{

					log_info("need resample:%d->%d\r\n",dec->sr,dsm_sr_read());
					link_src_sound(&p_dec->sound,
					(void **) &dec->src_effect,
					dec->sr,
					dsm_sr_read(),
					(void *)GET_SRC_OPS()
					);
				}
#endif
			}

		}

		clear_dp(dbuff);
		p_dec->loop = loop;

	}
#if FADEIN_EN
	dsm_fade_in_api();
#endif
	return p_dec;
}

void kick_decoder(void)
{
	SysTimer->MSIP |= SysTimer_MSIP_MSIP_Msk;
}

void dsm_kick_decoder(void *sound_hld, void *pkick)
{
	log_debug("dsm_kick_decoder\r\n");
	sound_out_obj *sound_obj;
	sound_obj = sound_hld;
	if((pkick!=NULL) && (sound_obj->enable&B_DEC_KICK))
	{
		log_debug("pkick\n");
		((void(*)())pkick)();

	}
}


static inline int32_t _px_mul_srai_29(int32_t rs1, int32_t rs2)
{ int32_t rd; __asm__ (".insn r 0x5b, 0x7, 0x8, %0, %1, %2" : "=r"(rd) : "r"(rs1), "r"(rs2) : ); return rd; }

#define CYCLE_TEST 0
#if CYCLE_TEST ==1
uint64_t cycles;
#endif
#if DSM_CHANNEL_NUMBER==1
static uint8_t dec_effe_first=0;
#endif
__attribute__((interrupt,aligned(4)))
void decoder_soft0_isr()
{
	nested_irq_enter();

#if CYCLE_TEST ==1
	cycles = brom_get_cycle();
#endif
	log_debug("decoder_soft0_isr\r\n");

//	bit_clr_swi();
	SysTimer->MSIP &= ~SysTimer_MSIP_MSIP_Msk;

	dec_obj *obj;
	audio_decoder_ops *dec_ops;

	for (int dec_i = 0; dec_i < DSM_CHANNEL_NUMBER; dec_i++)
	{
		log_debug("dec_i:%d\r\n",dec_i);
		obj = *((void **)decoder_p[dec_i]);
		if(obj==NULL)
		{
			continue;
		}
		if(obj->sound.enable&B_DEC_PAUSE)
		{
			continue;
		}
		if((obj->sound.enable&B_DEC_RUN_EN)!=B_DEC_RUN_EN)
		{
			continue;
		}
		log_debug("obj:%x\r\n",obj);
		dec_ops = obj->dec_ops;
		log_debug("obj->sound:%x\r\n",obj->sound);
		log_debug("%d,%d\r\n",dsm_get_framelen(),obj->sound.p_obuf_cnt);



		while(dsm_get_framelen()>obj->sound.p_obuf_cnt)
		{

			int32_t s_obuflen = obj->sound.p_obuf_cnt;
			s16 *addr = (s16*)(((uint32_t)obj->sound.p_obuf)+s_obuflen);
			s32 len =(obj->sound.p_obuf_cnt-s_obuflen)/sizeof(s16);
			log_debug("s_obuflen:%d\r\n",s_obuflen);

#if defined(DECODER_TSPS_EN) && (DECODER_TSPS_EN) && defined(DECODER_TSPS_CH)
			tsps_struct_ops *tsps_ops = get_tsps_context();
			int32_t tsps_len=0;
			if(obj->sound.effect!=NULL)
			{
				tsps_len = tsps_ops->get_outlen(obj->sound.effect);
				log_debug("tsps_len:%d\r\n",tsps_len);
			}

			if(tsps_len<=0)
			{
#endif


				log_debug("1:%d\r\n",obj->sound.p_obuf_cnt);
				log_debug("obj->p_dbuf:%x\r\n",obj->p_dbuf);
				log_debug("dec_ops:%x\r\n",dec_ops);
				log_debug("run:%x\r\n",dec_ops->run);
				int dec_ops_run_ret = dec_ops->run(obj->p_dbuf,0);
				uint32_t dec_msg=0;
				int findex=-1;
#if defined(DECODER_CSP) && (DECODER_CSP)
				extern s32 toy_music_csp_file();

				int32_t dec_over_flag=0;///<必须处置为0
				dec_ops->dec_confing(obj->p_dbuf,GET_FILE_DEC_OVER,&dec_over_flag);
				if(dec_over_flag==1)//判断当前解码完成
				{
//					kss_printf("dec_ops_run_ret  %d\r\n",dec_ops_run_ret);
					//初始化下一首
					log_info("len %x %d %d\r\n",obj->sound.p_obuf,obj->sound.p_obuf_cnt,s_obuflen);

					u16 obulen = obj->sound.p_obuf_cnt;


					findex =  toy_music_csp_file();
					obj->sound.p_obuf_cnt=obulen;

					log_info("len %x %d %d\r\n",obj->sound.p_obuf,obj->sound.p_obuf_cnt,s_obuflen);
//					kss_printf("findex %d\r\n",findex);
					if(findex>=0)
					{//下一周播放成功
						//通知可以添加下一个连接的文件
						post_msg(2, MSG_DECODER_CSP,findex);

					}

				}

#endif
				if(findex<0)
				{

					if(dec_ops_run_ret<=0)
					{
						if(dec_ops_run_ret==0)
						{
							switch(current_postfix[dec_i])
							{
							case FileAttribute_MP3:dec_msg = MSG_MP3_FILE_END;break;
							case FileAttribute_S1A:dec_msg = MSG_S1A_FILE_END;break;
							case FileAttribute_MIDI:dec_msg = MSG_MIDI_FILE_END;break;
							case FileAttribute_IMA:dec_msg = MSG_IMA_FILE_END;break;
							case FileAttribute_WAV:dec_msg = MSG_WAV_FILE_END;break;
							case FileAttribute_VBS:dec_msg = MSG_VBS_FILE_END;break;
							case FileAttribute_CLT:dec_msg = MSG_CLT_FILE_END;break;
							default:dec_msg=0;break;
							}
						}
						else
						{
							switch(current_postfix[dec_i])
							{
							case FileAttribute_MP3:dec_msg = MSG_MP3_FILE_ERR;break;
							case FileAttribute_S1A:dec_msg = MSG_S1A_FILE_ERR;break;
							case FileAttribute_MIDI:dec_msg = MSG_MIDI_FILE_ERR;break;
							case FileAttribute_IMA:dec_msg = MSG_IMA_FILE_ERR;break;
							case FileAttribute_WAV:dec_msg = MSG_WAV_FILE_ERR;break;
							case FileAttribute_VBS:dec_msg = MSG_VBS_FILE_ERR;break;
							case FileAttribute_CLT:dec_msg = MSG_CLT_FILE_ERR;break;
							default:dec_msg=0;break;
							}
						}
						uint8_t *soc_addr = (uint8_t *)&SoC_Runtime->DECODER_SEQ;
						post_msg(2, dec_msg,soc_addr[dec_i]);
						log_info("dec_ops_run_ret:%d\r\n",dec_ops_run_ret);
						obj->sound.enable &= ~B_DEC_RUN_EN;
						break;
					}

//					else
//					{
//
//						post_msg(1, MSG_DECODER_IDLE);
//					}
				}

				if(dec_ops_run_ret>0)
				{
					post_msg(1, MSG_DECODER_IDLE);
#if DSM_CHANNEL_NUMBER==1
					dec_effe_first++;
					dec_effe_first = dec_effe_first>200?200:dec_effe_first;
#endif
				}

				addr = (s16*)(((uint32_t)obj->sound.p_obuf)+s_obuflen);
				len =(obj->sound.p_obuf_cnt-s_obuflen)/sizeof(s16);

				log_info("len %d %d %d\r\n",obj->sound.p_obuf_cnt,s_obuflen,len);

#if 0 // s1a 8kbps 音量增大
				if(current_postfix[dec_i]==FileAttribute_S1A)
				{
					dec_inf_t *dec_inf;
					dec_inf = dec_ops->get_dec_inf(obj->p_dbuf);
#define DLE_BR 8000
					if((dec_inf->br>(DLE_BR-1000)) &&
							(dec_inf->br<(DLE_BR+1000)))
					{
						int beta = (int)((1.5f)*(1<<29));
						for(int i=0;i<len;i++)
						{
							int temp = addr[i];
							temp = _px_mul_srai_29(temp,beta);

							temp = temp>32767?32767:temp;
							temp = temp<-32767?-32767:temp;
							addr[i] = temp;
						}
					}
				}
#endif

#if 0//音频传输出
	global_irq_disable();

	{
		uint8_t *addr8 =(uint8_t *)addr;
		for(int i=0;i<len*2;i++)
		{
			while(LOGUARTn->STA & DEV_UARTn_STA_TX_FIFO_FULL);
			LOGUARTn->TX_DAT = addr8[i];
		}
	}

	global_irq_enable();
#endif




#if defined(DECODER_TSPS_EN) && (DECODER_TSPS_EN) && defined(DECODER_TSPS_CH)
			}


			if(dec_i==DECODER_TSPS_CH)
			{
				if(obj->sound.effect!=NULL)
				{
					len = tsps_ops->run(obj->sound.effect,addr,len);
					log_debug("tsps_len:%d\r\n",len);
				}

			}


#endif

#if 1
	kss_ae_harmonic_enhancer((int16_t*)addr,
			(int16_t*)addr,
			len,
			(int32_t)(2.0f*(1L<<29)));   //1.00f~2.00f
#endif

#if defined(DECODER_SRC_EN) && (DECODER_SRC_EN)
			if(obj->sr < dsm_sr_read())
			{

				log_debug("2:%d %d\r\n",obj->sound.p_obuf_cnt,len);
				src_struct_api *src_ops = (src_struct_api *)GET_SRC_OPS();
				log_debug("obj->src_effect:%x\r\n",obj->src_effect);
				len = src_ops->run(obj->src_effect,
						addr,
						len
						);

			}
#if 0//音频传输出
			global_irq_disable();

			{
				uint8_t *addr8 =(uint8_t *)addr;
				for(int i=0;i<len*2;i++)
				{
					while(LOGUARTn->STA & DEV_UARTn_STA_TX_FIFO_FULL);
					LOGUARTn->TX_DAT = addr8[i];
				}
			}

			global_irq_enable();
#endif

#endif


			len = len*sizeof(s16);
			obj->sound.p_obuf_cnt = s_obuflen+len;

			log_debug("3:%d\r\n",obj->sound.p_obuf_cnt);
			log_debug("addr:%x,len:%d\r\n",addr,len);
			log_debug("p_obuf:%x,p_obuf_cnt:%d\r\n",obj->sound.p_obuf,obj->sound.p_obuf_cnt);


		}


	}
#if 1

	//解码器跑完，立即填数，而不在需要时才开始填数
	u8* dsm_addr=dsm_get_addr();
	int32_t dsm_len = dsm_get_framelen();



	fill_dsm_fill(dsm_addr,dsm_len,0);

#if DSM_CHANNEL_NUMBER==1
	if(dec_effe_first<10&&dec_effe_first>0)
	{
		dec_effe_first=10;
		decoder_kick_dsm();
	}
#endif

#endif

#if 0//音频传输出
	global_irq_disable();

	{
		uint8_t *addr =(uint8_t *)dsm_addr;
		for(int i=0;i<dsm_len;i++)
		{
			while(LOGUARTn->STA & DEV_UARTn_STA_TX_FIFO_FULL);
			LOGUARTn->TX_DAT = addr[i];
		}
	}



	global_irq_enable();
#endif

#if CYCLE_TEST ==1
	cycles = brom_get_cycle()-cycles;
	kss_printf("%d ",(int32_t)cycles);
#endif


	nested_irq_exit();
}

void decoder_channel_set(u8 dc)
{

}

void decoder_pause(dec_obj *obj)
{
    if (!if_decoder_is_run(obj)) {
        return;
    }
    obj->sound.enable ^= B_DEC_PAUSE;
    if (0 == (obj->sound.enable & B_DEC_PAUSE)) {
        obj->sound.enable |= B_DEC_KICK;

    }
}

u32 if_decoder_is_run(dec_obj *obj)
{
    if (NULL == obj) {
        return 0;
    }
    return (obj->sound.enable & B_DEC_RUN_EN);
}

u32 if_decoder_pause(dec_obj *obj)
{
    if (NULL == obj) {
        return 1;
    }
    return obj->sound.enable & B_DEC_PAUSE;
}


void decoder_stop_phy(dec_obj *obj, DEC_STOP_WAIT wait, bool fade)
{
    if (NULL == obj) {
        return;
    }
    /* log_info("decode stop\n"); */



#if FADEOUT_EN
    if(obj==decoder_p_workbuf[0])
    {
    	dsm_fade_out_api(wait);
    }
#endif


	obj->sound.enable &= ~B_DEC_RUN_EN;



    if (NO_WAIT != wait)
    {
        log_info("decode stop wait!\n");
        while (obj->sound.enable & B_DEC_OBUF_EN)
        {

            if (false == dsm_cbuff_active(&obj->sound))
            {
                break;
            }
        }
        log_info("decode stop wait ok!\n");
    } else {
         log_info("decode stop no wait!\n");
    }

    unregist_dsm_channel(&obj->sound);
#if (defined(DECODER_SRC_EN) || defined(DECODER_SRC_EN))
//    if (NULL != obj->src_effect) {
//        src_reless(&obj->src_effect);
//    }
#endif

#if DSM_CHANNEL_NUMBER==1
    dec_effe_first=0;
#endif

}

void decoder_stop(dec_obj *obj, DEC_STOP_WAIT wait)
{
    decoder_stop_phy(obj, wait, 1);
}

void decoder_stop_nofade(dec_obj *obj, DEC_STOP_WAIT wait)
{
    decoder_stop_phy(obj, wait, 0);
}

void decoder_stop_now(dec_obj *obj)
{
    decoder_stop_phy(obj, NO_WAIT, 1);
}

void decoder_ff(dec_obj *obj, u8 step)
{
#if 0
    if ((!if_decoder_is_run(obj)) || (!(obj->function & DEC_FUNCTION_FF_FR))) {
        // 不支持快进快退
        return ;
    }
    if (obj->sound.enable & B_DEC_PAUSE) {
        // 如果是暂停状态，改为播放
        decoder_pause(obj);
    }
    // 设置步长
    obj->ff_fr_step = step;
#endif
}

void decoder_fr(dec_obj *obj, u8 step)
{
#if 0
    if ((!if_decoder_is_run(obj)) || (!(obj->function & DEC_FUNCTION_FF_FR))) {
        // 不支持快进快退
        return ;
    }
    if (obj->sound.enable & B_DEC_PAUSE) {
        // 如果是暂停状态，改为播放
        decoder_pause(obj);
    }
    // 设置步长
    obj->ff_fr_step = 0 - step;
#endif
}

void decoder_set_file_size(dec_obj *obj, u32 size)
{
    decoder_ops_t *ops;
    ops = obj->dec_ops;
    AUDIO_FLEN_PARA file_parm;
    file_parm.flen = size;
    ops->dec_confing(obj->p_dbuf, SET_FILE_TOTAL_LEN, &file_parm);
}
