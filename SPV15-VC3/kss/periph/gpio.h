/*
 * gpio.h
 *
 *  Created on: May 25, 2023
 *      Author: QzThrone
 */

#ifndef PERIPH_GPIO_H_
#define PERIPH_GPIO_H_

#include "platform.h"

typedef enum
{
  /* CHECKME */
  GPIO_Pin_00_MFP_SPI0_SCK	= 1ul,
  GPIO_Pin_00_MFP_NOR0_SCK	= 2ul,
  GPIO_Pin_00_MFP_UART0_TX	= 3ul,
  GPIO_Pin_00_MFP_UART0_RX	= 4ul,
  GPIO_Pin_00_MFP_I2C0_SCL	= 5ul,
  GPIO_Pin_00_MFP_I2C0_SDA	= 6ul,
  GPIO_Pin_00_MFP_PWM1		= 8ul,
  GPIO_Pin_00_MFP_PWM0		= 9ul,
  /* CHECKME */
  GPIO_Pin_01_MFP_SPI0_NSS	= 1ul,
  GPIO_Pin_01_MFP_NOR0_NSS	= 2ul,
  GPIO_Pin_01_MFP_UART0_RX	= 3ul,
  GPIO_Pin_01_MFP_UART0_TX	= 4ul,
  GPIO_Pin_01_MFP_I2C0_SDA	= 5ul,
  GPIO_Pin_01_MFP_I2C0_SCL	= 6ul,
  GPIO_Pin_01_MFP_PWM0		= 8ul,
  GPIO_Pin_01_MFP_PWM1		= 9ul,
  /* CHECKME */
  GPIO_Pin_02_MFP_SPI0_DAT0	= 1ul,
  GPIO_Pin_02_MFP_SPI0_MOSI	= 1ul,
  GPIO_Pin_02_MFP_NOR0_DAT0 = 2ul,
  GPIO_Pin_02_MFP_NOR0_MOSI	= 2ul,
  GPIO_Pin_02_MFP_UART1_TX	= 3ul,
  GPIO_Pin_02_MFP_UART1_RX	= 4ul,
  GPIO_Pin_02_MFP_DSM_DATP	= 5ul,
  GPIO_Pin_02_MFP_PWM0		= 6ul,
  GPIO_Pin_02_MFP_PWM3		= 8ul,
  GPIO_Pin_02_MFP_PWM2		= 9ul,
  /* CHECKME */
  GPIO_Pin_03_MFP_SPI0_DAT1	= 1ul,
  GPIO_Pin_03_MFP_SPI0_MISO	= 1ul,
  GPIO_Pin_03_MFP_NOR0_DAT1 = 2ul,
  GPIO_Pin_03_MFP_NOR0_MISO	= 2ul,
  GPIO_Pin_03_MFP_UART1_RX	= 3ul,
  GPIO_Pin_03_MFP_UART1_TX	= 4ul,
  GPIO_Pin_03_MFP_DSM_DATN	= 5ul,
  GPIO_Pin_03_MFP_PWM1		= 6ul,
  GPIO_Pin_03_MFP_PWM2		= 8ul,
  GPIO_Pin_03_MFP_PWM3		= 9ul,
  /* CHECKME */
  GPIO_Pin_04_MFP_SPI0_DAT2	= 1ul,
  GPIO_Pin_04_MFP_NOR0_DAT2 = 2ul,
  GPIO_Pin_04_MFP_NOR0_WP	= 2ul,
  GPIO_Pin_04_MFP_UART0_RX	= 3ul,
  GPIO_Pin_04_MFP_UART0_TX	= 4ul,
  GPIO_Pin_04_MFP_SPI1_DAT0	= 5ul,
  GPIO_Pin_04_MFP_SPI1_MOSI	= 5ul,
  /* CHECKME */
  GPIO_Pin_05_MFP_SPI0_DAT3	= 1ul,
  GPIO_Pin_05_MFP_NOR0_DAT3 = 2ul,
  GPIO_Pin_05_MFP_NOR0_HOLD	= 2ul,
  GPIO_Pin_05_MFP_UART0_TX	= 3ul,
  GPIO_Pin_05_MFP_UART0_RX	= 4ul,
  GPIO_Pin_05_MFP_SPI1_DAT1	= 5ul,
  GPIO_Pin_05_MFP_SPI1_MISO	= 5ul,
  GPIO_Pin_05_MFP_SPI1_NSS	= 7ul,
  /* CHECKME */
  GPIO_Pin_06_MFP_SPI1_SCK	= 1ul,
  GPIO_Pin_06_MFP_UART0_RX	= 2ul,
  GPIO_Pin_06_MFP_UART0_TX	= 3ul,
  GPIO_Pin_06_MFP_I2C0_SCL	= 5ul,
  GPIO_Pin_06_MFP_I2C0_SDA	= 6ul,
  GPIO_Pin_06_MFP_PWM3		= 8ul,
  GPIO_Pin_06_MFP_PWM2		= 9ul,
  /* CHECKME */
  GPIO_Pin_07_MFP_SPI1_NSS	= 1ul,
  GPIO_Pin_07_MFP_UART0_TX	= 2ul,
  GPIO_Pin_07_MFP_UART0_RX	= 3ul,
  GPIO_Pin_07_MFP_I2C0_SDA	= 5ul,
  GPIO_Pin_07_MFP_I2C0_SCL	= 6ul,
  GPIO_Pin_07_MFP_PWM2		= 8ul,
  GPIO_Pin_07_MFP_PWM3		= 9ul,
  /* CHECKME */
  GPIO_Pin_08_MFP_SPI1_DAT0	= 1ul,
  GPIO_Pin_08_MFP_UART1_RX	= 2ul,
  GPIO_Pin_08_MFP_UART1_TX	= 3ul,
  GPIO_Pin_08_MFP_I2C0_SCL	= 5ul,
  GPIO_Pin_08_MFP_I2C0_SDA	= 6ul,
  GPIO_Pin_08_MFP_SPI1_SCK	= 7ul,
  GPIO_Pin_08_MFP_PWM3		= 8ul,
  GPIO_Pin_08_MFP_PWM2		= 9ul,
  /* CHECKME */
  GPIO_Pin_09_MFP_SPI1_DAT1	= 1ul,
  GPIO_Pin_09_MFP_SPI1_MISO	= 1ul,
  GPIO_Pin_09_MFP_UART1_TX	= 2ul,
  GPIO_Pin_09_MFP_UART1_RX	= 3ul,
  GPIO_Pin_09_MFP_I2C0_SDA	= 5ul,
  GPIO_Pin_09_MFP_I2C0_SCL	= 6ul,
  GPIO_Pin_09_MFP_PWM2		= 8ul,
  GPIO_Pin_09_MFP_PWM3		= 9ul,
  /* CHECKME */
  GPIO_Pin_10_MFP_SPI0_SCK	= 1ul,
  GPIO_Pin_10_MFP_NOR0_SCK	= 2ul,
  GPIO_Pin_10_MFP_SPI1_SCK	= 3ul,
  /* CHECKME */
  GPIO_Pin_11_MFP_SPI0_NSS	= 1ul,
  GPIO_Pin_11_MFP_NOR0_NSS	= 2ul,
  GPIO_Pin_11_MFP_SPI1_NSS	= 3ul,
  /* CHECKME */
  GPIO_Pin_12_MFP_SPI0_DAT0 = 1ul,
  GPIO_Pin_12_MFP_SPI0_MOSI	= 1ul,
  GPIO_Pin_12_MFP_NOR0_DAT0 = 2ul,
  GPIO_Pin_12_MFP_NOR0_MOSI	= 2ul,
  GPIO_Pin_12_MFP_SPI1_DAT0	= 3ul,
  GPIO_Pin_12_MFP_SPI1_MOSI	= 3ul,
  /* CHECKME */
  GPIO_Pin_13_MFP_SPI0_DAT1 = 1ul,
  GPIO_Pin_13_MFP_SPI0_MISO	= 1ul,
  GPIO_Pin_13_MFP_NOR0_DAT1 = 2ul,
  GPIO_Pin_13_MFP_NOR0_MISO	= 2ul,
  GPIO_Pin_13_MFP_SPI1_DAT1	= 3ul,
  GPIO_Pin_13_MFP_SPI1_MISO	= 3ul,
  /* CHECKME */
  GPIO_Pin_14_MFP_SPI0_DAT2 = 1ul,
  GPIO_Pin_14_MFP_NOR0_DAT2 = 2ul,
  GPIO_Pin_14_MFP_NOR0_WP	= 2ul,
  GPIO_Pin_14_MFP_SPI1_DAT2	= 3ul,
  GPIO_Pin_14_MFP_UART0_RX	= 4ul,
  GPIO_Pin_14_MFP_I2C0_SCL	= 5ul,
  GPIO_Pin_14_MFP_I2C0_SDA	= 6ul,
  GPIO_Pin_14_MFP_PWM0		= 7ul,
  GPIO_Pin_14_MFP_PWM1		= 8ul,
  GPIO_Pin_14_MFP_PWM2		= 9ul,
  /* CHECKME */
  GPIO_Pin_15_MFP_SPI0_DAT3 = 1ul,
  GPIO_Pin_15_MFP_NOR0_DAT3 = 2ul,
  GPIO_Pin_15_MFP_NOR0_HOLD	= 2ul,
  GPIO_Pin_15_MFP_SPI1_DAT3	= 3ul,
  GPIO_Pin_15_MFP_UART0_TX	= 4ul,
  GPIO_Pin_15_MFP_I2C0_SDA	= 5ul,
  GPIO_Pin_15_MFP_I2C0_SCL	= 6ul,
  GPIO_Pin_15_MFP_PWM0		= 7ul,
  GPIO_Pin_15_MFP_PWM1		= 8ul,
  GPIO_Pin_15_MFP_PWM2		= 9ul,
  /* CHECKME */
  GPIO_Pin_16_MFP_SPI1_SCK	= 1ul,
  GPIO_Pin_16_MFP_DSM_DATP  = 2ul,
  GPIO_Pin_16_MFP_DSM_DATN	= 3ul,
  GPIO_Pin_16_MFP_PWM0 		= 4ul,
  GPIO_Pin_16_MFP_PWM1		= 5ul,
  GPIO_Pin_16_MFP_PWM2  	= 6ul,
  GPIO_Pin_16_MFP_PWM3		= 7ul,
  /* CHECKME */
  GPIO_Pin_17_MFP_SPI1_NSS	= 1ul,
  GPIO_Pin_17_MFP_DSM_DATN  = 2ul,
  GPIO_Pin_17_MFP_DSM_DATP	= 3ul,
  GPIO_Pin_17_MFP_PWM0 		= 4ul,
  GPIO_Pin_17_MFP_PWM1		= 5ul,
  GPIO_Pin_17_MFP_PWM2  	= 6ul,
  GPIO_Pin_17_MFP_PWM3		= 7ul,
  /* CHECKME */
  GPIO_Pin_18_MFP_SPI1_DAT0	= 1ul,
  GPIO_Pin_18_MFP_SPI1_MOSI	= 1ul,
  GPIO_Pin_18_MFP_UART0_TX	= 3ul,
  GPIO_Pin_18_MFP_UART0_RX	= 4ul,
  GPIO_Pin_18_MFP_I2C0_SCL	= 5ul,
  GPIO_Pin_18_MFP_PWM0		= 7ul,
  /* CHECKME */
  GPIO_Pin_19_MFP_SPI1_DAT1	= 1ul,
  GPIO_Pin_19_MFP_SPI1_MISO	= 1ul,
  GPIO_Pin_19_MFP_UART0_RX	= 3ul,
  GPIO_Pin_19_MFP_UART0_TX	= 4ul,
  GPIO_Pin_19_MFP_I2C0_SDA	= 5ul,
  GPIO_Pin_19_MFP_PWM1		= 7ul,
  /* CHECKME */
  GPIO_Pin_20_MFP_SPI1_DAT2	= 1ul,
  GPIO_Pin_20_MFP_SPI1_DAT0	= 2ul,
  GPIO_Pin_20_MFP_UART1_TX	= 3ul,
  GPIO_Pin_20_MFP_UART1_RX	= 4ul,
  GPIO_Pin_20_MFP_DSM_DATP	= 5ul,
  GPIO_Pin_20_MFP_PWM2		= 7ul,
  /* CHECKME */
  GPIO_Pin_21_MFP_SPI1_DAT3	= 1ul,
  GPIO_Pin_21_MFP_SPI1_DAT1	= 2ul,
  GPIO_Pin_21_MFP_UART1_RX	= 3ul,
  GPIO_Pin_21_MFP_UART1_TX	= 4ul,
  GPIO_Pin_21_MFP_DSM_DATN	= 5ul,
  GPIO_Pin_21_MFP_PWM3		= 7ul,
  /* CHECKME */
  GPIO_Pin_22_MFP_UART0_TX	= 3ul,
  GPIO_Pin_22_MFP_UART0_RX	= 4ul,
  GPIO_Pin_22_MFP_I2C0_SCL	= 5ul,
  GPIO_Pin_22_MFP_I2C0_SDA	= 6ul,
  GPIO_Pin_22_MFP_PWM2		= 7ul,
  /* CHECKME */
  GPIO_Pin_23_MFP_UART0_RX	= 3ul,
  GPIO_Pin_23_MFP_UART0_TX	= 4ul,
  GPIO_Pin_23_MFP_I2C0_SDA	= 5ul,
  GPIO_Pin_23_MFP_I2C0_SCL	= 6ul,
  GPIO_Pin_23_MFP_PWM3		= 7ul,
  /* CHECKME */
  GPIO_Pin_24_MFP_DSM_DATP	= 2ul,
  GPIO_Pin_24_MFP_DSM_DATN	= 3ul,
  GPIO_Pin_24_MFP_PWM0		= 4ul,
  GPIO_Pin_24_MFP_PWM1		= 5ul,
  GPIO_Pin_24_MFP_PWM2		= 6ul,
  GPIO_Pin_24_MFP_PWM3		= 7ul,
  /* CHECKME */
  GPIO_Pin_25_MFP_DSM_DATN	= 2ul,
  GPIO_Pin_25_MFP_DSM_DATP	= 3ul,
  GPIO_Pin_25_MFP_PWM0		= 4ul,
  GPIO_Pin_25_MFP_PWM1		= 5ul,
  GPIO_Pin_25_MFP_PWM2		= 6ul,
  GPIO_Pin_25_MFP_PWM3		= 7ul
} gpio_mfp_t;


