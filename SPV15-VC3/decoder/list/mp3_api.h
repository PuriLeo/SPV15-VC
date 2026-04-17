/**
* @file  		mp3_api.h
* @brief     	TBD
* @details		TBD
* @author      	阿木
* @date        	2024-09-19 09:12
* @version     	V0.0
* @copyright    Copyright (c) 2017-2024  SpaceTouch Inc.
*/
#ifndef __MP3_API_H__
#define __MP3_API_H__


u32 mp3_decode_api(void *p_file,void **p_dec, void *p_dp_buf);
void mp3_decode_release();

#endif /* __MP3_API_H__ */
