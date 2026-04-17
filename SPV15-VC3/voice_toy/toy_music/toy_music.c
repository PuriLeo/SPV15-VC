/**
* @file  		toy_music.c
* @brief     	TBD
* @details		TBD
* @author      	阿木
* @date        	2024-10-09 18:09
* @version     	V0.0
* @copyright    Copyright (c) 2017-2024  SpaceTouch Inc.
*/

#include "simple_play_file.h"
#include "device_mge.h"
#include "msg.h"
#include "key.h"
#include "toy_music.h"
#include "toy_main.h"
#include "dsm_api.h"
#include "vfs.h"
#include "tsps_api.h"
#include "vm_api.h"


#include "decoder_api.h"
#include "decoder_msg_tab.h"
#include "heap.h"
#include "errno-base.h"

#include "delay.h"
#include "IIC_Slave.h"

#if DECODER_COMB_EN==1
#include "comb_s1a.h"
#endif

#define LOG_TAG_CONST       NORM
#define LOG_TAG             "[toy_music]"
#include "log.h"
#include "app_config.h"
#include "VC_Comm.h"
#include "PIC_Common.h"
#include "PIC_Sleep.h"
#include "Pluse_Slave.h"





#if SIMPLE_DEC_EN

static play_control* dec_pctl;

#define INR_DIR_NUM   5
//static dp_buff inr_dec_dp[INR_DIR_NUM];
static dp_buff* inr_dec_dp;
static const char *const dir_inr_tab[INR_DIR_NUM] = {
	"12273.mp3",
	"1.mp3",
};
static const u8 dir_inr_vm_tab[INR_DIR_NUM] = {
};
static const char *const dir_tab_a[] = {
    "/dir_a",
};


play_control  *get_dec_pctl(void)
{
	return dec_pctl;
}




#if DECODER_COMB_EN==1
void f1a_comb_play(u16 file_num)
{
    u32 ret = 0;
    if(0xffff == file_num) return ;

//    kss_printf("%s\n",comb_filename[file_num]);
    inr_dec_dp[0].findex = 0;
    inr_dec_dp[0].len = 12;
    inr_dec_dp[0].crc = 0x55aa;
    int* addr = (int*)inr_dec_dp[0].s1a;
    int comb_id = file_num;
    addr[0] = comb_clip[comb_id][0];
    addr[1] = comb_clip[comb_id][1];
    addr[2] = comb_filelen[comb_id];

    dec_pctl[0].pdir = (void *)&dir_inr_tab[0];
    dec_pctl[0].loop = 1;
    dec_pctl[0].findex = 0;
    ret = simple_play_file_byindex(&dec_pctl[0], dec_pctl[0].findex);
    if(0 == ret)
    {
        log_info("f1a comb file, index=%d", file_num);
    }
    else
    {
        log_error("f1a_comb_play() fail, ret=0x%x", ret);
    }
}
#endif

s32 toy_music_csp_file()
{
	return simple_play_file_append(&dec_pctl[0]);
}


