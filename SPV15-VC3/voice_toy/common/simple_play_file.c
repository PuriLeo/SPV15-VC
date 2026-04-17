/**
* @file  		simple_play_file.c
* @brief     	TBD
* @details		TBD
* @author      	阿木
* @date        	2024-10-09 17:40
* @version     	V0.0
* @copyright    Copyright (c) 2017-2024  SpaceTouch Inc.
*/
#include "simple_play_file.h"
#include "device.h"
#include "device_mge.h"
#include "vfs.h"
#include "sound_effect_api.h"

#include "decoder_api.h"
#include "decoder_msg_tab.h"
#include "errno-base.h"


#define LOG_TAG_CONST       NORM
#define LOG_TAG             "[simple_play_file]"
#include "log.h"
#include "app_config.h"


u32 get_decoder_status(dec_obj *obj)
{
    if (NULL == obj) {
        return MUSIC_STOP;
    }

    u32 enable = obj->sound.enable;
    if (0 == (enable & B_DEC_RUN_EN)) {
        return MUSIC_STOP;
    }

    return (enable & B_DEC_PAUSE) ? MUSIC_STOP : MUSIC_PLAY;
}

u32 simple_dev_fs_close(play_control *ppctl)
{
    vfs_file_close(&ppctl->pfile);
    vfs_fs_close(&ppctl->pfs);
    device_close(ppctl->dev_index);
    return 0;
}

u32 simple_dev_fs_mount(play_control *ppctl)
{
    ppctl->device = device_open(ppctl->dev_index);
    if ((NULL == ppctl->device) && (INNER_FLASH_RO != ppctl->dev_index))
    {
        log_info("device open null!\n");
        return E_DEV_NULL;
    }

    u32 err =0;
#if EXT_FLASH_EN==0
    if(ppctl->dev_index<=INNER_FLASH_RW)

#else
	if(ppctl->dev_index<=EXT_FLASH_RW)
#endif
    {
    	err =vfs_mount(&ppctl->pfs, ppctl->device, "sydfile");
    }
#if SPI_SDC_EN
    else if(ppctl->dev_index<=SDC_PFAT32_RO)
    {
    	err =vfs_mount(&ppctl->pfs, ppctl->device, "sdcpfat");
    }
#endif

    if (err) {
        log_info("vfs_mount err:0x%x\n", err);
        return E_MOUNT;
    }
    else
    {
    	log_info("vfs_mount success\n");
    }

    return 0;
}


/*----------------------------------------------------------------------------*/
/**@brief   获取指定音乐文件
   @param   pvfs 文件系统句柄
   @param   ppvfile 文件句柄指针
   @param   path 文件路径，当findex为0时，按路径打开文件
   @param   findex 文件序号，当findex非0时，按序号打开文件
   @return  错误值，详见errno-base.h
   @note     static u32 music_file_open(void *pvfs, void **ppvfile, const char *path, u32 findex)
*/
/*----------------------------------------------------------------------------*/
static u32 music_file_open(void *pvfs, void **ppvfile, const char *path, s32 findex)
{
	u32 err = 0;

    /* findex等于0时，按路径播放 */
//    err = vfs_openbypath(pvfs, ppvfile, path);
//    if (err) {
//        log_error("vfs_openbypath err:0x%x\n", err);
//        return err;
//    }

    /* findex非0时，按序号播放 */
    if (-1 != findex)
    {
        err = vfs_openbyindex(pvfs, ppvfile, findex);
        if (err) {
            log_error("vfs_openbyindex err:0x%x idx:%d\n", err, findex);
            return err;
        }
    }
    else
    {
		err = vfs_openbypath(pvfs, ppvfile, path);
		if (err) {
			log_error("vfs_openbypath err:0x%x\n", err);
			return err;
		}
    }
    return 0;
}

