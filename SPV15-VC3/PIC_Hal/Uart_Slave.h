/*
 * @Description: 
 * @Version: 1.0
 * @Author: leo@purichip.com
 * @Date: 2026-03-03 23:43:30
 * @LastEditors: leo@purichip.com
 * @LastEditTime: 2026-03-03 23:50:57
 */

 #ifndef __UART_SLAVE_H__
 #define __UART_SLAVE_H__


#define VC_UART_NUMBER        0      //Voice uart number
#define VC_UART_BAUDRATE      9600   //Voice uart baudrate

#if ( VC_UART_NUMBER == 0 )
#define	UART0_TX_PIN		(GPIO_Pin_00)
#define	UART0_TX_MFP		(3)
#define	UART0_RX_PIN		(GPIO_Pin_01)
#define	UART0_RX_MFP		(3)
#endif


 void Uart_Slave_Init(void (*recv_cb)(uint8_t));








 #endif /* __UART_SLAVE_H__ */
