/**
* @file  		wav_api.h
* @brief     	TBD
* @details		TBD
* @author      	阿木
* @date        	2024-08-16 15:03
* @version     	V0.0
* @copyright    Copyright (c) 2017-2024  SpaceTouch Inc.
*/
#ifndef DSM_WAV_API_H_
#define DSM_WAV_API_H_

#include "if_decoder_ctrl.h"
u32 wav_decode_api(void *p_file, void **p_dec, void *p_dp_buf);
void wav_decode_release();
#endif /* DSM_WAV_API_H_ */
