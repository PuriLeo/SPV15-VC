/**
* @file  		s1a_api.h
* @brief     	TBD
* @details		TBD
* @author      	阿木
* @date        	2024-09-06 15:00
* @version     	V0.0
* @copyright    Copyright (c) 2017-2024  SpaceTouch Inc.
*/
#ifndef DSM_S1A_API_H_
#define DSM_S1A_API_H_


#include "if_decoder_ctrl.h"
u32 s1a_decode_api(void *p_file, void **p_dec, void *p_dp_buf);
void s1a_decode_release();

#endif /* DSM_S1A_API_H_ */
