/*
 * @Description: 
 * @Version: 1.0
 * @Author: leo@purichip.com
 * @Date: 2026-02-06 04:26:53
 * @LastEditors: leo@purichip.com
 * @LastEditTime: 2026-02-06 19:00:52
 */
/*
 * io_def.h
 *
 *  Created on: 2022年12月5日
 *      Author: mglsq
 */

#ifndef COMMON_BOARD_H_
#define COMMON_BOARD_H_

#include "gpio.h"

/*	引脚初始化配置使能。
*	当对应宏为1的时候，初始化对应的外设时，指定的引脚会一并初始化。
*	当对应宏为0的时候，外设引脚由用户手动初始化，满足灵活性要求。
*/
#define	__USE_UART0_PIN_CFG			(0)
#define	__USE_UART1_PIN_CFG			(0)
#define	__USE_SPI0_PIN_CFG			(0)
#define	__USE_SPI1_PIN_CFG			(0)
#define	__USE_IIC_PIN_CFG			(0)

//UART0 PIN CFG
#if __USE_UART0_PIN_CFG > 0
#define	UART0_TX_PIN		(GPIO_Pin_06)
#define	UART0_TX_MFP		(3)

#define	UART0_RX_PIN		(GPIO_Pin_07)
#define	UART0_RX_MFP		(3)
#endif

//UART1 PIN CFG
#if __USE_UART1_PIN_CFG > 0
#define	UART1_TX_PIN		(GPIO_Pin_08)
#define	UART1_TX_MFP		(3)

#define	UART1_RX_PIN		(GPIO_Pin_09)
#define	UART1_RX_MFP		(3)
#endif

//SPI0 PIN CFG
#if __USE_SPI0_PIN_CFG > 0
#define	SPI0_SCK_PIN		(GPIO_Pin_00)
#define	SPI0_SCK_MFP		(1)

#define	SPI0_NSS_PIN		(GPIO_Pin_01)
#define	SPI0_NSS_MFP		(1)

#define	SPI0_MOSI_PIN		(GPIO_Pin_02)
#define	SPI0_MOSI_MFP		(1)

#define	SPI0_MISO_PIN		(GPIO_Pin_03)
#define	SPI0_MISO_MFP		(1)
#endif

//SPI1 PIN CFG
#if __USE_SPI1_PIN_CFG > 0
#define	SPI1_SCK_PIN		(GPIO_Pin_16)
#define	SPI1_SCK_MFP		(1)

#define	SPI1_NSS_PIN		(GPIO_Pin_17)
#define	SPI1_NSS_MFP		(1)

#define	SPI1_MOSI_PIN		(GPIO_Pin_18)
#define	SPI1_MOSI_MFP		(1)

#define	SPI1_MISO_PIN		(GPIO_Pin_19)
#define	SPI1_MISO_MFP		(1)
#endif

//IIC PIN CFG
#if __USE_IIC_PIN_CFG
#define	IIC_SDA_PIN			(GPIO_Pin_15)
#define	IIC_SDA_MFP			(5)

#define	IIC_SCL_PIN			(GPIO_Pin_14)
#define	IIC_SCL_MFP			(5)

//IIC GPIO inner pull-up enable
#define	IIC_PIN_PU_EN		(0)
#endif

//LED PIN CFG
#define	LED_PIN				(GPIO_Pin_09)

#endif /* COMMON_BOARD_H_ */
