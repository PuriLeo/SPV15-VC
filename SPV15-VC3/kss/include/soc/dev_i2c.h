#ifndef __DEV_I2C_H__
#define __DEV_I2C_H__

#include <typedef.h>
/*******************************************************************************
 * Auto-generated Content
 ******************************************************************************/


/***********************************I2C_CFG***********************************/
#define DEV_I2C_CFG_TOUT_CNT_MASK                               (0xffUL<<24)
#define DEV_I2C_CFG_TOUT_EN_DISABLE                             (0x0UL<<23)
#define DEV_I2C_CFG_TOUT_EN_ENABLE                              (0x1UL<<23)
#define DEV_I2C_CFG_TOUT_EN_MASK                                (0x1UL<<23)
#define DEV_I2C_CFG_I2C_EN_DISABLE                              (0x0UL<<16)
#define DEV_I2C_CFG_I2C_EN_ENABLE                               (0x1UL<<16)
#define DEV_I2C_CFG_I2C_EN_MASK                                 (0x1UL<<16)
#define DEV_I2C_CFG_DIV_COE(clock,baud_rate)                    ((((clock)/2/(baud_rate)))<<8)
#define DEV_I2C_CFG_DIV_COE_MASK                                (0xffUL<<8)
#define DEV_I2C_CFG_SLV_ADDR_MASK                               (0x7fUL<<1)
#define DEV_I2C_CFG_MODE_MASTER                                 (0x0UL<<0)
#define DEV_I2C_CFG_MODE_SLAVE                                  (0x1UL<<0)
#define DEV_I2C_CFG_MODE_MASK                                   (0x1UL<<0)
/****I2C_CFG end****/


/***********************************I2C_CTL***********************************/
#define DEV_I2C_CTL_CMD_RELEASEBUS                              (0x0UL<<12)
#define DEV_I2C_CTL_CMD_STARTCMD                                (0x1UL<<12)
#define DEV_I2C_CTL_CMD_STOPCMD                                 (0x2UL<<12)
#define DEV_I2C_CTL_CMD_RESTARTCMD                              (0x3UL<<12)
#define DEV_I2C_CTL_CMD_MASK                                    (0x3UL<<12)
#define DEV_I2C_CTL_TX_ACK_ACK                                  (0x0UL<<8)
#define DEV_I2C_CTL_TX_ACK_NACK                                 (0x1UL<<8)
#define DEV_I2C_CTL_TX_ACK_MASK                                 (0x1UL<<8)
#define DEV_I2C_CTL_TX_DAT_MASK                                 (0xffUL<<0)
/****I2C_CTL end****/


/***********************************I2C_IE***********************************/
#define DEV_I2C_IE_TIMEOUT_END                                  (0x1UL<<5)
#define DEV_I2C_IE_BUS_ERR                                      (0x1UL<<4)
#define DEV_I2C_IE_START_END                                    (0x1UL<<3)
#define DEV_I2C_IE_NACK_DET                                     (0x1UL<<2)
#define DEV_I2C_IE_BYTE_END                                     (0x1UL<<1)
#define DEV_I2C_IE_STOP_DET                                     (0x1UL<<0)
/****I2C_IE end****/


/***********************************I2C_PD***********************************/
#define DEV_I2C_PD_TIMEOUT_END                                  (0x1UL<<5)
#define DEV_I2C_PD_BUS_ERR                                      (0x1UL<<4)
#define DEV_I2C_PD_START_END                                    (0x1UL<<3)
#define DEV_I2C_PD_NACK_DET                                     (0x1UL<<2)
#define DEV_I2C_PD_BYTE_END                                     (0x1UL<<1)
#define DEV_I2C_PD_STOP_DET                                     (0x1UL<<0)
/****I2C_PD end****/


/***********************************I2C_STA***********************************/
#define DEV_I2C_STA_I2C_FSM_IDLE                                (0x0UL<<8)
#define DEV_I2C_STA_I2C_FSM_START                               (0x1UL<<8)
#define DEV_I2C_STA_I2C_FSM_TXADDRESS                           (0x2UL<<8)
#define DEV_I2C_STA_I2C_FSM_RXADDRESS                           (0x3UL<<8)
#define DEV_I2C_STA_I2C_FSM_TXDATA                              (0x4UL<<8)
#define DEV_I2C_STA_I2C_FSM_RXDATA                              (0x5UL<<8)
#define DEV_I2C_STA_I2C_FSM_HOLDON                              (0x6UL<<8)
#define DEV_I2C_STA_I2C_FSM_RESTART                             (0x7UL<<8)
#define DEV_I2C_STA_I2C_FSM_STOP                                (0x8UL<<8)
#define DEV_I2C_STA_I2C_FSM_MASK                                (0xfUL<<8)
#define DEV_I2C_STA_RX_BUF_FULL_EMPTY                           (0x0UL<<5)
#define DEV_I2C_STA_RX_BUF_FULL_FULL                            (0x1UL<<5)
#define DEV_I2C_STA_RX_BUF_FULL_MASK                            (0x1UL<<5)
#define DEV_I2C_STA_TX_BUF_FULL_EMPTY                           (0x0UL<<4)
#define DEV_I2C_STA_TX_BUF_FULL_FULL                            (0x1UL<<4)
#define DEV_I2C_STA_TX_BUF_FULL_MASK                            (0x1UL<<4)
#define DEV_I2C_STA_ADDR_VALID                                  (0x1UL<<3)
#define DEV_I2C_STA_RW_FLAG_MWR_SRD                             (0x0UL<<2)
#define DEV_I2C_STA_RW_FLAG_SWR_MRD                             (0x1UL<<2)
#define DEV_I2C_STA_RW_FLAG_MASK                                (0x1UL<<2)
#define DEV_I2C_STA_RX_ACK_ACK                                  (0x0UL<<1)
#define DEV_I2C_STA_RX_ACK_NACK                                 (0x1UL<<1)
#define DEV_I2C_STA_RX_ACK_MASK                                 (0x1UL<<1)
#define DEV_I2C_STA_BUSY_IDLE                                   (0x0UL<<0)
#define DEV_I2C_STA_BUSY_BUSY                                   (0x1UL<<0)
#define DEV_I2C_STA_BUSY_MASK                                   (0x1UL<<0)
/****I2C_STA end****/


/***********************************I2C_RX_DAT***********************************/
#define DEV_I2C_RX_DAT_MASK                                     (0xffUL<<0)
/****I2C_RX_DAT end****/


/***********************************DEV_I2C register***********************************/
typedef struct{
    __IO    uint32_t    CFG;                                     /* 0x0    I2C Configure */
    __IO    uint32_t    CTL;                                     /* 0x4    I2C Control */
    __IO    uint32_t    IE;                                      /* 0x8    I2C Interrupt Enable */
    __IO    uint32_t    PD;                                      /* 0xc    I2C Interrupt Pending */
    __I     uint32_t    STA;                                     /* 0x10    I2C Status */
    __I     uint32_t    RX_DAT;                                  /* 0x14    I2C Rx Data(FIFO) */
}DEV_I2C_RegDef;
/****DEV_I2C end****/

/*******************************************************************************
 * User-defined Contents
 ******************************************************************************/



#endif
