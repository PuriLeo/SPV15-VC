/**
* @file  		dsm.h
* @brief     	无
* @details		无
* @author      	阿木
* @date        	2024-08-09 10:51
* @version     	V0.0
* @copyright    Copyright (c) 2017-2024  SpaceTouch Inc.
*/
#ifndef DSM_DSM_H_
#define DSM_DSM_H_

#include "typedefs.h"
#include "dsm_cpu.h"



typedef enum {
    DAC_SOURCE = 0,
    ALINE_SOURCE,
} AUDIO_TYPE;

void dsm_resource_init(u8 *buff, u32 len, u32 con0);
void dsm_phy_init(u32 sr_sel);
void dsm_phy_off(void);
u32 dsm_sr_lookup(u32 sr);
u32 dsm_sr_set(u32 sr);
u32 dsm_sr_read(void);
void dsm_cpu_mode(void);
int dsm_low_power(void);
u32 dsm_mode_check(u32 con);

s32 auout_mode_init(void);
void auout_init(u32 sr);
void auout_sr_api(u32 sr);
void auout_off_api(void);


#endif /* DSM_DSM_H_ */
