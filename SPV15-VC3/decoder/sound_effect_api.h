/**
* @file  		sound_effect_api.h
* @brief     	TBD
* @details		TBD
* @author      	阿木
* @date        	2024-08-16 14:30
* @version     	V0.0
* @copyright    Copyright (c) 2017-2024  SpaceTouch Inc.
*/
#ifndef DSM_SOUND_EFFECT_API_H_
#define DSM_SOUND_EFFECT_API_H_

#include "typedefs.h"
#include "app_modules.h"

#define B_DEC_RUN_EN     BIT(0)
#define B_DEC_OBUF_EN    BIT(1)
#define B_DEC_ENABLE     (B_DEC_OBUF_EN | B_DEC_RUN_EN)
#define B_DEC_EFFECT     BIT(2) //#define B_DEC_PAUSE       BIT(8)
#define B_DEC_ERR        BIT(3)
#define B_DEC_MIO        BIT(4) //#define B_DEC_PAUSE       BIT(8)

#define B_DEC_PAUSE      BIT(7)
#define B_DEC_KICK       BIT(8)

#define B_REC_RUN        BIT(9)
#define B_DEC_FIRST      BIT(10)

typedef struct _sound_in_obj {
    void *p_dbuf;
    void *ops;
} sound_in_obj;

typedef struct _sound_out_obj {
    void *p_obuf;
    u32 p_obuf_cnt;
    u32 p_obuf_len;

    void *effect;
    void *mio;
    volatile u32 enable;
    u32  para;

#if DECODER_CH_SEPARATE==1
	volatile int16_t fade_inout_len;//淡入淡出总音频点数
	volatile int16_t fade_inout_cnt;//淡入淡出点数计数
	volatile int32_t fade_inout_step;//淡入淡出步进
#endif


} sound_out_obj;

typedef struct _EFFECT_OBJ__ {
    void *p_si;                                     /*point to sound in*/
    int (*run)(void *hld, short *inbuf, int len);
    sound_out_obj sound;

} EFFECT_OBJ;

int sound_output(void *priv, void *data, int len);


#endif /* DSM_SOUND_EFFECT_API_H_ */
