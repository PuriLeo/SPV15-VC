#ifndef __DEV_PMU_FIELD_H__
#define __DEV_PMU_FIELD_H__

#include <typedef.h>
/*******************************************************************************
 * Auto-generated Content
 ******************************************************************************/


/***********************************STATE_CTL***********************************/
typedef struct{
    __IO uint32_t STATE_SET           : 2;
    __IO uint32_t STATE_MODE          : 1;
         uint32_t RESERVED0           : 29;
}DEV_PMU_STATE_CTL_Field;
/****DEV_PMUSTATE_CTL end****/

/***********************************PWR_CTL***********************************/
typedef struct{
    __IO uint32_t NORM_DVDD_EN        : 1;
    __IO uint32_t NORM_SVDD_EN        : 1;
    __IO uint32_t NORM_IOVCC_EN       : 1;
    __I  uint32_t NORM_NORVCC_EN      : 1;
    __I  uint32_t NORM_AVCC_EN        : 1;
    __IO uint32_t NORM_BGR_EN         : 1;
    __IO uint32_t NORM_OSC_EN         : 1;
    __IO uint32_t NORM_DET_EN         : 1;
    __IO uint32_t NORM_CLK_EN         : 1;
    __I  uint32_t HIBE_NORNSS_PU      : 1;
    __I  uint32_t NORM_VDDQ_EN        : 1;
    __I  uint32_t STBY_NORVCC_EN      : 1;
    __IO uint32_t NORM_LVSH_EN        : 1;
    __IO uint32_t SEQ_DIV_UP          : 2;
    __I  uint32_t NORM_IORST_EN       : 1;
    __IO uint32_t FORCE_DVDD_EN       : 1;
    __IO uint32_t FORCE_SVDD_EN       : 1;
    __IO uint32_t FORCE_IOVCC_EN      : 1;
    __I  uint32_t FORCE_NORVCC_EN     : 1;
    __I  uint32_t FORCE_AVCC_EN       : 1;
    __IO uint32_t FORCE_BGR_EN        : 1;
    __IO uint32_t FORCE_OSC_EN        : 1;
    __IO uint32_t FORCE_DET_EN        : 1;
    __IO uint32_t FORCE_CLK_EN        : 1;
    __I  uint32_t FORCE_NORNSS_PU     : 1;
    __I  uint32_t FORCE_VDDQ_EN       : 1;
    __IO uint32_t FORCE_ISO_EN        : 1;
    __IO uint32_t FORCE_LVSH_EN       : 1;
    __IO uint32_t SEQ_DIV_DN          : 2;
    __I  uint32_t FORCE_IORST_EN      : 1;
}DEV_PMU_PWR_CTL_Field;
/****DEV_PMUPWR_CTL end****/

/***********************************VOLT_CTL***********************************/
typedef struct{
    __IO uint32_t IOVCC_VOLT          : 3;
    __IO uint32_t SIOVCC_SEL          : 1;
    __I  uint32_t AVCC_SEL            : 3;
         uint32_t RESERVED0           : 1;
    __IO uint32_t DVDD_VOLT           : 2;
         uint32_t RESERVED1           : 22;
}DEV_PMU_VOLT_CTL_Field;
/****DEV_PMUVOLT_CTL end****/

/***********************************ALARM_CTL***********************************/
typedef struct{
    __IO uint32_t ALARM_EN            : 1;
    __IO uint32_t ALARM_ON            : 1;
         uint32_t RESERVED0           : 2;
    __IO uint32_t ALARM_TIME          : 3;
    __IO uint32_t ALARM_DET           : 1;
    __IO uint32_t DET_TIME            : 2;
    __IO uint32_t OSC_PMU_ON          : 1;
    __IO uint32_t PMU_32K_ON          : 1;
         uint32_t RESERVED1           : 20;
}DEV_PMU_ALARM_CTL_Field;
/****DEV_PMUALARM_CTL end****/

/***********************************TRIM_CTL***********************************/
typedef struct{
    __IO uint32_t BGR_TRIM            : 4;
    __IO uint32_t LPV_TRIM            : 1;
         uint32_t RESERVED0           : 3;
    __IO uint32_t OSC_PMU_TRIM        : 6;
         uint32_t RESERVED1           : 18;
}DEV_PMU_TRIM_CTL_Field;
/****DEV_PMUTRIM_CTL end****/

