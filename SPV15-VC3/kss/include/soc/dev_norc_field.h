#ifndef __DEV_NORC_FIELD_H__
#define __DEV_NORC_FIELD_H__

#include <typedef.h>
/*******************************************************************************
 * Auto-generated Content
 ******************************************************************************/


/***********************************CTL***********************************/
typedef struct{
    __IO uint32_t SPI_WIDTH           : 2;
    __IO uint32_t ADR_MODE            : 1;
    __IO uint32_t FAST_MODE           : 1;
    __IO uint32_t DIO_MODE            : 1;
    __IO uint32_t ADR_BYTE            : 1;
    __IO uint32_t WAIT_CYCLE          : 2;
    __IO uint32_t DUMY_CYCLE          : 4;
    __IO uint32_t DELAY_CHAIN         : 5;
    __IO uint32_t HOLD_MODE           : 1;
    __IO uint32_t HOLD_CYCLE          : 2;
    __IO uint32_t STOP_CYCLE          : 2;
    __IO uint32_t SPI_MODE            : 2;
    __IO uint32_t NOR_WAIT            : 1;
    __IO uint32_t PREF_EN             : 1;
    __IO uint32_t PREF_MODE           : 1;
    __IO uint32_t UNCA_CONT           : 1;
    __IO uint32_t CACH_CONT           : 1;
    __IO uint32_t SOFT_CONT           : 1;
    __IO uint32_t DUAL_DEPTH          : 1;
    __IO uint32_t DUAL_WIDTH          : 1;
}DEV_NORC_CTL_Field;
/****DEV_NORCCTL end****/

/***********************************SOFT_CTL***********************************/
typedef struct{
    __IO uint32_t SOFT_STA            : 1;
    __IO uint32_t BUFF_CLR            : 1;
    __IO uint32_t CMD_STA             : 1;
    __IO uint32_t CMD_NSS             : 1;
    __IO uint32_t CMD_DAT             : 8;
    __IO uint32_t SOFT_CMD            : 1;
         uint32_t RESERVED0           : 19;
}DEV_NORC_SOFT_CTL_Field;
/****DEV_NORCSOFT_CTL end****/

/***********************************SOFT_STA***********************************/
typedef struct{
    __I  uint32_t FIFO_LEVEL          : 4;
    __I  uint32_t EMPTY               : 1;
    __I  uint32_t BUS_IDLE            : 1;
    __I  uint32_t NOR_WAIT            : 1;
         uint32_t RESERVED0           : 25;
}DEV_NORC_SOFT_STA_Field;
/****DEV_NORCSOFT_STA end****/

/***********************************ENCRY_CTL***********************************/
typedef struct{
    __IO uint32_t EN0                 : 1;
    __IO uint32_t EN1                 : 1;
         uint32_t RESERVED0           : 3;
    __IO uint32_t ALG                 : 1;
         uint32_t RESERVED1           : 26;
}DEV_NORC_ENCRY_CTL_Field;
/****DEV_NORCENCRY_CTL end****/

/***********************************ENCRY_SEED***********************************/
typedef struct{
    __O  uint32_t SEED                : 32;
}DEV_NORC_ENCRY_SEED_Field;
/****DEV_NORCENCRY_SEED end****/

/***********************************ENCRY_BASE0***********************************/
typedef struct{
         uint32_t RESERVED0           : 12;
    __IO uint32_t ADDR                : 14;
         uint32_t RESERVED1           : 6;
}DEV_NORC_ENCRY_BASE0_Field;
/****DEV_NORCENCRY_BASE0 end****/

/***********************************ENCRY_END0***********************************/
typedef struct{
         uint32_t RESERVED0           : 12;
    __IO uint32_t ADDR                : 14;
         uint32_t RESERVED1           : 6;
}DEV_NORC_ENCRY_END0_Field;
/****DEV_NORCENCRY_END0 end****/

/***********************************VER***********************************/
typedef struct{
    __I  uint32_t NORC_CACH           : 1;
    __I  uint32_t NORC_BYPS           : 1;
    __I  uint32_t NORC_UNCA           : 1;
    __I  uint32_t NORC_SGLE           : 1;
    __I  uint32_t NORC_SOFT           : 1;
    __I  uint32_t NORC_ENCR           : 2;
    __I  uint32_t PREF_EN             : 1;
    __I  uint32_t CONT_EN             : 1;
    __I  uint32_t DUAL_EN             : 1;
    __I  uint32_t PERF_EN             : 1;
    __I  uint32_t SYNC_EN             : 1;
    __I  uint32_t ALG0                : 1;
    __I  uint32_t ALG1                : 1;
    __I  uint32_t WIR2                : 1;
    __I  uint32_t WIR4                : 1;
    __I  uint32_t WIR8                : 1;
    __I  uint32_t ADR4                : 1;
         uint32_t RESERVED0           : 14;
}DEV_NORC_VER_Field;
/****DEV_NORCVER end****/

/***********************************DEV_NORC register***********************************/
typedef struct{
    union
    {
        __IO    uint32_t    CTL;                                     /* 0x0    NORCTRL Control */
        DEV_NORC_CTL_Field    CTL_f;
    };
    union
    {
        __IO    uint32_t    SOFT_CTL;                                /* 0x4    Software Control */
        DEV_NORC_SOFT_CTL_Field    SOFT_CTL_f;
    };
    union
    {
        __I     uint32_t    SOFT_STA;                                /* 0x8    Software STATUS */
        DEV_NORC_SOFT_STA_Field    SOFT_STA_f;
    };
    uint32_t    RESERVED0[9];
    union
    {
        __IO    uint32_t    ENCRY_CTL;                               /* 0x30    Encrypt Control */
        DEV_NORC_ENCRY_CTL_Field    ENCRY_CTL_f;
    };
    union
    {
        __O     uint32_t    ENCRY_SEED;                              /* 0x34    Encrypt Seed */
        DEV_NORC_ENCRY_SEED_Field    ENCRY_SEED_f;
    };
    union
    {
        __IO    uint32_t    ENCRY_BASE0;                             /* 0x38    Encrypt Area0 Start Address */
        DEV_NORC_ENCRY_BASE0_Field    ENCRY_BASE0_f;
    };
    union
    {
        __IO    uint32_t    ENCRY_END0;                              /* 0x3c    Encrypt Area0 End Address */
        DEV_NORC_ENCRY_END0_Field    ENCRY_END0_f;
    };
    uint32_t    RESERVED1[16];
    union
    {
        __I     uint32_t    VER;                                     /* 0x80    Version */
        DEV_NORC_VER_Field    VER_f;
    };
}DEV_NORC_RegDef_f;
/****DEV_NORC end****/

/*******************************************************************************
 * User-defined Contents
 ******************************************************************************/



#endif
