/**
* @file  		vorbis_api.h
* @brief      	TBD
* @details		TBD
* @author      	阿木
* @date        	2024-10-23 10:38
* @version     	V0.0
* @copyright    Copyright (c) 2017-2024  SpaceTouch Inc.
*/
#ifndef DECODER_LIST_VBS_API_H_
#define DECODER_LIST_VBS_API_H_

u32 vbs_decode_api(void *p_file,void **p_dec, void *p_dp_buf);
void vbs_decode_release();


#endif /* DECODER_LIST_VBS_API_H_ */
