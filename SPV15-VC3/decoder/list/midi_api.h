/**
* @file  		midi_api.h
* @brief     	TBD
* @details		TBD
* @author      	阿木
* @date        	2024-09-23 11:27
* @version     	V0.0
* @copyright    Copyright (c) 2017-2024  SpaceTouch Inc.
*/
#ifndef DSM_MIDI_API_H_
#define DSM_MIDI_API_H_

u32 midi_decode_api(void *p_file,void **p_dec, void *p_dp_buf);
void midi_decode_release();

#endif /* DSM_MIDI_API_H_ */
