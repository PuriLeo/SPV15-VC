/**
* @file  		dsm.c
* @brief     	无
* @details		无
* @author      	阿木
* @date        	2024-08-09 10:51
* @version     	V0.0
* @copyright    Copyright (c) 2017-2024  SpaceTouch Inc.
*/
#include "wdt.h"
#include "delay.h"
#include "dsm.h"
#include "dsm_api.h"
#include "app_modules.h"

#include "sound_effect_api.h"
#include "decoder_mge.h"
#include "heap.h"
#include "gpio.h"

#define LOG_TAG_CONST       DSM_API
#define LOG_TAG             "[dsm_api]"
#include "log.h"
#include "app_config.h"

typedef struct _DSM_MANAGE
{

	sound_out_obj *sound[DSM_CHANNEL_NUMBER];
	void (*kick[DSM_CHANNEL_NUMBER])(void*);	//kick函数
#if DECODER_CH_SEPARATE==0
	volatile int32_t fade_inout_len;//淡入淡出总音频点数
	volatile int32_t fade_inout_cnt;//淡入淡出点数计数
	volatile int32_t fade_inout_step;//淡入淡出步进
#endif
	u16 vol_phy;								//模拟音量
	u8 ch;										//解码通道数
	u8 vol;										//数字音量
	u8 flag;									//标志位
}DSM_MANAGE;

#define B_DAC_MUTE		BIT(0)
#define B_DAC_FADE_EN   BIT(1)
#define B_DAC_FADE_OUT  BIT(2)

const u16 vol_tab[] = {
    0	,
    164	,
    191	,
    223	,
    260	,
    303	,
    353	,
    412	,
    480	,
    559	,
    652	,
    760	,
    887	,
    1034	,
    1205	,
    1405	,
    1638	,
    1910	,
    2227	,
    2597	,
    3028	,
    3530	,
    4115	,
    4798	,
    5594	,
    6523	,
    7605	,
    8867	,
    10338	,
    12053	,
    14052	,
    16383
};
#define MAX_VOL_LEVEL ((sizeof(vol_tab)/2) - 1)
#define MAX_PHY_VOL   vol_tab[MAX_VOL_LEVEL]

DSM_MANAGE dsm_mge;

s32 dsm_mode_init(u16 vol)
{
	s32 ret;

	brom_memset(&dsm_mge,0,sizeof(dsm_mge));

	dsm_vol(0,vol);
	ret=auout_mode_init();


	return ret;
}

//此函数实现对 DSM 硬件资源和相关寄存器进行初始化，此处会根据 dsm.h 文件中宏定义
//DSM_CURR_MODE 的值来选择开启 DSM 工作模式，开
void dsm_init_api(u32 sr)
{
	auout_init(sr);
}

void dsm_sr_api(u32 sr)
{
	auout_sr_api(sr);
}


void dsm_off_api()
{
	auout_off_api();
}

