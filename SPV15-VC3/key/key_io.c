#include "key_io.h"
#include "gpio.h"

#if KEY_IO_EN

//IO按键引脚列表
static const uint8_t iokey_pins[] =
{
	GPIO_Pin_24,	//1
	GPIO_Pin_25,	//2
	GPIO_Pin_14,	//3
	GPIO_Pin_22,	//4
	GPIO_Pin_18,	//5
	GPIO_Pin_05,	//6
	GPIO_Pin_16,	//7
	GPIO_Pin_09,	//8
	GPIO_Pin_17,	//9
	GPIO_Pin_15,	//10
	GPIO_Pin_26,	//push
};

//IO按键引脚和键值映射表
static const uint8_t pins2bitmap[] =
{
	Key_val_0,
	Key_val_1,
	Key_val_2,
	Key_val_3,
	Key_val_4,
	Key_val_5,
	Key_val_6,
	Key_val_7,
	Key_val_8,
	Key_val_9,
	Key_val_10
};

/*----------------------------------------------------------------------------*/
/**@brief   io按键初始化
   @param   void
   @param   void
   @return  void
   @note    void io_key_init(void)
*/
/*----------------------------------------------------------------------------*/
static int32_t io_key_init(void)
{
	for(uint32_t i=0;i<(sizeof(iokey_pins)/sizeof(iokey_pins[0]));i++)
	{
		gpio_init_pin(iokey_pins[i], GPIO_Mode_Input_PU_300Kohm);
	}
	return 0;
}

/*----------------------------------------------------------------------------*/
/**@brief   获取IO按键电平值
   @param   void
   @param   void
   @return  key_num:io按键号
   @note    uint8_t get_iokey_value(void)
*/
/*----------------------------------------------------------------------------*/
static void iokey_scan(uint32_t *bitmap_buf)
{
	for(uint32_t i=0;i<(sizeof(iokey_pins)/sizeof(iokey_pins[0]));i++)
	{
		uint32_t bmp_idx = pins2bitmap[i] / 32;
		uint32_t bit_idx = pins2bitmap[i] % 32;
		if(gpio_read_pin_input(iokey_pins[i]))
		{
			bitmap_buf[bmp_idx] &= ~(1u << bit_idx);
		}
		else
		{
			bitmap_buf[bmp_idx] |= (1u << bit_idx);
		}
	}
}

const key_interface_t key_io_info = {
    .key_type = Key_Type_IO,
    .key_init = io_key_init,
    .key_scan = iokey_scan,
};

#endif/*KEY_IO_EN*/