typedef enum
{
  GPIO_Pin_00			= 0ul,
  GPIO_Pin_01			= 1ul,
  GPIO_Pin_02			= 2ul,
  GPIO_Pin_03			= 3ul,
  GPIO_Pin_04			= 4ul,
  GPIO_Pin_05			= 5ul,
  GPIO_Pin_06			= 6ul,
  GPIO_Pin_07			= 7ul,
  GPIO_Pin_08			= 8ul,
  GPIO_Pin_09			= 9ul,
  GPIO_Pin_10			= 10ul,
  GPIO_Pin_11			= 11ul,
  GPIO_Pin_12			= 12ul,
  GPIO_Pin_13			= 13ul,
  GPIO_Pin_14			= 14ul,
  GPIO_Pin_15			= 15ul,
  GPIO_Pin_16			= 16ul,
  GPIO_Pin_17			= 17ul,
  GPIO_Pin_18			= 18ul,
  GPIO_Pin_19			= 19ul,
  GPIO_Pin_20			= 20ul,
  GPIO_Pin_21			= 21ul,
  GPIO_Pin_22			= 22ul,
  GPIO_Pin_23			= 23ul,
  GPIO_Pin_24			= 24ul,
  GPIO_Pin_25			= 25ul,
  GPIO_Pin_None			= 31ul
} gpio_pin_t;