/***********************************LVD_CTL***********************************/
typedef struct{
    __IO uint32_t LVD_EN              : 1;
    __IO uint32_t LVD_VOLT            : 3;
    __IO uint32_t LVD_DEB_TIME        : 3;
         uint32_t RESERVED0           : 1;
    __IO uint32_t LVD_POL             : 2;
         uint32_t RESERVED1           : 22;
}DEV_PMU_LVD_CTL_Field;
/****DEV_PMULVD_CTL end****/

/***********************************LVR_CTL***********************************/
typedef struct{
    __IO uint32_t LVR_EN              : 1;
    __IO uint32_t LVR_VOLT            : 3;
    __IO uint32_t LVR_DEB_TIME        : 3;
    __IO uint32_t LVR_POL             : 1;
    __IO uint32_t LVR_RST_SYS         : 1;
    __IO uint32_t LVR_RST_PMU         : 1;
    __IO uint32_t LVR_EXT_EN          : 1;
    __IO uint32_t LVR_LVSH_EN         : 1;
    __IO uint32_t LVR_EFUSE_EN        : 1;
         uint32_t RESERVED0           : 19;
}DEV_PMU_LVR_CTL_Field;
/****DEV_PMULVR_CTL end****/

/***********************************INT_EN***********************************/
typedef struct{
    __IO uint32_t ONOFF0_INT          : 1;
    __IO uint32_t ONOFF1_INT          : 1;
    __IO uint32_t ONOFF2_INT          : 1;
    __IO uint32_t ONOFF3_INT          : 1;
    __IO uint32_t ALARM_INT           : 1;
    __IO uint32_t LVD_INT             : 1;
    __IO uint32_t LVR_INT             : 1;
    __IO uint32_t RCL_INT             : 1;
         uint32_t RESERVED0           : 24;
}DEV_PMU_INT_EN_Field;
/****DEV_PMUINT_EN end****/

/***********************************WAK_EN***********************************/
typedef struct{
    __IO uint32_t ONOFF0_WAK          : 1;
    __IO uint32_t ONOFF1_WAK          : 1;
    __IO uint32_t ONOFF2_WAK          : 1;
    __IO uint32_t ONOFF3_WAK          : 1;
    __IO uint32_t LVD_WAK             : 1;
    __IO uint32_t LVR_WAK             : 1;
    __IO uint32_t ALARM_WAK           : 1;
         uint32_t RESERVED0           : 25;
}DEV_PMU_WAK_EN_Field;
/****DEV_PMUWAK_EN end****/

/***********************************PEND***********************************/
typedef struct{
    __IO uint32_t ONOFF0_PEND         : 1;
    __IO uint32_t ONOFF1_PEND         : 1;
    __IO uint32_t ONOFF2_PEND         : 1;
    __IO uint32_t ONOFF3_PEND         : 1;
    __IO uint32_t LVD_PEND            : 1;
    __IO uint32_t LVR_PEND            : 1;
    __IO uint32_t ALARM_PEND          : 1;
    __IO uint32_t RCL_PEND            : 1;
    __IO uint32_t EFUSE_PEND          : 1;
         uint32_t RESERVED0           : 23;
}DEV_PMU_PEND_Field;
/****DEV_PMUPEND end****/

/***********************************STAT***********************************/
typedef struct{
    __I  uint32_t ONOFF0_OUT          : 1;
    __I  uint32_t ONOFF0_DEB          : 1;
    __I  uint32_t ONOFF1_OUT          : 1;
    __I  uint32_t ONOFF1_DEB          : 1;
    __I  uint32_t ONOFF2_OUT          : 1;
    __I  uint32_t ONOFF2_DEB          : 1;
    __I  uint32_t ONOFF3_OUT          : 1;
    __I  uint32_t ONOFF3_DEB          : 1;
    __I  uint32_t LVD_OUT             : 1;
    __I  uint32_t LVD_DEB             : 1;
         uint32_t RESERVED0           : 22;
}DEV_PMU_STAT_Field;
/****DEV_PMUSTAT end****/

