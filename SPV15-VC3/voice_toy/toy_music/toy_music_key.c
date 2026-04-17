/**
* @file  		toy_music_key.c
* @brief     	TBD
* @details		TBD
* @author      	阿木
* @date        	2024-10-10 09:00
* @version     	V0.0
* @copyright    Copyright (c) 2017-2024  SpaceTouch Inc.
*/

#include "typedef.h"
#include "key.h"
#include "msg.h"

#define LOG_TAG_CONST       NORM
#define LOG_TAG             "[toy_music]"
#include "log.h"
#include "app_config.h"

#if 0
#if KEY_AD_EN

#define ADKEY_MUSIC_SHORT_UP \
							/*00*/		MSG_PP,\
							/*01*/		MSG_PREV_FILE,\
							/*02*/		MSG_NEXT_FILE,\
							/*03*/		MSG_VOL_DOWN,\
							/*04*/		MSG_VOL_UP,\
							/*05*/		NO_MSG,\
							/*06*/		NO_MSG,\
							/*07*/		NO_MSG,\
							/*08*/		NO_MSG,\
							/*09*/		NO_MSG,\

#define ADKEY_MUSIC_LONG \
							/*00*/		NO_MSG,\
							/*01*/		MSG_NEXT_DIR,\
							/*02*/		MSG_A_PLAY,\
							/*03*/		MSG_NEXT_DEVICE,\
							/*04*/		MSG_NEXT_WORKMODE,\
							/*05*/		NO_MSG,\
							/*06*/		NO_MSG,\
							/*07*/		NO_MSG,\
							/*08*/		NO_MSG,\
							/*09*/		NO_MSG,\

#define ADKEY_MUSIC_HOLD \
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

#define ADKEY_MUSIC_LONG_UP \
							/*00*/		MSG_POWER_OFF,\
							/*01*/		NO_MSG,\
							/*02*/		NO_MSG,\
							/*03*/		NO_MSG,\
							/*04*/		NO_MSG,\
							/*05*/		NO_MSG,\
							/*06*/		NO_MSG,\
							/*07*/		NO_MSG,\
							/*08*/		NO_MSG,\
							/*09*/		NO_MSG,\

#define ADKEY_MUSIC_DOUBLE_KICK \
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

#define ADKEY_MUSIC_SHORT \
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


const u16 adkey_msg_music_table[][10] = {
    /*短按*/		{ADKEY_MUSIC_SHORT},
    /*短按抬起*/	{ADKEY_MUSIC_SHORT_UP},
    /*长按*/		{ADKEY_MUSIC_LONG},
    /*连按*/		{ADKEY_MUSIC_HOLD},
    /*长按抬起*/	{ADKEY_MUSIC_LONG_UP},
    /*双击*/		{ADKEY_MUSIC_DOUBLE_KICK},
};
#endif


u16 music_msg_filter(u8 key_status, u8 key_num, u8 key_type)
{
    u16 msg = NO_MSG;
    switch (key_type) {
#if KEY_IO_EN
    case Key_Type_IO:
        msg = iokey_msg_music_table[key_status][key_num];
        break;
#endif
#if Key_Type_IR
    case KEY_TYPE_IR:
        msg = irkey_msg_music_table[key_status][key_num];
        break;
#endif
#if KEY_AD_EN
    case Key_Type_AD:
        msg = adkey_msg_music_table[key_status][key_num];
        break;
#endif
    default:
        break;
    }
    return msg;
}
#else

#if (KEY_IO_EN || KEY_AD_EN || KEY_MATRIX_EN || KEY_IR_EN)
#define KEY_MUSIC_SHORT_UP \
							/*00*/		MSG_VOL_UP,\
							/*01*/		MSG_PREV_FILE,\
							/*02*/		MSG_NEXT_FILE,\
							/*03*/		MSG_VOL_DOWN,\
							/*04*/		NO_MSG,\
							/*05*/		NO_MSG,\
							/*06*/		NO_MSG,\
							/*07*/		NO_MSG,\
							/*08*/		NO_MSG,\
							/*09*/		NO_MSG,\

#define KEY_MUSIC_LONG \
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

#define KEY_MUSIC_HOLD \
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

#define KEY_MUSIC_LONG_UP \
							/*00*/		MSG_PP,\
							/*01*/		NO_MSG,\
							/*02*/		NO_MSG,\
							/*03*/		NO_MSG,\
							/*04*/		NO_MSG,\
							/*05*/		NO_MSG,\
							/*06*/		NO_MSG,\
							/*07*/		NO_MSG,\
							/*08*/		NO_MSG,\
							/*09*/		NO_MSG,\

#define KEY_MUSIC_DOUBLE_KICK \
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

#define KEY_MUSIC_SHORT \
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

const u16 key_msg_music_table[][KEY_NUM] =
{
	/*短按*/		{KEY_MUSIC_SHORT},
	/*短按抬起*/	{KEY_MUSIC_SHORT_UP},
	/*长按*/		{KEY_MUSIC_LONG},
	/*连按*/		{KEY_MUSIC_HOLD},
	/*长按抬起*/	{KEY_MUSIC_LONG_UP},
	/*双击*/		{KEY_MUSIC_DOUBLE_KICK},
};
#endif


/*----------------------------------------------------------------------------*/
/**@brief   音乐模式按键消息转换函数
   @param   key_status  按键状态
   @param   key_num     按键号
   @param   key_type    按键类型
   @return  无
   @note     static u16 music_msg_filter(u8 key_status, u8 key_num, u8 key_type)
*/
/*----------------------------------------------------------------------------*/
u16 music_msg_filter(u8 key_status, u8 key_num)
{
	u16 msg = NO_MSG;
#if (KEY_IO_EN || KEY_AD_EN || KEY_MATRIX_EN || KEY_IR_EN)
	msg = key_msg_music_table[key_status][key_num];
#endif
	return msg;
}

#endif

