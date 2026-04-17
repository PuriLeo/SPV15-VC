/**
* @file  		toy_midi_ctrl.h
* @brief     	TBD
* @details		TBD
* @author      	阿木
* @date        	2024-10-15 11:32
* @version     	V0.0
* @copyright    Copyright (c) 2017-2024  SpaceTouch Inc.
*/
#ifndef VOICE_TOY_TOY_MIDI_TOY_MIDI_CTRL_H_
#define VOICE_TOY_TOY_MIDI_TOY_MIDI_CTRL_H_

#include "typedef.h"

u16 midi_keyboard_key_msg_filter(u8 key_status, u8 key_num);
void toy_midi_keyboard_app();

#endif /* VOICE_TOY_TOY_MIDI_TOY_MIDI_CTRL_H_ */
