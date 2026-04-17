/**
* @file  		decoder_msg_tab.h
* @brief     	TBD
* @details		TBD
* @author      	阿木
* @date        	2024-08-16 14:45
* @version     	V0.0
* @copyright    Copyright (c) 2017-2024  SpaceTouch Inc.
*/
#ifndef DSM_DECODER_MSG_TAB_H_
#define DSM_DECODER_MSG_TAB_H_

#include "typedefs.h"
#include "mp3_api.h"
#include "s1a_api.h"
#include "midi_api.h"
#include "midi_ctrl_api.h"
#include "ima_api.h"
#include "wav_api.h"
#include "vbs_api.h"
#include "clt_api.h"
#include "app_modules.h"



enum
{



#if defined(DECODER_MP3_EN) && (DECODER_MP3_EN)
    INDEX_MP3,
#endif
#if defined(DECODER_S1A_EN) && (DECODER_S1A_EN)
    INDEX_S1A,
#endif
#if defined(DECODER_MIDI_EN) && (DECODER_MIDI_EN)
    INDEX_MIDI,
#endif
#if defined(DECODER_MIDI_CTRL_EN) && (DECODER_MIDI_CTRL_EN)
    INDEX_MIDI_CTRL,
#endif

#if defined(DECODER_IMA_EN) && (DECODER_IMA_EN)
    INDEX_IMA,
#endif
#if defined(DECODER_WAV_EN) && (DECODER_WAV_EN)
    INDEX_WAV,
#endif

#if defined(DECODER_VBS_EN) && (DECODER_VBS_EN)
    INDEX_VBS,
#endif

#if defined(DECODER_CLT_EN) && (DECODER_CLT_EN)
    INDEX_CLT,
#endif

    INDEX_E_SPEED = 12,
};

#define BIT_TSPS  BIT(INDEX_E_SPEED)

#define NULL_HLD      		(u32)NULL
#define NULL_LST			NULL_HLD,
#define NULL_API			(u32)NULL,
#define NULL_MUT_TAB		(u32)NULL,
#define BIT_NULL			0


#if defined(DECODER_MP3_EN) && (DECODER_MP3_EN)
#define MP3_HLD      	(u32)&dec_mp3_hld
#define MP3_LST      	MP3_HLD,
#define MP3_API      	(u32)mp3_decode_api,
#define MP3_MUT_TAB		(u32)mp3_decode_release,
#define BIT_MP3			BIT(INDEX_MP3)
#else
#define MP3_HLD      	NULL_HLD
#define MP3_LST			NULL_LST
#define MP3_API			NULL_API
#define MP3_MUT_TAB		NULL_MUT_TAB
#define BIT_MP3			BIT_NULL
#endif


#if defined(DECODER_S1A_EN) && (DECODER_S1A_EN)
#define S1A_HLD      	(u32)&dec_s1a_hld
#define S1A_LST      	S1A_HLD,
#define S1A_API      	(u32)s1a_decode_api,
#define S1A_MUT_TAB		(u32)s1a_decode_release,
#define BIT_S1A			BIT(INDEX_S1A)
#else
#define S1A_HLD      	NULL_HLD
#define S1A_LST			NULL_LST
#define S1A_API			NULL_API
#define S1A_MUT_TAB		NULL_MUT_TAB
#define BIT_S1A			BIT_NULL
#endif

#if defined(DECODER_MIDI_EN) && (DECODER_MIDI_EN)
#define MIDI_HLD      	(u32)&dec_midi_hld
#define MIDI_LST      	MIDI_HLD,
#define MIDI_API      	(u32)midi_decode_api,
#define MIDI_MUT_TAB	(u32)midi_decode_release,
#define BIT_MIDI		BIT(INDEX_MIDI)
#else
#define MIDI_HLD      	NULL_HLD
#define MIDI_LST		NULL_LST
#define MIDI_API		NULL_API
#define MIDI_MUT_TAB	NULL_MUT_TAB
#define BIT_MIDI		BIT_NULL
#endif

#if defined(DECODER_MIDI_CTRL_EN) && (DECODER_MIDI_CTRL_EN)
#define MIDI_CTRL_HLD      	(u32)&dec_midi_ctrl_hld
#define MIDI_CTRL_LST      	MIDI_CTRL_HLD,
#define MIDI_CTRL_API      	(u32)midi_ctrl_api,
#define MIDI_CTRL_MUT_TAB	(u32)midi_ctrl_release,
#define BIT_MIDI_CTRL		BIT(INDEX_MIDI_CTRL)
#else
#define MIDI_CTRL_HLD      	NULL_HLD
#define MIDI_CTRL_LST		NULL_LST
#define MIDI_CTRL_API		NULL_API
#define MIDI_CTRL_MUT_TAB	NULL_MUT_TAB
#define BIT_MIDI_CTRL		BIT_NULL
#endif

#if defined(DECODER_IMA_EN) && (DECODER_IMA_EN)
#define IMA_HLD      	(u32)&dec_ima_hld
#define IMA_LST      	IMA_HLD,
#define IMA_API      	(u32)ima_decode_api,
#define IMA_MUT_TAB		(u32)ima_decode_release,
#define BIT_IMA			BIT(INDEX_IMA)
#else
#define IMA_HLD      	NULL_HLD
#define IMA_LST			NULL_LST
#define IMA_API			NULL_API
#define IMA_MUT_TAB		NULL_MUT_TAB
#define BIT_IMA			BIT_NULL
#endif

#if defined(DECODER_WAV_EN) && (DECODER_WAV_EN)
#define WAV_HLD      	(u32)&dec_wav_hld
#define WAV_LST      	WAV_HLD,
#define WAV_API      	(u32)wav_decode_api,
#define WAV_MUT_TAB		(u32)wav_decode_release,
#define BIT_WAV			BIT(INDEX_WAV)
#else
#define WAV_HLD      	NULL_HLD
#define WAV_LST			NULL_LST
#define WAV_API			NULL_API
#define WAV_MUT_TAB		NULL_MUT_TAB
#define BIT_WAV			BIT_NULL
#endif

#if defined(DECODER_VBS_EN) && (DECODER_VBS_EN)
#define VBS_HLD      	(u32)&dec_vbs_hld
#define VBS_LST      	VBS_HLD,
#define VBS_API      	(u32)vbs_decode_api,
#define VBS_MUT_TAB		(u32)vbs_decode_release,
#define BIT_VBS			BIT(INDEX_VBS)
#else
#define VBS_HLD      	NULL_HLD
#define VBS_LST			NULL_LST
#define VBS_API			NULL_API
#define VBS_MUT_TAB		NULL_MUT_TAB
#define BIT_VBS			BIT_NULL
#endif

#if defined(DECODER_CLT_EN) && (DECODER_CLT_EN)
#define CLT_HLD      	(u32)&dec_clt_hld
#define CLT_LST      	CLT_HLD,
#define CLT_API      	(u32)clt_decode_api,
#define CLT_MUT_TAB		(u32)clt_decode_release,
#define BIT_CLT			BIT(INDEX_CLT)
#else
#define CLT_HLD      	NULL_HLD
#define CLT_LST			NULL_LST
#define CLT_API			NULL_API
#define CLT_MUT_TAB		NULL_MUT_TAB
#define BIT_CLT			BIT_NULL
#endif

#endif /* DSM_DECODER_MSG_TAB_H_ */