typedef enum
{
  GPIO_Mode_Floating			= 0ul,
  GPIO_Mode_Input_Floating		= (2ul<<4),
  GPIO_Mode_Input_PU_300Kohm	= (2ul<<4)|(1ul<<6),
  GPIO_Mode_Input_PU_10Kohm		= (2ul<<4)|(1ul<<6)|(1ul<<12),
  GPIO_Mode_Input_PD_100Kohm	= (2ul<<4)|(2ul<<6),
  GPIO_Mode_Input_PD_10Kohm		= (2ul<<4)|(2ul<<6)|(1ul<<12),
  GPIO_Mode_Output_DS_8mA		= (1ul<<4)|(0ul<<12),
  GPIO_Mode_Output_DS_20mA		= (1ul<<4)|(1ul<<12)
} gpio_mode_t;

typedef enum
{
  GPIO_IRQ_Event_None 			= 0ul,
  GPIO_IRQ_Event_Rising_Edge 	= 1ul,
  GPIO_IRQ_Event_Falling_Edge 	= 2ul,
  GPIO_IRQ_Event_Both_Edges 	= 3ul,
  GPIO_IRQ_Event_High_Level 	= 4ul,
  GPIO_IRQ_Event_Low_Level 		= 5ul
} gpio_pin_irq_event_t;