bool dsm_cbuff_active(void *sound_hld)
{
	sound_out_obj *psound = sound_hld;
	if (psound->enable & (B_DEC_PAUSE | B_DEC_FIRST))
	{

		if ((psound->p_obuf_cnt) >= (psound->p_obuf_len / 2))
		{
			psound->enable &= ~B_DEC_FIRST;
		}
		return false;
	}
	else
	{
		return true;
	}
	return  true;
}
#if DECODER_CH_SEPARATE==0
void dsm_fade(int16_t *pcm,int32_t pcmlen);
#else
void dsm_fade(sound_out_obj *sound,int16_t *pcm,int32_t pcmlen);
#endif
u32 fill_dsm_fill_phy(u8 *buf,u32 len)
{
	u32 i, sp_cnt;
    s32 t_sp;
	s16 *sp_buf;
	s16 *rptr[DSM_CHANNEL_NUMBER];
	u32 olen[DSM_CHANNEL_NUMBER];
	u32 p_cnt[DSM_CHANNEL_NUMBER];
	u32 sp_number = len / sizeof(s16);
	brom_memset(p_cnt, 0, sizeof(p_cnt));
	brom_memset(rptr,  0, sizeof(rptr));
	brom_memset(olen,  0, sizeof(olen));
	brom_memset(buf,   0, len);
	sp_buf = (void *)buf;

//	log_info("fill_dsm_fill_phy dsm_mge.ch %x\r\n",dsm_mge.ch);
	for (i = 0; i < DSM_CHANNEL_NUMBER; i++)
	{
        if (0 == (dsm_mge.ch & BIT(i))) {
            continue;
        }
        rptr[i] = dsm_mge.sound[i]->p_obuf;
        olen[i] = dsm_mge.sound[i]->p_obuf_cnt;
//        log_info("olen[%d]:%d,%x\r\n",i, olen[i],rptr[i]);

        if(0==olen[i])
        {
        	rptr[i]=0;
        }

#if DECODER_CH_SEPARATE==1
	dsm_fade(dsm_mge.sound[i],rptr[i],sp_number);
#endif

	}






	for (sp_cnt = 0; sp_cnt < sp_number; sp_cnt++)
	{

#if DECODER_CH_SEPARATE==1
		t_sp=0;
		if(MAX_PHY_VOL != dsm_mge.vol_phy)
		{
			t_sp = *rptr[1];
			t_sp = ( t_sp* dsm_mge.vol_phy) / (MAX_PHY_VOL + 1);
		}
        if (t_sp > 32767)
        {
            t_sp = 32767;
        } else if (t_sp < -32768)
        {
            t_sp = -32768;
        }
		sp_buf[sp_cnt+len] = t_sp;
#endif

		t_sp = 0;
		for (i = 0; i < DSM_CHANNEL_NUMBER; i++)
		{
			if (0 == rptr[i])
			{
				continue;
			}
			if(0==olen[i])
			{
//				rptr[i] = dsm_mge.sound[i]->p_obuf;
//				olen[i] = dsm_mge.sound[i]->p_obuf_cnt;
//                if (0 == olen[i])
//                {
//                    rptr[i] = 0;
//                }
                continue;
			}

			p_cnt[i]++;
			t_sp += *rptr[i];




			rptr[i]++;
			if ((p_cnt[i] * 2) >= olen[i])
			{
				dsm_mge.sound[i]->p_obuf_cnt=0;

				olen[i] = 0;
				p_cnt[i] = 0;
				rptr[i] = dsm_mge.sound[i]->p_obuf;
				if (0 == olen[i])
				{
					rptr[i] = 0;
				}

			}
		}

		if(MAX_PHY_VOL != dsm_mge.vol_phy)
		{
			t_sp = (t_sp * dsm_mge.vol_phy) / (MAX_PHY_VOL + 1);
		}
		t_sp += sp_buf[sp_cnt];
//		if(out_test_flag) t_sp=-30000;
//		else t_sp = 30000;
        if (t_sp > 32767)
        {
            t_sp = 32767;
        } else if (t_sp < -32768)
        {
            t_sp = -32768;
        }
        sp_buf[sp_cnt] = t_sp;

	}

#if DECODER_CH_SEPARATE==0
	dsm_fade(sp_buf,sp_number);
#else

#endif

	for (i = 0; i < DSM_CHANNEL_NUMBER; i++)
	{
		if(0 == (dsm_mge.ch & BIT(i)))
		{
			continue;
		}
		if(0!=rptr[i])
		{
			dsm_mge.sound[i]->p_obuf_cnt-= p_cnt[i] * 2;
			brom_memcpy(dsm_mge.sound[i]->p_obuf,
					((u8*)dsm_mge.sound[i]->p_obuf)+p_cnt[i] * 2,
					dsm_mge.sound[i]->p_obuf_cnt);

		}

#if 0
		dsm_kick_decoder(dsm_mge.sound[i], dsm_mge.kick[i]);
#endif


	}

	return len;
}
#if DSM_CHANNEL_NUMBER==1
#define DSM_DMA_CH 2
volatile int8_t dsm_fade_frame=0;
#endif
void dsm_kick_decode()
{

#if DSM_CHANNEL_NUMBER==1
	dsm_fade_frame--;
	dsm_fade_frame = dsm_fade_frame<0?0:dsm_fade_frame;
//	kss_printf("dsm_kick_decode %d\n",dsm_fade_frame);
#endif

//	log_info("dsm_kick_decode dsm_mge.ch %x\r\n",dsm_mge.ch);
	for (int i = 0; i < DSM_CHANNEL_NUMBER; i++)
	{
		if(0 == (dsm_mge.ch & BIT(i)))
		{
			continue;
		}

		dsm_kick_decoder(dsm_mge.sound[i], dsm_mge.kick[i]);

	}
}




u32 fill_dsm_fill(u8* buf,u32 len,AUDIO_TYPE type)
{
	return fill_dsm_fill_phy(buf,len);
}

