/*
 * @Description: 
 * @Version: 1.0
 * @Author: leo@purichip.com
 * @Date: 2026-03-03 23:43:06
 * @LastEditors: leo@purichip.com
 * @LastEditTime: 2026-03-03 23:47:33
 */

#include "stdint.h"

/*PL lib*/
#include  "kss.h"
#include  "msg.h"
#include  "dsm_api.h"

#include "log.h"
#define LOG_TAG_CONST       NORM
#define LOG_TAG             "[UART SLAVE]"
#include "app_config.h"

#include "Uart_Slave.h"

 void Uart_Slave_Init(void (*recv_cb)(uint8_t))
 {

    //use uart0 for voice chip
    uart_set_tx_pin(UART0_TX_PIN,UART0_TX_MFP);
	uart_set_rx_pin(UART0_RX_PIN,UART0_RX_MFP); 
    uart_init(VC_UART_NUMBER,VC_UART_BAUDRATE,recv_cb); 

 }