/**
 * @brief 对指定的GPIO端口进行常规数字IO功能(数字输入/数字输出)的初始化。
 * @param pin: 			GPIO端口号，通过枚举定义gpio_pin_t选择。
 * @param mode: 		GPIO配置信息，通过枚举定义gpio_mode_t选择。
 * @return 无
 */
__STATIC_FORCEINLINE void gpio_init_pin(gpio_pin_t pin, gpio_mode_t mode)
{
	DEV_GPIO->CTL[pin] = mode;
}

/**
 * @brief 将指定的GPIO端口功能重置为浮空、无上/下拉状态。
 * @param pin: GPIO端口号，通过枚举定义gpio_pin_t选择。
 * @return 无
 */
__STATIC_FORCEINLINE void gpio_deinit_pin(gpio_pin_t pin)
{
	DEV_GPIO->CTL[pin] = GPIO_Mode_Floating;
}

/**
 * @brief 读取指定GPIO端口的数字输入电平。
 * @param pin: GPIO端口号，通过枚举定义gpio_pin_t选择。
 * @return 该端口的当前数字输入电平值。
 */
__STATIC_FORCEINLINE int32_t gpio_read_pin_input(gpio_pin_t pin)
{
	register int32_t rd;
	if (__builtin_constant_p(pin))
	{
		__asm__ volatile("bexti %0, %1, %2"
						: "=r"(rd)
						: "r"(DEV_GPIO->IN0), "i"(31 & pin)
					 	);
	}
	else
	{
		__asm__ volatile("bext %0, %1, %2"
						: "=r"(rd)
						: "r"(DEV_GPIO->IN0), "r"(pin)
						);
	}
	return rd;
}

