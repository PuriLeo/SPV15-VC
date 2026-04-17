/**
* @file  		audio.c
* @brief     	TBD
* @details		TBD
* @author      	阿木
* @date        	2024-08-15 09:11
* @version     	V0.0
* @copyright    Copyright (c) 2017-2024  SpaceTouch Inc.
*/

#include "dsm_api.h"

void audio_init()
{



#if AUDIO_ADC_EN

#endif
}

void audio_off()
{

}

void dsm_power_off()
{
	audio_off();
}

void dsm_power_on(u32 sr)
{
	audio_init();
	dsm_init_api(sr);
}
