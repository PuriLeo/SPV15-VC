/**
* @file  		midi_ctrl_api.h
* @brief     	TBD
* @details		TBD
* @author      	阿木
* @date        	2024-10-15 13:49
* @version     	V0.0
* @copyright    Copyright (c) 2017-2024  SpaceTouch Inc.
*/
#ifndef DECODER_LIST_MIDI_CTRL_API_H_
#define DECODER_LIST_MIDI_CTRL_API_H_

u32 midi_ctrl_api(void *p_file, void **ppdec, void *p_dp_buf);
void midi_ctrl_release();

int midi_ctrl_pitch_bend(void* work_buf,uint8_t channel,uint8_t pitch_value_L,uint8_t pitch_value_H);
int midi_ctrl_set_volume(void* work_buf,uint8_t channel,uint8_t volume_L,uint8_t volume_H);
int midi_ctrl_set_modulation(void*work_buf,uint8_t ch,uint8_t modulation_value);
int midi_ctrl_set_timbre(void *work_buf,int timbre_val,int control_channel);
int midi_ctrl_msg_note(void* work_buf,
		int note_val,
		int not_velocity,
		int channel,
		int note_type);
#endif /* DECODER_LIST_MIDI_CTRL_API_H_ */
