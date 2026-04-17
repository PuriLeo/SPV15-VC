#ifndef __DEV_I2C_FIELD_H__
#define __DEV_I2C_FIELD_H__

#include <typedef.h>
/*******************************************************************************
 * Auto-generated Content
 ******************************************************************************/


/***********************************CFG***********************************/
typedef struct{
    __IO uint32_t MODE                : 1;
    __IO uint32_t SLV_ADDR            : 7;
    __IO uint32_t DIV_COE             : 8;
    __IO uint32_t I2C_EN              : 1;
         uint32_t RESERVED0           : 6;
    __IO uint32_t TOUT_EN             : 1;
    __IO uint32_t TOUT_CNT            : 8;
}DEV_I2C_CFG_Field;
/****DEV_I2CCFG end****/

/***********************************CTL***********************************/
typedef struct{
    __IO uint32_t TX_DAT              : 8;
    __IO uint32_t TX_ACK              : 1;
         uint32_t RESERVED0           : 3;
    __IO uint32_t CMD                 : 2;
         uint32_t RESERVED1           : 18;
}DEV_I2C_CTL_Field;
/****DEV_I2CCTL end****/

/***********************************IE***********************************/
typedef struct{
    __IO uint32_t STOP_DET            : 1;
    __IO uint32_t BYTE_END            : 1;
    __IO uint32_t NACK_DET            : 1;
    __IO uint32_t START_END           : 1;
    __IO uint32_t BUS_ERR             : 1;
    __IO uint32_t TIMEOUT_END         : 1;
         uint32_t RESERVED0           : 26;
}DEV_I2C_IE_Field;
/****DEV_I2CIE end****/

/***********************************PD***********************************/
typedef struct{
    __IO uint32_t STOP_DET            : 1;
    __IO uint32_t BYTE_END            : 1;
    __IO uint32_t NACK_DET            : 1;
    __IO uint32_t START_END           : 1;
    __IO uint32_t BUS_ERR             : 1;
    __IO uint32_t TIMEOUT_END         : 1;
         uint32_t RESERVED0           : 26;
}DEV_I2C_PD_Field;
/****DEV_I2CPD end****/

/***********************************STA***********************************/
typedef struct{
    __I  uint32_t BUSY                : 1;
    __I  uint32_t RX_ACK              : 1;
    __I  uint32_t RW_FLAG             : 1;
    __I  uint32_t ADDR_VALID          : 1;
    __I  uint32_t TX_BUF_FULL         : 1;
    __I  uint32_t RX_BUF_FULL         : 1;
         uint32_t RESERVED0           : 2;
    __I  uint32_t I2C_FSM             : 4;
         uint32_t RESERVED1           : 20;
}DEV_I2C_STA_Field;
/****DEV_I2CSTA end****/

/***********************************RX_DAT***********************************/
typedef struct{
    __I  uint32_t RX_DAT              : 8;
         uint32_t RESERVED0           : 24;
}DEV_I2C_RX_DAT_Field;
/****DEV_I2CRX_DAT end****/

/***********************************DEV_I2C register***********************************/
typedef struct{
    union
    {
        __IO    uint32_t    CFG;                                     /* 0x0    I2C Configure */
        DEV_I2C_CFG_Field    CFG_f;
    };
    union
    {
        __IO    uint32_t    CTL;                                     /* 0x4    I2C Control */
        DEV_I2C_CTL_Field    CTL_f;
    };
    union
    {
        __IO    uint32_t    IE;                                      /* 0x8    I2C Interrupt Enable */
        DEV_I2C_IE_Field    IE_f;
    };
    union
    {
        __IO    uint32_t    PD;                                      /* 0xc    I2C Interrupt Pending */
        DEV_I2C_PD_Field    PD_f;
    };
    union
    {
        __I     uint32_t    STA;                                     /* 0x10    I2C Status */
        DEV_I2C_STA_Field    STA_f;
    };
    union
    {
        __I     uint32_t    RX_DAT;                                  /* 0x14    I2C Rx Data(FIFO) */
        DEV_I2C_RX_DAT_Field    RX_DAT_f;
    };
}DEV_I2C_RegDef_f;
/****DEV_I2C end****/

/*******************************************************************************
 * User-defined Contents
 ******************************************************************************/



#endif
