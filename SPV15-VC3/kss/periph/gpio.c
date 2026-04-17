#include "gpio.h"

/**
 * @brief 拉高指定GPIO端口的数字输出电平。
 * @param pin: GPIO端口号，通过枚举定义gpio_pin_t选择。
 * @param event: 可触发中断的输入电平事件，通过枚举定义gpio_pin_irq_event_t选择。
 * @return 注册成功的GPIO中断控制通道号。0-3表示注册成功，对应分配的GPIO中断控制通道号。-1表示注册失败，当前没有闲置的GPIO中断控制通道可供注册。
 */
int32_t gpio_irq_attach_pin(gpio_pin_t pin, gpio_pin_irq_event_t event)
{
	register int32_t ch = 0;
	do {
		if(DEV_GPIO->INTCn_f[ch].EVENT == GPIO_IRQ_Event_None)
		{
			DEV_GPIO->INTCn[ch] = (event<<6)|pin;
			return ch;
		}
		ch = ch + 1;
	} while(ch<4);
	return -1;
}






