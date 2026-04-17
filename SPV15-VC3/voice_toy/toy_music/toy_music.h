/**
* @file  		toy_music.h
* @brief     	TBD
* @details		TBD
* @author      	阿木
* @date        	2024-10-09 18:10
* @version     	V0.0
* @copyright    Copyright (c) 2017-2024  SpaceTouch Inc.
*/
#ifndef VOICE_TOY_TOY_MUSIC_TOY_MUSIC_H_
#define VOICE_TOY_TOY_MUSIC_TOY_MUSIC_H_
#include "typedef.h"

//extern u16 music_msg_filter(u8 key_status, u8 key_num, u8 key_type);
extern u16 music_msg_filter(u8 key_status, u8 key_num);

void toy_music_app(void);

#endif /* VOICE_TOY_TOY_MUSIC_TOY_MUSIC_H_ */