u8 dsm_vol(char set,u8 vol)
{
	if('+'==set)
	{
		dsm_mge.vol++;
	}
	else if('-'==set)
	{
		if(0!=dsm_mge.vol)
		{
			dsm_mge.vol--;
		}
	}
	else if('r'==set)
	{
		goto __dsm_vol_end;
	}
	else
	{
		dsm_mge.vol = vol;
	}

	if(dsm_mge.vol>MAX_VOL_LEVEL)
	{
		dsm_mge.vol = MAX_VOL_LEVEL;
	}

	if (0 == (dsm_mge.flag & B_DAC_MUTE))
	{
#if DAC_FADE_ENABLE
        if (0 == (dsm_mge.flag & B_DAC_FADE_EN))
#endif
        {
            dsm_mge.vol_phy = vol_tab[dsm_mge.vol];
        }
        dsm_mge.flag &= ~B_DAC_MUTE;
	}
	//dsm_mge.vol_phy = vol_tab[dsm_mge.vol];


	log_info(" dsm vol %d\n", dsm_mge.vol);
__dsm_vol_end:
	return dsm_mge.vol;
}

bool dsm_mute(bool mute)
{
	if(mute)
	{
		dsm_mge.vol_phy = 0;
	}
	else
	{
		dsm_mge.vol_phy = vol_tab[dsm_mge.vol];
	}
	return true;
}

bool regist_dsm_channel(void *psound,void *kick)
{
	u32 i;
	for(i=0;i<DSM_CHANNEL_NUMBER;i++)
	{
		if(dsm_mge.ch&BIT(i))
		{
			continue;
		}

		dsm_mge.kick[i] = kick;
		dsm_mge.sound[i] = psound;
		dsm_mge.ch |= BIT(i);
		return true;
	}
	return false;
}



bool unregist_dsm_channel(void* psound)
{
	log_debug("unregist_dsm_channel\n");
	sound_out_obj *ps = psound;
	for(int i=0;i<DSM_CHANNEL_NUMBER;i++)
	{
		if(0==(dsm_mge.ch&BIT(i)))
		{
			continue;
		}
		if(dsm_mge.sound[i]==psound)
		{
//			global_irq_disable();
			uint32_t ilevel=global_irq_nested_disable();
			dsm_mge.ch &= ~BIT(i);
			dsm_mge.sound[i] = 0;
			dsm_mge.kick[i] = (void*)0;
			ps->enable&=!B_DEC_OBUF_EN;
#if DECODER_CH_SEPARATE==0
			dsm_mge.fade_inout_cnt=0;
			dsm_mge.fade_inout_len=0;
			dsm_mge.fade_inout_step=0;
#else

#endif
//			global_irq_enable();
			global_irq_nested_enable(ilevel);
			break;
		}
	}
	return true;
}

#if DECODER_CH_SEPARATE==1

static inline int32_t _px_mul_srai_29(int32_t rs1, int32_t rs2)
{ int32_t rd; __asm__ (".insn r 0x5b, 0x7, 0x8, %0, %1, %2" : "=r"(rd) : "r"(rs1), "r"(rs2) : ); return rd; }



void dsm_fade(sound_out_obj *sound,int16_t *pcm,int32_t pcmlen)
{

	log_info("pcmlen %d \r\n",sound->fade_inout_len);
	if(
			(sound->fade_inout_len>1)

			//&& (dsm_mge.fade_inout_cnt<dsm_mge.fade_inout_len)
			)
	{
		int32_t cnt = sound->fade_inout_cnt;
		int32_t len = sound->fade_inout_len-cnt;
		int32_t fade_slope=sound->fade_inout_step;
		log_info("%x cnt:%d ",sound,cnt);


		len = len>pcmlen?pcmlen:len;
		log_info("len:%d ",len);

		if(len)
		{
			int i;
			int temp0,temp1;
			if(fade_slope>0)//fade in
			{
				for(i=0;i<len;i++)
				{
					temp0 = fade_slope*cnt;
					cnt++;
					temp1 = pcm[i];
					temp1 = _px_mul_srai_29(temp1,temp0);
					pcm[i] = temp1;
				}

			}

		}


		sound->fade_inout_cnt+= len;



	}
}