/***********************************ONOFF0_CTL***********************************/
typedef struct{
    __IO uint32_t ONOFF_RUN           : 1;
    __IO uint32_t ONOFF_ON            : 1;
    __IO uint32_t ONOFF_EDGE          : 2;
    __IO uint32_t ONOFF_TIME          : 3;
    __IO uint32_t ONOFF_OP            : 1;
         uint32_t RESERVED0           : 24;
}DEV_PMU_ONOFF0_CTL_Field;
/****DEV_PMUONOFF0_CTL end****/

/***********************************ONOFF0_SEL***********************************/
typedef struct{
    __IO uint32_t GPIO_SEL            : 24;
         uint32_t RESERVED0           : 8;
}DEV_PMU_ONOFF0_SEL_Field;
/****DEV_PMUONOFF0_SEL end****/

/***********************************ONOFF1_CTL***********************************/
typedef struct{
    __IO uint32_t ONOFF_RUN           : 1;
    __IO uint32_t ONOFF_ON            : 1;
    __IO uint32_t ONOFF_EDGE          : 2;
    __IO uint32_t ONOFF_TIME          : 3;
    __IO uint32_t ONOFF_OP            : 1;
         uint32_t RESERVED0           : 24;
}DEV_PMU_ONOFF1_CTL_Field;
/****DEV_PMUONOFF1_CTL end****/

/***********************************ONOFF1_SEL***********************************/
typedef struct{
    __IO uint32_t GPIO_SEL            : 24;
         uint32_t RESERVED0           : 8;
}DEV_PMU_ONOFF1_SEL_Field;
/****DEV_PMUONOFF1_SEL end****/

/***********************************ONOFF2_CTL***********************************/
typedef struct{
    __IO uint32_t ONOFF_RUN           : 1;
    __IO uint32_t ONOFF_ON            : 1;
    __IO uint32_t ONOFF_EDGE          : 2;
    __IO uint32_t ONOFF_TIME          : 3;
    __IO uint32_t ONOFF_OP            : 1;
         uint32_t RESERVED0           : 24;
}DEV_PMU_ONOFF2_CTL_Field;
/****DEV_PMUONOFF2_CTL end****/

/***********************************ONOFF2_SEL***********************************/
typedef struct{
    __IO uint32_t GPIO_SEL            : 24;
         uint32_t RESERVED0           : 8;
}DEV_PMU_ONOFF2_SEL_Field;
/****DEV_PMUONOFF2_SEL end****/

/***********************************ONOFF3_CTL***********************************/
typedef struct{
    __IO uint32_t ONOFF_RUN           : 1;
    __IO uint32_t ONOFF_ON            : 1;
    __IO uint32_t ONOFF_EDGE          : 2;
    __IO uint32_t ONOFF_TIME          : 3;
    __IO uint32_t ONOFF_OP            : 1;
         uint32_t RESERVED0           : 24;
}DEV_PMU_ONOFF3_CTL_Field;
/****DEV_PMUONOFF3_CTL end****/

/***********************************ONOFF3_SEL***********************************/
typedef struct{
    __IO uint32_t GPIO_SEL            : 24;
         uint32_t RESERVED0           : 8;
}DEV_PMU_ONOFF3_SEL_Field;
/****DEV_PMUONOFF3_SEL end****/

/***********************************GPIO_LAT***********************************/
typedef struct{
    __IO uint32_t GPIO_LAT            : 24;
         uint32_t RESERVED0           : 8;
}DEV_PMU_GPIO_LAT_Field;
/****DEV_PMUGPIO_LAT end****/

/***********************************GPIO_HLD***********************************/
typedef struct{
    __IO uint32_t GPIO_HLD            : 24;
         uint32_t RESERVED0           : 8;
}DEV_PMU_GPIO_HLD_Field;
/****DEV_PMUGPIO_HLD end****/

