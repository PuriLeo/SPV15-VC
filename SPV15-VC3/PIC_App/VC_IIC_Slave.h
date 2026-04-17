/*
 * @Description: 
 * @Version: 1.0
 * @Author: leo@purichip.com
 * @Date: 2026-02-06 04:48:58
 * @LastEditors: leo@purichip.com
 * @LastEditTime: 2026-03-06 23:19:32
 */

 #ifndef  __VC_IIC_SLAVE_H
 #define  __VC_IIC_SLAVE_H

#include  "VC_Comm.h"

 //voice chip IIC register define
typedef enum
{
    VC_REG_ID      = 0x01,
    VC_REG_PLAY    = 0x02,
    VC_REG_VOL     = 0x03,
    VC_REG_STOP    = 0x04,
    VC_REG_LOOP    = 0x05,
    VC_REG_STATUS  = 0x06,   //read only register  0 idle   1 playing

}vc_reg_t;


#define VC_SLAVE_ADDR  0x56


int VC_IIC_Slave_Init(void);
void PraseIICData(void);

extern const vc_interface_t vc_iic_slave_interface;


 #endif // __VC_IIC_SLAVE_H
