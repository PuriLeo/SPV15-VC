/**
* @file  		src_api.h
* @brief     	TBD
* @details		TBD
* @author      	阿木
* @date        	2024-08-20 09:35
* @version     	V0.0
* @copyright    Copyright (c) 2017-2024  SpaceTouch Inc.
*/
#ifndef DSM_SRC_API_H_
#define DSM_SRC_API_H_

#include "src.h"

const src_struct_api *get_src_context(void);

#define GET_SRC_OPS()     get_src_context()

void* link_src_sound(void* p_sound_out,
		void** pp_effect,
		u32 insample,
		u32 outsample,
		void* p_src_ops);
void src_reless(void** pp_eobj);

#endif /* DSM_SRC_API_H_ */