/**
 * @brief 拉高指定GPIO端口的数字输出电平。
 * @param pin: GPIO端口号，通过枚举定义gpio_pin_t选择。
 * @return 无
 */
__STATIC_FORCEINLINE void gpio_set_pin_output(gpio_pin_t pin)
{
	__asm__ volatile("bseti %0, %1, %2"
					: "=r"(DEV_GPIO->CTL[pin])
					: "r"(DEV_GPIO->CTL[pin]), "i"(9)
					);
}

/**
 * @brief 拉低指定GPIO端口的数字输出电平。
 * @param pin: GPIO端口号，通过枚举定义gpio_pin_t选择。
 * @return 无
 */
__STATIC_FORCEINLINE void gpio_reset_pin_output(gpio_pin_t pin)
{
	__asm__ volatile("bclri %0, %1, %2"
					: "=r"(DEV_GPIO->CTL[pin])
					: "r"(DEV_GPIO->CTL[pin]), "i"(9)
					);
}

/**
 * @brief 翻转指定GPIO端口的数字输出电平。
 * @param pin: GPIO端口号，通过枚举定义gpio_pin_t选择。
 * @return 无
 */
__STATIC_FORCEINLINE void gpio_toggle_pin_output(gpio_pin_t pin)
{
	__asm__ volatile("binvi %0, %1, %2"
					: "=r"(DEV_GPIO->CTL[pin])
					: "r"(DEV_GPIO->CTL[pin]), "i"(9)
					);
}

/**
 * @brief 对GPIO端口输出寄存器进行整体写入。
 * @param val: 待输出电平，逐位对应于GPIO00-28。
 * @return 无
 */
__STATIC_FORCEINLINE void gpio_write_port_output(uint32_t val)
{
	DEV_GPIO->OUT0 = val;
}

