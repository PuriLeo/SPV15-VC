/**
* @file  		ima_api.h
* @brief     	TBD
* @details		TBD
* @author      	阿木
* @date        	2024-09-25 17:57
* @version     	V0.0
* @copyright    Copyright (c) 2017-2024  SpaceTouch Inc.
*/
#ifndef DSM_IMA_API_H_
#define DSM_IMA_API_H_

#include "if_decoder_ctrl.h"
u32 ima_decode_api(void *p_file, void **p_dec, void *p_dp_buf);
void ima_decode_release();

#endif /* DSM_IMA_API_H_ */
