#ifndef __DEV_SPIN_FIELD_H__
#define __DEV_SPIN_FIELD_H__

#include <typedef.h>
/*******************************************************************************
 * Auto-generated Content
 ******************************************************************************/


/***********************************CTL***********************************/
typedef struct{
    __IO uint32_t SPI_EN              : 1;
    __IO uint32_t SPI_CS              : 1;
    __IO uint32_t SPI_TX_EN           : 1;
    __IO uint32_t SPI_RX_EN           : 1;
    __IO uint32_t CS_MODE             : 1;
    __IO uint32_t MULTI_NSS           : 1;
    __IO uint32_t SPI_WIDTH           : 2;
    __IO uint32_t DIO_MODE            : 1;
    __IO uint32_t MS_MODE             : 1;
    __IO uint32_t SPI_MODE            : 2;
    __IO uint32_t DELAY_CHAIN         : 5;
    __IO uint32_t TX_FIFO_RST         : 1;
    __IO uint32_t RX_FIFO_RST         : 1;
    __IO uint32_t TX_FIFO_THR         : 4;
         uint32_t RESERVED0           : 1;
    __IO uint32_t RX_FIFO_THR         : 4;
         uint32_t RESERVED1           : 1;
    __IO uint32_t LOOP_BACK           : 1;
    __IO uint32_t DIO_SWAP            : 1;
    __IO uint32_t LSB_MODE            : 1;
}DEV_SPIn_CTL_Field;
/****DEV_SPInCTL end****/

/***********************************STA***********************************/
typedef struct{
    __IO uint32_t SPI_WORK            : 1;
         uint32_t RESERVED0           : 7;
    __I  uint32_t SPI_IDLE            : 1;
         uint32_t RESERVED1           : 7;
    __I  uint32_t TX_LEVEL            : 4;
         uint32_t RESERVED2           : 1;
    __I  uint32_t TX_FULL             : 1;
    __I  uint32_t TX_EMPTY            : 1;
         uint32_t RESERVED3           : 1;
    __I  uint32_t RX_LEVEL            : 4;
         uint32_t RESERVED4           : 1;
    __I  uint32_t RX_FULL             : 1;
    __I  uint32_t RX_EMPTY            : 1;
         uint32_t RESERVED5           : 1;
}DEV_SPIn_STA_Field;
/****DEV_SPInSTA end****/

/***********************************RX_NUM***********************************/
typedef struct{
    __IO uint32_t RX_NUM              : 24;
    __IO uint32_t RX_START            : 1;
         uint32_t RESERVED0           : 7;
}DEV_SPIn_RX_NUM_Field;
/****DEV_SPInRX_NUM end****/

/***********************************RX_CNT***********************************/
typedef struct{
    __I  uint32_t RX_CNT              : 24;
         uint32_t RESERVED0           : 8;
}DEV_SPIn_RX_CNT_Field;
/****DEV_SPInRX_CNT end****/

/***********************************TX_DAT***********************************/
typedef struct{
    __O  uint32_t TX_DATA             : 8;
         uint32_t RESERVED0           : 24;
}DEV_SPIn_TX_DAT_Field;
/****DEV_SPInTX_DAT end****/

/***********************************RX_DAT***********************************/
typedef struct{
    __I  uint32_t RX_DATA             : 8;
         uint32_t RESERVED0           : 24;
}DEV_SPIn_RX_DAT_Field;
/****DEV_SPInRX_DAT end****/

/***********************************PD***********************************/
typedef struct{
    __IO uint32_t TX_THR              : 1;
    __IO uint32_t RX_THR              : 1;
    __IO uint32_t TX_OF               : 1;
    __IO uint32_t RX_UF               : 1;
    __IO uint32_t TX_END              : 1;
    __IO uint32_t RX_END              : 1;
    __IO uint32_t TX_UF               : 1;
    __IO uint32_t RX_OF               : 1;
         uint32_t RESERVED0           : 24;
}DEV_SPIn_PD_Field;
/****DEV_SPInPD end****/

/***********************************IE***********************************/
typedef struct{
    __IO uint32_t TX_THR              : 1;
    __IO uint32_t RX_THR              : 1;
    __IO uint32_t TX_OF               : 1;
    __IO uint32_t RX_UF               : 1;
    __IO uint32_t TX_END              : 1;
    __IO uint32_t RX_END              : 1;
    __IO uint32_t TX_UF               : 1;
    __IO uint32_t RX_OF               : 1;
         uint32_t RESERVED0           : 8;
    __IO uint32_t TX_DMA_EN           : 1;
    __IO uint32_t RX_DMA_EN           : 1;
         uint32_t RESERVED1           : 14;
}DEV_SPIn_IE_Field;
/****DEV_SPInIE end****/

/***********************************DEV_SPIn register***********************************/
typedef struct{
    union
    {
        __IO    uint32_t    CTL;                                     /* 0x0    SPI Configuration */
        DEV_SPIn_CTL_Field    CTL_f;
    };
    union
    {
        __IO    uint32_t    STA;                                     /* 0x4    SPI Control */
        DEV_SPIn_STA_Field    STA_f;
    };
    union
    {
        __IO    uint32_t    RX_NUM;                                  /* 0x8    SPI Threshold */
        DEV_SPIn_RX_NUM_Field    RX_NUM_f;
    };
    union
    {
        __I     uint32_t    RX_CNT;                                  /* 0xc    RESERVED */
        DEV_SPIn_RX_CNT_Field    RX_CNT_f;
    };
    union
    {
        __IO    uint32_t    TX_DAT;                                  /* 0x10    SPI Status */
        DEV_SPIn_TX_DAT_Field    TX_DAT_f;
    };
    union
    {
        __I     uint32_t    RX_DAT;                                  /* 0x14    SPI Level */
        DEV_SPIn_RX_DAT_Field    RX_DAT_f;
    };
    uint32_t    RESERVED0[2];
    union
    {
        __IO    uint32_t    PD;                                      /* 0x20    SPI Interrupt Enable */
        DEV_SPIn_PD_Field    PD_f;
    };
    union
    {
        __IO    uint32_t    IE;                                      /* 0x24    SPI Pending */
        DEV_SPIn_IE_Field    IE_f;
    };
}DEV_SPIn_RegDef_f;
/****DEV_SPIn end****/

/*******************************************************************************
 * User-defined Contents
 ******************************************************************************/



#endif