/***********************************DEV_PMU register***********************************/
typedef struct{
    union
    {
        __IO    uint32_t    STATE_CTL;                               /* 0x0    PMU State Machine Control */
        DEV_PMU_STATE_CTL_Field    STATE_CTL_f;
    };
    union
    {
        __IO    uint32_t    PWR_CTL;                                 /* 0x4    PMU Power Control */
        DEV_PMU_PWR_CTL_Field    PWR_CTL_f;
    };
    union
    {
        __IO    uint32_t    VOLT_CTL;                                /* 0x8    PMU Voltage Control */
        DEV_PMU_VOLT_CTL_Field    VOLT_CTL_f;
    };
    uint32_t    RESERVED0;
    union
    {
        __IO    uint32_t    ALARM_CTL;                               /* 0x10    PMU Alarm Control */
        DEV_PMU_ALARM_CTL_Field    ALARM_CTL_f;
    };
    union
    {
        __IO    uint32_t    TRIM_CTL;                                /* 0x14    PMU Trim Control */
        DEV_PMU_TRIM_CTL_Field    TRIM_CTL_f;
    };
    union
    {
        __IO    uint32_t    LVD_CTL;                                 /* 0x18    PMU LVD Control */
        DEV_PMU_LVD_CTL_Field    LVD_CTL_f;
    };
    union
    {
        __IO    uint32_t    LVR_CTL;                                 /* 0x1c    PMU LVR Control */
        DEV_PMU_LVR_CTL_Field    LVR_CTL_f;
    };
    union
    {
        __IO    uint32_t    INT_EN;                                  /* 0x20    PMU Interrupt Control */
        DEV_PMU_INT_EN_Field    INT_EN_f;
    };
    union
    {
        __IO    uint32_t    WAK_EN;                                  /* 0x24    PMU Wakeup Control */
        DEV_PMU_WAK_EN_Field    WAK_EN_f;
    };
    union
    {
        __IO    uint32_t    PEND;                                    /* 0x28    PMU Pending */
        DEV_PMU_PEND_Field    PEND_f;
    };
    union
    {
        __I     uint32_t    STAT;                                    /* 0x2c    PMU Status */
        DEV_PMU_STAT_Field    STAT_f;
    };
    union
    {
        __IO    uint32_t    ONOFF0_CTL;                              /* 0x30    PMU ONOFF0 Control */
        DEV_PMU_ONOFF0_CTL_Field    ONOFF0_CTL_f;
    };
    union
    {
        __IO    uint32_t    ONOFF0_SEL;                              /* 0x34    PMU ONOFF0 Select */
        DEV_PMU_ONOFF0_SEL_Field    ONOFF0_SEL_f;
    };
    union
    {
        __IO    uint32_t    ONOFF1_CTL;                              /* 0x38    PMU ONOFF1 Control */
        DEV_PMU_ONOFF1_CTL_Field    ONOFF1_CTL_f;
    };
    union
    {
        __IO    uint32_t    ONOFF1_SEL;                              /* 0x3c    PMU ONOFF1 Select */
        DEV_PMU_ONOFF1_SEL_Field    ONOFF1_SEL_f;
    };
    union
    {
        __IO    uint32_t    ONOFF2_CTL;                              /* 0x40    PMU ONOFF2 Control */
        DEV_PMU_ONOFF2_CTL_Field    ONOFF2_CTL_f;
    };
    union
    {
        __IO    uint32_t    ONOFF2_SEL;                              /* 0x44    PMU ONOFF2 Select */
        DEV_PMU_ONOFF2_SEL_Field    ONOFF2_SEL_f;
    };
    union
    {
        __IO    uint32_t    ONOFF3_CTL;                              /* 0x48    PMU ONOFF3 Control */
        DEV_PMU_ONOFF3_CTL_Field    ONOFF3_CTL_f;
    };
    union
    {
        __IO    uint32_t    ONOFF3_SEL;                              /* 0x4c    PMU ONOFF3 Select */
        DEV_PMU_ONOFF3_SEL_Field    ONOFF3_SEL_f;
    };
    union
    {
        __IO    uint32_t    GPIO_LAT;                                /* 0x50    PMU Interrupt Control */
        DEV_PMU_GPIO_LAT_Field    GPIO_LAT_f;
    };
    union
    {
        __IO    uint32_t    GPIO_HLD;                                /* 0x54    PMU HOLD Control */
        DEV_PMU_GPIO_HLD_Field    GPIO_HLD_f;
    };
}DEV_PMU_RegDef_f;
/****DEV_PMU end****/

/*******************************************************************************
 * User-defined Contents
 ******************************************************************************/



#endif
