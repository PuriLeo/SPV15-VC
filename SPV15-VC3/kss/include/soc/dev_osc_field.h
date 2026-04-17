#ifndef __DEV_OSC_FIELD_H__
#define __DEV_OSC_FIELD_H__

#include <typedef.h>
/*******************************************************************************
 * Auto-generated Content
 ******************************************************************************/


/***********************************AUDIO_CTL***********************************/
typedef struct{
    __IO uint32_t TRIM                : 6;
         uint32_t RESERVED0           : 2;
    __IO uint32_t EN                  : 1;
         uint32_t RESERVED1           : 23;
}DEV_OSC_AUDIO_CTL_Field;
/****DEV_OSCAUDIO_CTL end****/

/***********************************CORE_CTL***********************************/
typedef struct{
    __IO uint32_t TRIM                : 7;
         uint32_t RESERVED0           : 1;
    __IO uint32_t EN                  : 1;
         uint32_t RESERVED1           : 23;
}DEV_OSC_CORE_CTL_Field;
/****DEV_OSCCORE_CTL end****/

/***********************************DEV_OSC register***********************************/
typedef struct{
    union
    {
        __IO    uint32_t    AUDIO_CTL;                               /* 0x0    OSC AUDIO Clock Control(49.152M) */
        DEV_OSC_AUDIO_CTL_Field    AUDIO_CTL_f;
    };
    union
    {
        __IO    uint32_t    CORE_CTL;                                /* 0x4    OSC CORE Clock Control(80M~160M) */
        DEV_OSC_CORE_CTL_Field    CORE_CTL_f;
    };
}DEV_OSC_RegDef_f;
/****DEV_OSC end****/

/*******************************************************************************
 * User-defined Contents
 ******************************************************************************/



#endif