u32 simple_play_file_bypath(play_control *ppctl, const char *path)
{
	u32 err;
	decoder_stop(ppctl->p_dec_obj, NO_WAIT);

	//vm_pre_erase();

    err = music_file_open(ppctl->pfs,   \
                          &ppctl->pfile, \
                          path,         \
                          -1);

    if (err) {
        return err;
    }


    ppctl->p_dec_obj = decoder_io(ppctl->pfile,   \
                                  ppctl->dec_type, \
                                  ppctl->pdp,     \
                                  ppctl->loop);

    if (NULL == ppctl->p_dec_obj) {
        return E_DECODER;
    }

    log_info("dev:0x%x fpath:%s loop:%d\n", ppctl->dev_index, path, ppctl->loop);
    return 0;
}

u32 simple_play_file_byindex(play_control *ppctl, u32 index)
{
    u32 err;

    decoder_stop(ppctl->p_dec_obj, NO_WAIT);


    err = music_file_open(\
                          ppctl->pfs,                                       \
                          &ppctl->pfile,                                    \
                          ((const char **)ppctl->pdir)[ppctl->dir_index], \
                          index                                               \
                         );

    if (err) {
        return err;
    }

//    uint32_t ilevle =global_irq_nested_disable();
    ECLIC_DisableIRQ(IRQ_Source_MSIP);

    ppctl->p_dec_obj = decoder_io(ppctl->pfile,   \
                                  ppctl->dec_type, \
                                  ppctl->pdp,     \
                                  ppctl->loop);

    ECLIC_EnableIRQ(IRQ_Source_MSIP);
//    global_irq_nested_enable(ilevle);

    if (NULL == ppctl->p_dec_obj) {
        return E_DECODER;
    }

    u32 ftotal ;
    vfs_ioctl(ppctl->pfile, FS_IOCTL_FILE_TOTAL, (int)&ftotal);
    ppctl->ftotal = ftotal;
    log_info("dev:0x%x findex:%d ftotal:%d loop:%d\n", ppctl->dev_index, ppctl->findex, ppctl->ftotal, ppctl->loop);
#if DSM_CHANNEL_NUMBER==1
    int dsm_get_fadeout_state();
    void dsm_dma_stop();


    while(dsm_get_fadeout_state()) {;} //等待fade out完成
    log_info("fade over\r\n");
    //dsm_dma_stop();//停止dma搬运
    kick_decoder();//直接开始解码

#endif

    return 0;
}

u32 simple_play_file_operate(play_control *ppctl, char c)
{
	u32 err=0;
	u32 retry = 10;
	while (--retry) {
		if (c == '-') {
			/* 上一曲 */
			ppctl->findex--;
			if (ppctl->findex < 0) {
				ppctl->findex = ppctl->ftotal-1;
			}
		} else if (c == '+') {
			/* 下一曲 */
			ppctl->findex++;
			if (ppctl->findex >= ppctl->ftotal) {
				ppctl->findex = 0;
			}
		}
		err = play_one_file(ppctl);
		if (0 == err) {
			break;
		}
		log_info("play_next_file FAIL!, err:0x%x retry:%d\n", err, retry);
	}
	return err;
}

u32 play_one_file(play_control *ppctl)
{
    u32 err = 0;
    err = simple_play_file_byindex(ppctl, ppctl->findex);
    if (0 == err) {
        dp_buff *dp = (dp_buff *)ppctl->pdp;
        if (NULL != dp) {
            dp->findex = ppctl->findex;
#if SIMPLE_DEC_BP_ENABLE

            if (NULL != ppctl->p_vm_tab) {
                //todo:save BP
            }
#endif
        }
    }
    return err;
}
#if defined(DECODER_CSP) && (DECODER_CSP)
u32 play_one_file_csp(play_control *ppctl)
{
	if(ppctl->csp_array!=NULL && ppctl->csp_total>0)
	{
		int err=0;
		decoder_stop(ppctl->p_dec_obj, NO_WAIT);

	    err = music_file_open(\
	                          ppctl->pfs,                                       \
	                          &ppctl->pfile,                                    \
	                          ((const char **)ppctl->pdir)[ppctl->dir_index], \
							  ppctl->csp_array[ppctl->csp_index]                                               \
	                         );
	    if (err) {
	        return err;
	    }
	    ppctl->csp_index++;


	    uint32_t ilevle =global_irq_nested_disable();
	    ECLIC_DisableIRQ(IRQ_Source_MSIP);
	    ppctl->p_dec_obj = decoder_io(ppctl->pfile,   \
	                                  ppctl->dec_type, \
	                                  ppctl->pdp,     \
	                                  ppctl->loop);
	    ECLIC_EnableIRQ(IRQ_Source_MSIP);
	    global_irq_nested_enable(ilevle);

	    if (NULL == ppctl->p_dec_obj) {
	        return E_DECODER;
	    }

	    u32 ftotal ;
	    vfs_ioctl(ppctl->pfile, FS_IOCTL_FILE_TOTAL, (int)&ftotal);
	    ppctl->ftotal = ftotal;

	    log_info("dev:0x%x findex:%d ftotal:%d loop:%d\n", ppctl->dev_index, ppctl->findex, ppctl->ftotal, ppctl->loop);

	    return 0;
	}
	else
	{
		return -1;
	}

}