void toy_music_app(void)
{
	int msg[8], err;


	key_table_sel(music_msg_filter);


	extern uint8_t __ram_heap_start;
	kss_heap_init(&__ram_heap_start,KSS_HEAP_POOL_LEN-(((uint32_t)&__ram_heap_start)&0xffff));


	dec_pctl = (play_control*)kss_calloc(2,sizeof(play_control));
	inr_dec_dp = (dp_buff*)kss_calloc(INR_DIR_NUM,sizeof(dp_buff));
	if(dec_pctl==NULL || inr_dec_dp==NULL)
	{
		return;
	}
#if DECODER_COMB_EN==1
	int comb_id=0;
#endif

	decoder_init();

#if defined(DECODER_CSP) && (DECODER_CSP)
	 u16 csp_array[40];
#endif

    dec_pctl[0].dev_index   = INNER_FLASH_RO;
    dec_pctl[0].findex      = 0;
    dec_pctl[0].loop        = 0;
#if defined(DECODER_CSP) && (DECODER_CSP)
    //continuously smoothly playing
    dec_pctl[0].csp_index	=0;
    dec_pctl[0].csp_array 	=csp_array;
    dec_pctl[0].csp_total	=3;
#endif
    dec_pctl[0].dec_type    = BIT_MP3 | BIT_S1A | BIT_MIDI|BIT_VBS |BIT_CLT|BIT_TSPS;
    dec_pctl[0].pdp         = &inr_dec_dp[0];
    dec_pctl[0].p_vm_tab    = (void *)&dir_inr_vm_tab[0];
    dec_pctl[0].pdir        = (void *)&dir_inr_tab[0];
    dec_pctl[0].dir_index   = 0;
    dec_pctl[0].dir_total   = sizeof(dir_inr_tab) / 4;
    simple_dev_fs_mount(&dec_pctl[0]);

#if 0	//group test
    void *pvfile = NULL;
	err = vfs_openbypath(dec_pctl[0].pfs, &pvfile, "/group2/file_0010.s1a");
	if (err) {
		log_error("vfs_openbypath err:0x%x\n", err);
	}
	uint8_t buf[4];
	vfs_seek(pvfile,16,SEEK_CUR);
	vfs_read(pvfile,buf,4);
	log_info("read:%02X,%02X,%02X,%02X",buf[0],buf[1],buf[2],buf[3]);
	vfs_file_close(&pvfile);
#endif

#if SIMPLE_DEC_BP_ENABLE
    /* 读取断点信息 */
    if (NULL != dec_pctl[0].pdp) {
		//todo:restore BP
    }
#endif

    dec_pctl[1].dev_index   = INNER_FLASH_RO;
    dec_pctl[1].findex      = 1;
    dec_pctl[1].loop        = 0;
#if defined(DECODER_CSP) && (DECODER_CSP)
    dec_pctl[1].csp_index	=-1;
    dec_pctl[1].csp_array 	=NULL;//continuously smoothly playing
    dec_pctl[1].csp_total	=0;
#endif
    dec_pctl[1].dec_type    = BIT_IMA|BIT_WAV;
    dec_pctl[1].pdir        = (void *)&dir_tab_a[0];
    dec_pctl[1].dir_total   = sizeof(dir_tab_a) / 4;
    simple_dev_fs_mount(&dec_pctl[1]);

#if VM_EN
    //restore volume from vm
	if(g_vm_obj.flag_data_valid)
	{
		u32 vol = g_vm_dat.user.user_abc;
		log_info("init vol:%d",vol);
		dsm_vol('w',vol);
	}
	else
	{
		log_info("vm invalid");
	}
#endif

    //post_msg(1, MSG_PLAY_FILE1);


   // dsm_vol('w',31);     //set max volumn
#if VC_TEST_EN
	VC_Test();   //test play, used for VC interface and play control test
#endif


    while(1)
    {
#if VC_EN
		VC_Comm_Prase_Data();     //
#endif
    	err = get_msg(8, &msg[0]);

    	if(err!=MSG_NO_ERROR)
    	{
            msg[0] = NO_MSG;
            log_info("get msg err 0x%x\n", err);
    	}
   	

    	switch(msg[0])
    	{

	
    	case MSG_PLAY_FILE1:
    		log_info("MSG_PLAY_FILE1\n");
			err = play_one_file(&dec_pctl[0]);
			log_info("err:%x\n",err);
			if(err)
			{
				play_next_file(&dec_pctl[0]);
			}	

    		vfs_attr_t attr1;
    		vfs_get_attrs(dec_pctl[0].pfile, &attr1);
			if(dec_pctl[0].p_dec_obj->sound.effect!=NULL
			&& (attr1.type!=FileAttribute_MIDI)
			)
			{

#if defined(DECODER_TSPS_EN) && (DECODER_TSPS_EN)
				tsps_para_struct sp_parm;
				sp_parm. framelen=DSM_PACKET_SIZE;
				sp_parm. insample=dec_pctl[0].p_dec_obj->sr;
				sp_parm. speed=(1.6f)*(1UL<<29);
				sp_parm. pitch=(1.0f)*(1UL<<29);
				simple_play_speed_set_para(&dec_pctl[0],&sp_parm);
#endif
			}

    		break;

    	case MSG_PP:
    		log_info("MSG_PP\n");
    		decoder_pause(dec_pctl[0].p_dec_obj);
    		break;
    	case MSG_PREV_FILE:
    		log_info("MSG_PREV_FILE\n");
    		play_prev_file(&dec_pctl[0]);
    		break;
    	case MSG_NEXT_FILE:

    		log_info("MSG_NEXT_FILE\n");

    		play_next_file(&dec_pctl[0]);
    		vfs_attr_t attr;
    		int32_t err = vfs_get_attrs(dec_pctl[0].pfile, &attr);
			if(err)
			{
				log_info("get attr err:0x%X\r\n",err);
			}
			if(dec_pctl[0].p_dec_obj->sound.effect!=NULL
			&& (attr.type!=FileAttribute_MIDI)
			)
			{


#if defined(DECODER_TSPS_EN) && (DECODER_TSPS_EN)
				tsps_para_struct sp_parm;
				sp_parm. framelen=DSM_PACKET_SIZE;
				sp_parm. insample=dec_pctl[0].p_dec_obj->sr;
				sp_parm. speed=(1.0f)*(1UL<<29);
				sp_parm. pitch=(1.0f)*(1UL<<29);
				simple_play_speed_set_para(&dec_pctl[0],&sp_parm);
#endif
			}
    		break;
    	case MSG_NEXT_DIR:
    		log_info("MSG_NEXT_DIR\n");

    		break;

        case MSG_MIDI_FILE_ERR:
        case MSG_MP3_FILE_ERR:
        case MSG_S1A_FILE_ERR:
        case MSG_VBS_FILE_ERR:
        case MSG_MIDI_FILE_END:
        case MSG_MP3_FILE_END:
        case MSG_S1A_FILE_END:
        case MSG_VBS_FILE_END:
    		log_info("FILE END OR ERR\n");

    		//由于消息处理延时，避免音频播放开始立马结束现象
    		if((SoC_Runtime->DECODER_SEQ & 0xff) == msg[1])
    		{
#if VC_EN 
			VC_PlayFileEnd_Callback();   //文件播放结束回调，设置空闲标志，启动SoftTimer，等待进入睡眠模式 
#endif
			
#if DECODER_COMB_EN==1
    			//小文件播放
    			comb_id++;
    			comb_id = comb_id>=COMB_FILE_CLIP_LEN?0:comb_id;
    			f1a_comb_play(comb_id);
#else

    			//play_next_file(&dec_pctl[0]);
#if VC_TEST_EN
	VC_Test();   //test play, used for VC interface and play control test
#endif

#endif

    		}

    		break;

    	case MSG_IMA_PLAY:
    		log_info("MSG_A_PLAY %x\n",dec_pctl[1].dec_type);
			play_one_file(&dec_pctl[1]);

    		break;

        case MSG_IMA_FILE_END:
        case MSG_IMA_FILE_ERR:
            log_info("IMA FILE END OR ERR\n");
            decoder_stop(dec_pctl[1].p_dec_obj, NEED_WAIT);
            break;

        case MSG_CHANGE_WORK_MODE:
            goto __toy_music_exit;
        case MSG_500MS:
            if ((MUSIC_PLAY != get_decoder_status(dec_pctl[0].p_dec_obj)) &&
                (MUSIC_PLAY != get_decoder_status(dec_pctl[1].p_dec_obj)))
            {
            	log_info("500MS\r\n");

            }
			wdt_clear();  //clear watchdog
            break;
		case MSG_10MS:

#if VC_EN 
			VC_CheckSleep();  //10ms处理一次SoftTimer，检查是否需要进入Sleep模式

#endif
			break;
        default:
            common_msg_deal(&msg[0]);
            break;
    	}
    }
__toy_music_exit:
	decoder_stop(dec_pctl[0].p_dec_obj, NEED_WAIT);
#if SIMPLE_DEC_BP_ENABLE
    if (true == get_dp(dec_pctl[0].p_dec_obj, dec_pctl[0].pdp)) {
		//todo:save BP
	}
    simple_dev_fs_close(&dec_pctl[0]);
    decoder_stop(dec_pctl[1].p_dec_obj, NEED_WAIT);
    simple_dev_fs_close(&dec_pctl[1]);
    kss_free(dec_pctl);
#endif
    key_table_sel(NULL);
}

#endif


