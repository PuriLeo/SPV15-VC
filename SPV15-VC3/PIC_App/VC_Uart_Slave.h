/*
 * @Description: 
 * @Version: 1.0
 * @Author: leo@purichip.com
 * @Date: 2026-02-06 18:12:53
 * @LastEditors: leo@purichip.com
 * @LastEditTime: 2026-02-06 20:02:26
 */
#ifndef __VC_UART_SLAVE_H__
#define __VC_UART_SLAVE_H__

#include "stdint.h"

typedef struct  {

    uint8_t buf[256];   //recive buffer
    uint8_t pIn;      //point to input position
    uint8_t pOut;      //point to output position

} uart_rec_t ;



#define  SOFA         0x55
#define  SOFB         0xAA


extern const vc_interface_t vc_uart_slave_interface;


#endif /* __VC_UART_SLAVE_H__ */
