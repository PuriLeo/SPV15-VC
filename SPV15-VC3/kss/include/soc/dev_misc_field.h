#ifndef __DEV_MISC_FIELD_H__
#define __DEV_MISC_FIELD_H__

#include <typedef.h>
/*******************************************************************************
 * Auto-generated Content
 ******************************************************************************/


/***********************************PU_CTL***********************************/
typedef struct{
    __I  uint32_t JTAG_DIS            : 1;
    __I  uint32_t JTAG2_DIS           : 1;
    __I  uint32_t DM_SLEEP            : 1;
    __I  uint32_t STOP_RESET          : 1;
    __I  uint32_t DM_MAP_EN           : 1;
    __I  uint32_t DBG_STOP            : 1;
    __IO uint32_t SLEEP_SEL           : 1;
    __I  uint32_t RX_EVT              : 1;
    __IO uint32_t TX_EVT              : 2;
    __IO uint32_t NICE_EN             : 1;
    __I  uint32_t IRQ_MASK            : 1;
         uint32_t RESERVED0           : 20;
}DEV_MISC_PU_CTL_Field;
/****DEV_MISCPU_CTL end****/

/***********************************EM_CTL***********************************/
typedef struct{
    __IO uint32_t RAMD0_BIST_EN       : 1;
    __IO uint32_t RAMD1_BIST_EN       : 1;
    __IO uint32_t CACHE_BIST_EN       : 1;
         uint32_t RESERVED0           : 1;
    __IO uint32_t MEM_SEL             : 4;
         uint32_t RESERVED1           : 8;
    __IO uint32_t ROM_FAKE            : 1;
    __IO uint32_t MEM_LS              : 1;
         uint32_t RESERVED2           : 14;
}DEV_MISC_EM_CTL_Field;
/****DEV_MISCEM_CTL end****/

/***********************************EM_STAT***********************************/
typedef struct{
    __I  uint32_t RAM0_BIST_DONE      : 1;
    __I  uint32_t RAM1_BIST_DONE      : 1;
    __I  uint32_t CACHE_BIST_DONE     : 1;
         uint32_t RESERVED0           : 13;
    __I  uint32_t RAM0_BIST_FAIL      : 1;
    __I  uint32_t RAM1_BIST_FAIL      : 1;
    __I  uint32_t CACHE_BIST_FAIL     : 1;
         uint32_t RESERVED1           : 13;
}DEV_MISC_EM_STAT_Field;
/****DEV_MISCEM_STAT end****/

/***********************************PA_CTL***********************************/
typedef struct{
    __IO uint32_t PA_DLSEL            : 2;
         uint32_t RESERVED0           : 2;
    __IO uint32_t LVD_BRA             : 1;
    __IO uint32_t LVR_BRA             : 1;
    __IO uint32_t SOF_BRA             : 1;
         uint32_t RESERVED1           : 25;
}DEV_MISC_PA_CTL_Field;
/****DEV_MISCPA_CTL end****/

/***********************************LOCK_CTL***********************************/
typedef struct{

    __I  uint32_t NICE_SIMD_BAN       : 1;
    __I  uint32_t NICE_ACC_BAN        : 1;
    __I  uint32_t RAM_BAN             : 1;
         uint32_t RESERVED0           : 1;
}DEV_MISC_LOCK_CTL_Field;
/****DEV_MISCLOCK_CTL end****/

/***********************************SOFT_CTL***********************************/
typedef struct{

    __IO uint32_t SOFT_PD		      : 1;
    	 uint32_t RESERVED0			  : 3;
    __O  uint32_t SOFT_SET            : 1;
         uint32_t RESERVED1           : 27;
}DEV_MISC_SOFT_CTL_Field;
/****DEV_MISCSOFT_CTL end****/

/***********************************DEV_MISC register***********************************/
typedef struct{
    union
    {
        __IO    uint32_t    CPU_CTL;                                 /* 0x0    CPU Control */
        DEV_MISC_PU_CTL_Field    CPU_CTL_f;
    };
    union
    {
        __IO    uint32_t    MEM_CTL;                                 /* 0x4    Memory Control */
        DEV_MISC_EM_CTL_Field    MEM_CTL_f;
    };
    union
    {
        __I     uint32_t    MEM_STAT;                                /* 0x8    Memory Status */
        DEV_MISC_EM_STAT_Field    MEM_STAT_f;
    };
    union
    {
        __IO    uint32_t    PA_CTL;                                  /* 0xc    PA Control */
        DEV_MISC_PA_CTL_Field    PA_CTL_f;
    };
    union
    {
        __I     uint32_t    LOCK_CTL;                                /* 0x10    Lock Control */
        DEV_MISC_LOCK_CTL_Field    LOCK_CTL_f;
    };
    uint32_t RESERVED0[3];
    union
    {
        __IO     uint32_t    SOFT_CTL;                               /* 0x20    Soft Control */
        DEV_MISC_SOFT_CTL_Field    SOFT_CTL_f;
    };
}DEV_MISC_RegDef_f;
/****DEV_MISC end****/

/*******************************************************************************
 * User-defined Contents
 ******************************************************************************/



#endif
