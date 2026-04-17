/**
* @file  		audio.h
* @brief     	TBD
* @details		TBD
* @author      	阿木
* @date        	2024-08-16 16:49
* @version     	V0.0
* @copyright    Copyright (c) 2017-2024  SpaceTouch Inc.
*/
#ifndef DSM_AUDIO_H_
#define DSM_AUDIO_H_

void audio_init(void);
void audio_off(void);
void audio_lookup(void);
void dsm_power_off();
void dsm_power_on(u32 sr);

#endif /* DSM_AUDIO_H_ */
