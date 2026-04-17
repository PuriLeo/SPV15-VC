/*
 * @Description: 
 * @Version: 1.0
 * @Author: leo@purichip.com
 * @Date: 2026-02-06 16:49:32
 * @LastEditors: leo@purichip.com
 * @LastEditTime: 2026-03-07 17:45:12
 */
#ifndef __VC_ONEWIRE_SLAVE_H__
#define __VC_ONEWIRE_SLAVE_H__

#include "VC_Comm.h"

#if OW_DOUBLE_BYTES_EN 
#define  OW_PLAY_MAX_INDEX   0xFFDF    // max play file index
#define  OW_VOL_MIN_VALUE    0xFFE0    // min play file index
#define  OW_VOL_MAX_VALUE    0xFFEF    // max volume index
#define  OW_LOOP_PLAY_CMD    0xFFF2    // loop play command
#define  OW_CONTINUOUSLY_PLAY_CMD    0xFFF3    // continuously play command
#define  OW_STOP_PLAY_CMD    0xFFFE    // stop play command
#else
#define  OW_PLAY_MAX_INDEX   0xDF    // max play file index
#define  OW_VOL_MIN_VALUE    0xE0    // min play file index
#define  OW_VOL_MAX_VALUE    0xEF    // max volume index
#define  OW_LOOP_PLAY_CMD    0xF2    // loop play command
#define  OW_CONTINUOUSLY_PLAY_CMD    0xF3    // continuously play command
#define  OW_STOP_PLAY_CMD    0xFE    // stop play command
#endif 

#define  OW_MAX_INDEX_CNT     16  // max continuously play file index count
#define  OW_RELEASE_CNT_MS    50   // continuously play timeout ms


extern const vc_interface_t vc_onewire_slave_interface;



#endif //__VC_ONEWIRE_SLAVE_H__
