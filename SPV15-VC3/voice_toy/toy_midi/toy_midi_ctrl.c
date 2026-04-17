/**
* @file  		toy_midi_ctrl.c
* @brief     	TBD
* @details		TBD
* @author      	阿木
* @date        	2024-10-15 11:32
* @version     	V0.0
* @copyright    Copyright (c) 2017-2024  SpaceTouch Inc.
*/

#include "toy_midi_ctrl.h"
#include "midi_ctrl_api.h"
#include "decoder_api.h"
#include "decoder_mge.h"
#include "decoder_msg_tab.h"
#include "toy_main.h"
#include "simple_play_file.h"
#include "device_mge.h"
#include "key.h"
#include "msg.h"
#include "heap.h"


#define LOG_TAG_CONST       NORM
#define LOG_TAG             "[toy_midi_ctrl]"
#include "log.h"
#include "app_config.h"


static u16 midi_keyboard_idle_cnt;
static dec_obj *midi_keyboard_obj;
int midi_key_board_function_switch;


u32 toy_midi_ctrl_set_prog(dec_obj *obj, u8 prog, u8 chn)
{
	if (NULL == obj)
	{
		return -1;
	}
	void *work_buf = obj->p_dbuf;
	return midi_ctrl_set_timbre(work_buf, prog, chn);
}

u32 toy_midi_ctrl_note_on(dec_obj *obj, u8 nkey, u8 nvel, u8 chn)
{
    if (NULL == obj) {
        return -1;
    }
    void *work_buf = obj->p_dbuf;
    return midi_ctrl_msg_note(work_buf, nkey, nvel, 1,chn);
}
u32 toy_midi_ctrl_note_off(dec_obj *obj, u8 nkey, u8 nvel, u8 chn, u16 decay_time)
{
    if (NULL == obj) {
        return -1;
    }
    void *work_buf = obj->p_dbuf;
    return midi_ctrl_msg_note(work_buf, nkey, nvel, 0,chn);
}

u32 toy_midi_ctrl_vel_vibrate(dec_obj *obj,u8 vel_rate, u8 chn)
{
    if (NULL == obj) {
        return -1;
    }
    void *work_buf = obj->p_dbuf;
    return midi_ctrl_set_modulation(work_buf, chn, vel_rate);
}

u32 toy_midi_ctrl_pitch_bend(dec_obj *obj, u16 pitch_val, u8 chn)
{
    if (NULL == obj) {
        return -1;
    }
    void *work_buf = obj->p_dbuf;
    return midi_ctrl_pitch_bend(work_buf, chn,0,pitch_val);
}

u32 toy_midi_ctrl_volume(dec_obj *obj, u16 volume_val, u8 chn)
{
    if (NULL == obj) {
        return -1;
    }
    void *work_buf = obj->p_dbuf;
    return midi_ctrl_set_volume(work_buf, chn,0,volume_val);
}

void toy_midi_keyboard_app()
{

	log_info("toy midi keyboard mode!\n");
	int msg[2], err;
    u8 cur_channal = 15;
    u16 pitch_val = 256;
    s16 volume[16]={100,100,100,100,100,100,100,100,
    				100,100,100,100,100,100,100,100};
    midi_keyboard_idle_cnt = 0;
    static play_control* dec_pctl;

    key_table_sel((void *)midi_keyboard_key_msg_filter);

	extern uint8_t __ram_heap_start;
	kss_heap_init(&__ram_heap_start,KSS_HEAP_POOL_LEN-(((uint32_t)&__ram_heap_start)&0xffff));

	dec_pctl = (play_control*)kss_calloc(1,sizeof(play_control));
	if(dec_pctl==NULL)
	{
		return;
	}


	decoder_init();
	midi_keyboard_obj = decoder_io(NULL, BIT_MIDI_CTRL, NULL, 0);
    if (NULL == midi_keyboard_obj) {
        log_info("midi_keyboard init fail!\n");
        return;
    }

    dec_pctl->dev_index   = INNER_FLASH_RO;
    dec_pctl->findex      = 6;
    dec_pctl->loop        = 0;
    dec_pctl->dec_type    = BIT_IMA|BIT_WAV;
    dec_pctl->pdir        = NULL;
    dec_pctl->dir_total   = 0;
    simple_dev_fs_mount(dec_pctl);


    extern int player_accompany_midi(int32_t file_id,int32_t cyclic_en);
    extern int player_common_midi(int32_t file_id,int32_t cyclic_en);
    uint32_t ilevel = global_irq_nested_disable();
    player_common_midi(0,0);//开机音
	global_irq_nested_enable(ilevel);

    while (1)
    {
    	err = get_msg(2, &msg[0]);
        if (MSG_NO_ERROR != err) {
            msg[0] = NO_MSG;
            log_info("get msg err 0x%x\n", err);
        }
        if(msg[0]>=MSG_MIDICTRL_NOTE_ON_DO && msg[0]<=MSG_MIDICTRL_NOTE_ON_XI)
        {
        	log_info("note on :%d\n", msg[0]-MSG_MIDICTRL_NOTE_ON_DO+60);
        	toy_midi_ctrl_note_on(midi_keyboard_obj,
        			msg[0]-MSG_MIDICTRL_NOTE_ON_DO+60,
					100, cur_channal);
        }
        else if(msg[0]>=MSG_MIDICTRL_NOTE_OFF_DO && msg[0]<=MSG_MIDICTRL_NOTE_OFF_XI)
        {
        	log_info("note off :%d\n", msg[0]-MSG_MIDICTRL_NOTE_OFF_DO+60);
        	toy_midi_ctrl_note_on(midi_keyboard_obj,
					msg[0]-MSG_MIDICTRL_NOTE_OFF_DO+60,
					0, cur_channal);
        }
        else
        {
            switch (msg[0])
			{
			case MSG_MIDICTRL_CHANNAL_PREV:
				cur_channal--;
				if (cur_channal >= 16) {
					cur_channal = 16 - 1;
				}
				break;
			case MSG_MIDICTRL_CHANNAL_NEXT:
				cur_channal++;
				if (cur_channal >= 16) {
					cur_channal = 0;
				}
				break;

			case MSG_MIDICTRL_PITCH_BEND_DOWN:
				pitch_val -= 4;
				toy_midi_ctrl_pitch_bend(midi_keyboard_obj, pitch_val, cur_channal);
				break;
			case MSG_MIDICTRL_PITCH_BEND_UP:
				pitch_val += 4;
				toy_midi_ctrl_pitch_bend(midi_keyboard_obj,pitch_val, cur_channal);
				break;

			case MSG_MIDICTRL_VOLUME_UP:
				volume[cur_channal] +=10;
				volume[cur_channal] =volume[cur_channal]>512?512:volume[cur_channal];
				toy_midi_ctrl_volume(midi_keyboard_obj, volume[cur_channal], cur_channal);
				break;

			case MSG_MIDICTRL_VOLUME_DOMN:
				volume[cur_channal] -=10;
				volume[cur_channal] =volume[cur_channal]<0?0:volume[cur_channal];
				toy_midi_ctrl_volume(midi_keyboard_obj, volume[cur_channal], cur_channal);
				break;

			case MSG_IMA_PLAY:
				log_info("MSG_A_PLAY\n");
				play_one_file(dec_pctl);
				break;
			default:
			  common_msg_deal(&msg[0]);
			  break;
			}
        }

    }
    decoder_stop(midi_keyboard_obj, NEED_WAIT);
    simple_dev_fs_close(dec_pctl);
    kss_free(dec_pctl);
    key_table_sel(NULL);
}
