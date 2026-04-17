/**
* @file  		toy_midi_ctrl_key.c
* @brief     	TBD
* @details		TBD
* @author      	阿木
* @date        	2024-10-15 11:35
* @version     	V0.0
* @copyright    Copyright (c) 2017-2024  SpaceTouch Inc.
*/


#include "typedef.h"
#include "key.h"
#include "msg.h"

#if (KEY_IO_EN || KEY_AD_EN || KEY_MATRIX_EN || KEY_IR_EN)
#define KEY_MIDI_CTRL_SHORT_UP \
							/*00*/		MSG_MIDICTRL_NOTE_OFF_DO,\
							/*01*/		MSG_MIDICTRL_NOTE_OFF_RE,\
							/*02*/		MSG_MIDICTRL_NOTE_OFF_MI,\
							/*03*/		MSG_MIDICTRL_NOTE_OFF_FA,\
							/*04*/		MSG_MIDICTRL_NOTE_OFF_SO,\
							/*05*/		MSG_MIDICTRL_NOTE_OFF_LA,\
							/*06*/		MSG_MIDICTRL_NOTE_OFF_XI,\
							/*07*/		NO_MSG,\
							/*08*/		NO_MSG,\
							/*09*/		NO_MSG,\

#define KEY_MIDI_CTRL_LONG \
							/*00*/		NO_MSG,\
							/*01*/		NO_MSG,\
							/*02*/		NO_MSG,\
							/*03*/		NO_MSG,\
							/*04*/		NO_MSG,\
							/*05*/		NO_MSG,\
							/*06*/		NO_MSG,\
							/*07*/		NO_MSG,\
							/*08*/		NO_MSG,\
							/*09*/		NO_MSG,\

#define KEY_MIDI_CTRL_HOLD \
							/*00*/		NO_MSG,\
							/*01*/		NO_MSG,\
							/*02*/		NO_MSG,\
							/*03*/		NO_MSG,\
							/*04*/		NO_MSG,\
							/*05*/		NO_MSG,\
							/*06*/		NO_MSG,\
							/*07*/		NO_MSG,\
							/*08*/		NO_MSG,\
							/*09*/		NO_MSG,\

#define KEY_MIDI_CTRL_LONG_UP \
							/*00*/		MSG_IMA_PLAY,\
							/*01*/		NO_MSG,\
							/*02*/		NO_MSG,\
							/*03*/		NO_MSG,\
							/*04*/		NO_MSG,\
							/*05*/		NO_MSG,\
							/*06*/		NO_MSG,\
							/*07*/		NO_MSG,\
							/*08*/		NO_MSG,\
							/*09*/		NO_MSG,\

#define KEY_MIDI_CTRL_DOUBLE_KICK \
							/*00*/		MSG_MIDICTRL_CHANNAL_PREV,\
							/*01*/		MSG_MIDICTRL_CHANNAL_NEXT,\
							/*02*/		MSG_MIDICTRL_VOLUME_UP,\
							/*03*/		MSG_MIDICTRL_VOLUME_DOMN,\
							/*04*/		MSG_MIDICTRL_PITCH_BEND_UP,\
							/*05*/		MSG_MIDICTRL_PITCH_BEND_DOWN,\
							/*06*/		NO_MSG,\
							/*07*/		NO_MSG,\
							/*08*/		NO_MSG,\
							/*09*/		NO_MSG,\

#define KEY_MIDI_CTRL_SHORT \
							/*00*/		MSG_MIDICTRL_NOTE_ON_DO,\
							/*01*/		MSG_MIDICTRL_NOTE_ON_RE,\
							/*02*/		MSG_MIDICTRL_NOTE_ON_MI,\
							/*03*/		MSG_MIDICTRL_NOTE_ON_FA,\
							/*04*/		MSG_MIDICTRL_NOTE_ON_SO,\
							/*05*/		MSG_MIDICTRL_NOTE_ON_LA,\
							/*06*/		MSG_MIDICTRL_NOTE_ON_XI,\
							/*07*/		NO_MSG,\
							/*08*/		NO_MSG,\
							/*09*/		NO_MSG,\

const u16 key_msg_midi_keyboard_table[][KEY_NUM] =
{
	/*短按*/		{KEY_MIDI_CTRL_SHORT},
	/*短按抬起*/	{KEY_MIDI_CTRL_SHORT_UP},
	/*长按*/		{KEY_MIDI_CTRL_LONG},
	/*连按*/		{KEY_MIDI_CTRL_HOLD},
	/*长按抬起*/	{KEY_MIDI_CTRL_LONG_UP},
	/*双击*/		{KEY_MIDI_CTRL_DOUBLE_KICK},
};
#endif


/*----------------------------------------------------------------------------*/
/**@brief   MIDI模式按键消息转换函数
   @param   key_status  按键状态
   @param   key_num     按键号
   @param   key_type    按键类型
   @return  无
   @note     static u16 music_msg_filter(u8 key_status, u8 key_num, u8 key_type)
*/
/*----------------------------------------------------------------------------*/
u16 midi_keyboard_key_msg_filter(u8 key_status, u8 key_num)
{
	//kss_printf("key_status:%d key_num:%d\n", key_status, key_num);
	u16 msg = NO_MSG;
#if (KEY_IO_EN || KEY_AD_EN || KEY_MATRIX_EN || KEY_IR_EN)
	msg = key_msg_midi_keyboard_table[key_status][key_num];
#endif
	return msg;
}