/**
 * @brief 读取GPIO输入寄存器当前值。
 * @param 无
 * @return GPIO输入寄存器当前值。
 */
__STATIC_FORCEINLINE uint32_t gpio_read_port_input(void)
{
	return DEV_GPIO->IN0;
}

/**
 * @brief 读取GPIO输出寄存器当前值。
 * @param 无
 * @return GPIO输入寄存器当前值。
 */
__STATIC_FORCEINLINE uint32_t gpio_read_port_output(void)
{
	return DEV_GPIO->OUT0;
}

/**
 * @brief 使能指定GPIO中断控制通道。
 * @param channel: 待使能的GPIO中断控制通道号(0-3)。
 * @return 无
 */
__STATIC_FORCEINLINE void gpio_irq_enable(int32_t channel)
{
	if (__builtin_constant_p(channel))
	{
		__asm__ volatile("bseti %0, %1, %2"
						: "=r"(DEV_GPIO->INTE0)
						: "r"(DEV_GPIO->INTE0), "i"(3 & channel)
					 	);
	}
	else
	{
		__asm__ volatile("bset %0, %1, %2"
						: "=r"(DEV_GPIO->INTE0)
						: "r"(DEV_GPIO->INTE0), "r"(channel)
						);
	}
	DEV_CMU->CLKEN0_f.EINT = 1;
}

/**
 * @brief 失能指定GPIO中断控制通道。
 * @param channel: 待失能的GPIO中断控制通道号(0-3)。
 * @return 无
 */
__STATIC_FORCEINLINE void gpio_irq_disable(int32_t channel)
{
	if (__builtin_constant_p(channel))
	{
		__asm__ volatile("bclri %0, %1, %2"
						: "=r"(DEV_GPIO->INTE0)
						: "r"(DEV_GPIO->INTE0), "i"(3 & channel)
					 	);
	}
	else
	{
		__asm__ volatile("bclr %0, %1, %2"
						: "=r"(DEV_GPIO->INTE0)
						: "r"(DEV_GPIO->INTE0), "r"(channel)
						);
	}
	if(DEV_GPIO->INTE0 == 0)
	{
		DEV_CMU->CLKEN0_f.EINT = 0;
	}
}

/**
 * @brief 查询指定GPIO中断控制通道的中断状态(Pending)。
 * @param channel: GPIO中断控制通道号(0-3)。
 * @return 中断状态。0: 该通道无待响应中断。1: 该通道中断待响应。
 */
__STATIC_FORCEINLINE int32_t gpio_irq_get_flag(int32_t channel)
{
	register int32_t rd;
	if (__builtin_constant_p(channel))
	{
		__asm__ volatile("bexti %0, %1, %2"
						: "=r"(rd)
						: "r"(DEV_GPIO->PD), "i"(3 & channel)
					 	);
	}
	else
	{
		__asm__ volatile("bext %0, %1, %2"
						: "=r"(rd)
						: "r"(DEV_GPIO->PD), "r"(channel)
						);
	}
	return rd;
}

/**
 * @brief 清除指定GPIO中断控制通道的中断状态(Pending)。
 * @param channel: GPIO中断控制通道号(0-3)。
 * @return 无
 */
__STATIC_FORCEINLINE void gpio_irq_clear_flag(int32_t channel)
{
	DEV_GPIO->PD = (1ul<<channel);
}

/**
 * @brief 重置指定GPIO中断控制通道的配置。
 * @param channel: 希望重置的GPIO中断控制通道号(0-3)。
 * @return 无
 */
__STATIC_FORCEINLINE void gpio_irq_detach_pin(int32_t channel)
{
	DEV_GPIO->INTCn[channel] = 0x0;
}

int32_t gpio_irq_attach_pin(gpio_pin_t pin, gpio_pin_irq_event_t event);

/**
 * @brief 配置指定GPIO端口的MFP功能。
 * @return 无
 */
__STATIC_FORCEINLINE void gpio_set_mfp(gpio_pin_t pin, uint32_t mfp)
{
	DEV_GPIO->CTL_f[pin].MFP = mfp;
}

#endif /* PERIPH_GPIO_H_ */
