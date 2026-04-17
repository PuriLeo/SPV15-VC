#ifndef __DEV_UARTN_FIELD_H__
#define __DEV_UARTN_FIELD_H__

#include <typedef.h>
/*******************************************************************************
 * Auto-generated Content
 ******************************************************************************/


/***********************************CFG***********************************/
typedef struct{
         uint32_t RESERVED0           : 2;
    __IO uint32_t STOP_BIT            : 1;
    __IO uint32_t LOOPBACK_EN         : 1;
    __IO uint32_t PARITY_EN           : 1;
         uint32_t RESERVED1           : 1;
    __IO uint32_t PARITY_SEL          : 2;
    __IO uint32_t TX_FIFO_THR         : 3;
         uint32_t RESERVED2           : 1;
    __IO uint32_t RX_FIFO_THR         : 3;
         uint32_t RESERVED3           : 5;
    __IO uint32_t TO_DIV              : 6;
         uint32_t RESERVED4           : 6;
}DEV_UARTn_CFG_Field;
/****DEV_UARTnCFG end****/

/***********************************DIV***********************************/
typedef struct{
    __IO uint32_t TX_DIV              : 16;
    __IO uint32_t RX_DIV              : 16;
}DEV_UARTn_DIV_Field;
/****DEV_UARTnDIV end****/

/***********************************CTL***********************************/
typedef struct{
    __IO uint32_t TX_EN               : 1;
    __IO uint32_t RX_EN               : 1;
    __IO uint32_t TX_DMA_EN           : 1;
    __IO uint32_t RX_DMA_EN           : 1;
    __IO uint32_t TX_FIFO_RST         : 1;
    __IO uint32_t RX_FIFO_RST         : 1;
    __IO uint32_t ABD                 : 1;
    __IO uint32_t OD                  : 1;
    __IO uint32_t DEB_EN              : 1;
         uint32_t RESERVED0           : 23;
}DEV_UARTn_CTL_Field;
/****DEV_UARTnCTL end****/

/***********************************IE***********************************/
typedef struct{
    __IO uint32_t TX_FIFO_THR         : 1;
    __IO uint32_t RX_FIFO_THR         : 1;
    __IO uint32_t TX_FIFO_OF          : 1;
    __IO uint32_t RX_FIFO_OF          : 1;
    __IO uint32_t RX_FIFO_UF          : 1;
    __IO uint32_t FRAME_ERR           : 1;
    __IO uint32_t PARITY_ERR          : 1;
    __IO uint32_t TIME_OUT            : 1;
    __IO uint32_t DET_END             : 1;
    __IO uint32_t TX_END              : 1;
         uint32_t RESERVED0           : 22;
}DEV_UARTn_IE_Field;
/****DEV_UARTnIE end****/

/***********************************PD***********************************/
typedef struct{
    __IO uint32_t TX_FIFO_THR         : 1;
    __IO uint32_t RX_FIFO_THR         : 1;
    __IO uint32_t TX_FIFO_OF          : 1;
    __IO uint32_t RX_FIFO_OF          : 1;
    __IO uint32_t RX_FIFO_UF          : 1;
    __IO uint32_t FRAME_ERR           : 1;
    __IO uint32_t PARITY_ERR          : 1;
    __IO uint32_t TIME_OUT            : 1;
    __IO uint32_t DET_END             : 1;
    __IO uint32_t TX_END              : 1;
         uint32_t RESERVED0           : 22;
}DEV_UARTn_PD_Field;
/****DEV_UARTnPD end****/

/***********************************STA***********************************/
typedef struct{
    __I  uint32_t TX_FIFO_WLVL        : 4;
         uint32_t RESERVED0           : 1;
    __I  uint32_t TX_FIFO_EMPTY       : 1;
    __I  uint32_t TX_FIFO_FULL        : 1;
    __I  uint32_t TX_BUSY             : 1;
    __I  uint32_t RX_FIFO_RLVL        : 4;
         uint32_t RESERVED1           : 1;
    __I  uint32_t RX_FIFO_EMPTY       : 1;
    __I  uint32_t RX_FIFO_FULL        : 1;
    __I  uint32_t RX_BUSY             : 1;
         uint32_t RESERVED2           : 16;
}DEV_UARTn_STA_Field;
/****DEV_UARTnSTA end****/

/***********************************RX_CNT***********************************/
typedef struct{
    __I  uint32_t RX_CNT              : 16;
         uint32_t RESERVED0           : 16;
}DEV_UARTn_RX_CNT_Field;
/****DEV_UARTnRX_CNT end****/

/***********************************TX_DAT***********************************/
typedef struct{
    __O  uint32_t TX_DAT              : 8;
         uint32_t RESERVED0           : 24;
}DEV_UARTn_TX_DAT_Field;
/****DEV_UARTnTX_DAT end****/

/***********************************RX_DAT***********************************/
typedef struct{
    __O  uint32_t RX_DAT              : 8;
         uint32_t RESERVED0           : 24;
}DEV_UARTn_RX_DAT_Field;
/****DEV_UARTnRX_DAT end****/

/***********************************DEV_UARTn register***********************************/
typedef struct{
    union
    {
        __IO    uint32_t    CFG;                                     /* 0x0    UART Configure */
        DEV_UARTn_CFG_Field    CFG_f;
    };
    union
    {
        __IO    uint32_t    DIV;                                     /* 0x4    UART Divide */
        DEV_UARTn_DIV_Field    DIV_f;
    };
    uint32_t    RESERVED0;
    union
    {
        __IO    uint32_t    CTL;                                     /* 0xc    UART Control */
        DEV_UARTn_CTL_Field    CTL_f;
    };
    union
    {
        __IO    uint32_t    IE;                                      /* 0x10    UART Interrupt Enable */
        DEV_UARTn_IE_Field    IE_f;
    };
    union
    {
        __IO    uint32_t    PD;                                      /* 0x14    UART Interrupt Pending */
        DEV_UARTn_PD_Field    PD_f;
    };
    union
    {
        __I     uint32_t    STA;                                     /* 0x18    UART Status */
        DEV_UARTn_STA_Field    STA_f;
    };
    union
    {
        __I     uint32_t    RX_CNT;                                  /* 0x1c    UART Rx Counter
(used for Auto Baud Rate Detect) */
        DEV_UARTn_RX_CNT_Field    RX_CNT_f;
    };
    union
    {
        __IO    uint32_t    TX_DAT;                                  /* 0x20    UART Tx Data(FIFO) */
        DEV_UARTn_TX_DAT_Field    TX_DAT_f;
    };
    union
    {
        __IO    uint32_t    RX_DAT;                                  /* 0x24    UART Rx Data(FIFO) */
        DEV_UARTn_RX_DAT_Field    RX_DAT_f;
    };
}DEV_UARTn_RegDef_f;
/****DEV_UARTn end****/

/*******************************************************************************
 * User-defined Contents
 ******************************************************************************/



#endif
