/*
 * uart.h
 *
 *  Created on: 2023年5月29日
 *      Author: mglsq
 */

#ifndef __UART_H__
#define __UART_H__

#include "kss.h"

__STATIC_FORCEINLINE void uart_set_tx_pin(gpio_pin_t gpio_pin,uint32_t mfp)
{
	DEV_GPIO->CTL[gpio_pin] = mfp;
}

__STATIC_FORCEINLINE void uart_set_rx_pin(gpio_pin_t gpio_pin,uint32_t mfp)
{
	DEV_GPIO->CTL[gpio_pin] = mfp | DEV_GPIO_CTL_PU_ENABLE;
}

void uart_init(uint32_t chx,uint32_t baud,void (*recv_cb)(uint8_t));
void uart_deinit(uint32_t chx);
void uart_write(uint32_t chx,uint8_t *buf,uint32_t len);
uint32_t uart_read(uint32_t chx,uint8_t *buf,uint32_t len,uint32_t timeout);

#endif /* __UART_H__ */