u32 play_one_file_csp_stop(play_control *ppctl)
{

	ppctl->csp_total=0;
	ppctl->csp_array=NULL;
	decoder_stop(ppctl->p_dec_obj, NO_WAIT);

	return 0;
}

s32 simple_play_file_append(play_control *ppctl)
{
	u32 err=0;
	s32 ret=-1;

	if((ppctl->csp_array!=NULL) && (ppctl->csp_total>0))
	{
		ret=0;
		if(ppctl->csp_index>=ppctl->csp_total)
		{

			if(ppctl->loop>0)
			{

				ppctl->csp_index=0;
				if(ppctl->loop!=255)
				{
					ppctl->loop--;
				}
			}
			else
			{
				ret=-2;
			}
		}

		if(ret==0)
		{
		    err = music_file_open(\
		                          ppctl->pfs,                                       \
		                          &ppctl->pfile,                                    \
		                          ((const char **)ppctl->pdir)[ppctl->dir_index], \
								  ppctl->csp_array[ppctl->csp_index]                                                     \
		                         );
		    if (err) {
		        return -3;
		    }
//		    kss_printf("index %d\r\n",ppctl->csp_array[ppctl->csp_index],ppctl->dec_type);
		    ppctl->csp_index++;


		    ppctl->p_dec_obj = decoder_io(ppctl->pfile,   \
		                                  ppctl->dec_type, \
		                                  ppctl->pdp,     \
		                                  ppctl->loop);

		    if (NULL == ppctl->p_dec_obj)
		    {
		        return -4;
		    }

//		    u32 ftotal ;
//		    vfs_ioctl(ppctl->pfile, FS_IOCTL_FILE_TOTAL, (int)&ftotal);
//		    ppctl->ftotal = ftotal;
		    log_info("dev:0x%x findex:%d ftotal:%d loop:%d\n", ppctl->dev_index, ppctl->findex, ppctl->ftotal, ppctl->loop);

		}


	}
	else
	{
		ret=-5;
	}

	return ret;
}
#endif
u32 play_prev_file(play_control *ppctl)
{
    return simple_play_file_operate(ppctl, '-');
}

u32 play_next_file(play_control *ppctl)
{
    return simple_play_file_operate(ppctl, '+');
}


#if defined(DECODER_TSPS_EN) && (DECODER_TSPS_EN)
int simple_play_speed_set_para(play_control *ppctl, tsps_para_struct *sp_parm)
{
	 dec_obj *p_dec = ppctl->p_dec_obj;
	if (NULL == p_dec) {
		log_info("no init \n");
		return -1;
	}

	if (NULL == sp_parm) {
		log_info("parm null\n");
		return -1;
	}
	sp_parm->insample = p_dec->sr;
	sound_out_obj *p_curr_sound = 0;
	p_curr_sound = &p_dec->sound;
	if (!(p_curr_sound->enable & B_DEC_EFFECT)) {
		log_info("no effect init \n");
		return -1;
	}
	EFFECT_OBJ *effect = p_curr_sound->effect;
	tsps_struct_ops *ops = get_tsps_context();           //获取变速变调函数接口
	//OS_ENTER_CRITICAL();
	uint32_t ilevel = global_irq_nested_disable();
	ops->open((void*)effect, sp_parm, (void *)NULL);
	global_irq_nested_enable(ilevel);
	//OS_EXIT_CRITICAL();

	return 0;
}

#endif
