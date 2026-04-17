/**
* @file  		toy_main.h
* @brief     	TBD
* @details		TBD
* @author      	阿木
* @date        	2024-10-10 14:52
* @version     	V0.0
* @copyright    Copyright (c) 2017-2024  SpaceTouch Inc.
*/
#ifndef VOICE_TOY_TOY_MAIN_H_
#define VOICE_TOY_TOY_MAIN_H_

#include "typedef.h"
enum
{
    TOY_MUSIC = 0,
    TOY_MIDI,
    TOY_MIDI_KEYBOARD,
    TOY_SPEAKER,
    TOY_LINEIN,
    TOY_RECORD,
    TOY_USB_SLAVE,
    TOY_IDLE,
    MAX_MODE,

    TOY_SOFTOFF = 255,
};

extern volatile u8 work_mode;

int common_msg_deal(int *msg);
void app_next_mode(void);

#endif /* VOICE_TOY_TOY_MAIN_H_ */