void dsm_fade_in(void *s)
{
	sound_out_obj *sound = (sound_out_obj *)s;
	log_info(" fade in %x\n",sound);

	int32_t fade_in_len=DSM_FADE_LEN;
	if(fade_in_len>1&&fade_in_len<0x20000000)
	{
		sound->fade_inout_len = fade_in_len;
		sound->fade_inout_cnt = 0;
		sound->fade_inout_step = 0x20000000/fade_in_len;
	}


}
void dsm_fade_out(int32_t ch_n)
{

	uint32_t ilevel= global_irq_nested_disable();
	log_info(" fade out \n");

	int32_t fade_out_len=DSM_FADE_LEN;
	if(fade_out_len>1&&fade_out_len<0x20000000)
	{

		int fade_inout_step = -0x20000000/fade_out_len;


#define DSM_DMA_CH 2
		uint32_t number = DEV_DMA->CHN[DSM_DMA_CH].LEN_f.BYTE_NUM;
		number = (number+1)>>1;
		uint32_t residue = DEV_DMA->CHN[DSM_DMA_CH].STA;
		residue = (residue+1)>>1;
		short* ssa = (short*)DEV_DMA->CHN[DSM_DMA_CH].SSA;

		log_info("r %x %d %d \n",ssa,number,residue);

		int32_t fade_slope=fade_inout_step;
		int temp0,temp1;
		int cnt=0;

		//已经解码好，待播放的数据
		u8* dsm_addr=dsm_get_addr();
		int32_t dsm_len = dsm_get_framelen();

		if(ch_n==0)
		{
#if 0
			//直接从dma钟获取未搬运完的数据加淡出，若是不够，只有等下一帧，
			//由于不够淡出数据，离解码下一帧也很快了
			if(residue>=(DSM_FADE_LEN+16))//16在16khz下为1ms，够处理音频
			{


				for(int i =number-DSM_FADE_LEN;i<number;i++)
				{
					temp0 =0x20000000L + fade_slope*cnt;
					cnt++;
					temp1 = ssa[i]-ssa[i+dsm_len];//将另一通道数据剔除
					temp1 = _px_mul_srai_29(temp1,temp0);
					ssa[i] = temp1+ssa[i+dsm_len];//再将另一通道数据加回

				}

				//下即将播放一帧，只用放另一通道数据
				brom_memcpy(dsm_addr,dsm_addr+dsm_len*2,dsm_len);

			}
			else
#endif
			{

				//待播放的下一帧
				ssa =(short*) dsm_addr;
				for(int i =0;i<DSM_FADE_LEN;i++)
				{
					temp0 =0x20000000L + fade_slope*cnt;
					cnt++;
					temp1 = ssa[i]-ssa[i+dsm_len];
					temp1 = _px_mul_srai_29(temp1,temp0);
					ssa[i] = temp1+ssa[i+dsm_len];
				}
				//剩下部分只用放另一通道数据
				brom_memcpy(dsm_addr+DSM_FADE_LEN*2,
						dsm_addr+dsm_len*2+DSM_FADE_LEN*2,
						dsm_len-DSM_FADE_LEN*2);
			}
		}
		else if(ch_n==1)
		{

			{

				//待播放的下一帧
				ssa =(short*) dsm_addr;
				for(int i =0;i<DSM_FADE_LEN;i++)
				{
					temp0 =0x20000000L + fade_slope*cnt;
					cnt++;
					int temp2 = ssa[i]-ssa[i+dsm_len];
					temp1 = ssa[i+dsm_len];
					temp1 = _px_mul_srai_29(temp1,temp0);
					ssa[i] = temp1+temp2;
				}

				//剩下部分只用放另一通道数据
				for(int i =DSM_FADE_LEN;i<(dsm_len>>1);i++)
				{
					ssa[i] = ssa[i]- ssa[i+dsm_len];
				}

			}
		}


		global_irq_nested_enable(ilevel);


	}



	log_info("fade out over\n");
}
#else

static inline int32_t _px_mul_srai_29(int32_t rs1, int32_t rs2)
{ int32_t rd; __asm__ (".insn r 0x5b, 0x7, 0x8, %0, %1, %2" : "=r"(rd) : "r"(rs1), "r"(rs2) : ); return rd; }

void dsm_fade(int16_t *pcm,int32_t pcmlen)
{

	log_info("pcmlen %d \r\n",pcmlen);
	if(
			(dsm_mge.fade_inout_len>1)

			//&& (dsm_mge.fade_inout_cnt<dsm_mge.fade_inout_len)
			)
	{
		int32_t cnt = dsm_mge.fade_inout_cnt;
		int32_t len = dsm_mge.fade_inout_len-cnt;
		int32_t fade_slope=dsm_mge.fade_inout_step;
		log_info("cnt:%d \n",cnt);


		len = len>pcmlen?pcmlen:len;
		log_info("len:%d \n",len);

		if(len)
		{
			int i;
			int temp0,temp1;
			if(fade_slope>0)//fade in
			{
				for(i=0;i<len;i++)
				{
					temp0 = fade_slope*cnt;
					cnt++;
					temp1 = pcm[i];
					temp1 = _px_mul_srai_29(temp1,temp0);
					pcm[i] = temp1;
				}

			}
			else if(fade_slope<0)//fade out
			{
				for(i=0;i<len;i++)
				{
					temp0 =0x20000000L + fade_slope*cnt;
					log_info("%x ",temp0);
					cnt++;
					temp1 = pcm[i];
					temp1 = _px_mul_srai_29(temp1,temp0);
					pcm[i] = temp1;
				}
				log_info("\r\n");
				for(;i<pcmlen;i++)
				{
					pcm[i]=0;
				}


			}

		}
		else
		{
			if(fade_slope<0)
			{
				brom_memset(pcm,0,pcmlen*sizeof(pcm[0]));
			}
		}

		dsm_mge.fade_inout_cnt+= len;
		log_info("dsm_mge.fade_inout_cnt:%d \n",dsm_mge.fade_inout_cnt);

//		if(dsm_mge.fade_inout_cnt>=dsm_mge.fade_inout_len)
//		{
//			 dsm_mge.flag &= ~B_DAC_FADE_EN;
//			 log_info(" fade over \n");
//		}
	}
}

void dsm_fade_in()
{
	log_info(" fade in \n");

	int32_t fade_in_len=DSM_FADE_LEN;
	if(fade_in_len>1&&fade_in_len<0x20000000)
	{
		dsm_mge.fade_inout_len = fade_in_len;
		dsm_mge.fade_inout_cnt = 0;
		dsm_mge.fade_inout_step = 0x20000000/fade_in_len;
	}


}

void dsm_fade_out(int32_t delay)
{

	uint32_t ilevel= global_irq_nested_disable();
	log_info(" fade out \n");

	int32_t fade_out_len=DSM_FADE_LEN;
	if(fade_out_len>1&&fade_out_len<0x20000000)
	{
		dsm_mge.fade_inout_len = fade_out_len;
		dsm_mge.fade_inout_cnt = 0;
		dsm_mge.fade_inout_step = -0x20000000/fade_out_len;
	}
#if DSM_CHANNEL_NUMBER==1

	uint32_t number = DEV_DMA->CHN[DSM_DMA_CH].LEN_f.BYTE_NUM;
	number = (number+1)>>1;
	uint32_t residue = DEV_DMA->CHN[DSM_DMA_CH].STA;
	residue = (residue+1)>>1;
	short* ssa = (short*)DEV_DMA->CHN[DSM_DMA_CH].SSA;

	log_info("r %x %d %d \n",ssa,number,residue);

	int32_t fade_slope=dsm_mge.fade_inout_step;
	int temp0,temp1;
	int cnt=0;
	u8* dsm_addr=dsm_get_addr();
	int32_t dsm_len = dsm_get_framelen();

	dsm_fade_frame=1;
//	kss_printf("%d\n",dsm_fade_frame);
	//直接从dma钟获取未搬运完的数据加淡出，若是不够，只有等下一帧，
	//由于不够淡出数据，离解码下一帧也很快了
	if(residue>=(DSM_FADE_LEN+16))//16在16khz下为1ms，够处理音频
	{

		for(int i =number-DSM_FADE_LEN;i<number;i++)
		{
			temp0 =0x20000000L + fade_slope*cnt;
			cnt++;
			temp1 = ssa[i];
			temp1 = _px_mul_srai_29(temp1,temp0);
			ssa[i] = temp1;
		}



		brom_memset(dsm_addr,0,dsm_len);
	}
	else
	{
		ssa =(short*) dsm_addr;
		for(int i =0;i<DSM_FADE_LEN;i++)
		{
			temp0 =0x20000000L + fade_slope*cnt;
			cnt++;
			temp1 = ssa[i];
			temp1 = _px_mul_srai_29(temp1,temp0);
			ssa[i] = temp1;
		}
		brom_memset(dsm_addr+DSM_FADE_LEN*2,0,dsm_len-DSM_FADE_LEN*2);
	}
	dsm_mge.fade_inout_cnt = cnt;
#endif
	global_irq_nested_enable(ilevel);




#if DSM_CHANNEL_NUMBER>1
    u32 to_cnt = 0;
    delay = delay>0?200:0;
    while (dsm_mge.fade_inout_cnt<dsm_mge.fade_inout_len)
    {
    	log_info("cnt %d\n",dsm_mge.fade_inout_cnt);
        //wdt_clear();
        //delay_10ms(1);
    	wdt_clear();
    	delay_ms(10);//一帧时间
        to_cnt++;
        if (to_cnt > delay)
        {
            break;
        }

    }
#endif

	log_info("fade out over\n");
}


#if DSM_CHANNEL_NUMBER==1
int dsm_get_fadeout_state()
{

	//0 已完成， 1 未完成
	return dsm_fade_frame;
}

void dsm_dma_stop()
{

	DEV_DMA->EN = (1UL<<(DSM_DMA_CH+16));
}

#endif
#endif


