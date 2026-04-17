#include "key_matrix.h"
#include "gpio.h"
#include "delay.h"

#if KEY_MATRIX_EN

//矩阵按键引脚列表
static const uint8_t key_matrix_seg_pins[] =
{
	GPIO_Pin_02,	//SEG0
	GPIO_Pin_03,	//SEG1
	GPIO_Pin_04,	//SEG2
	GPIO_Pin_05,	//SEG2
};

static const uint8_t key_matrix_com_pins[] =
{
	GPIO_Pin_06,	//COM0
	GPIO_Pin_07,	//COM1
	GPIO_Pin_08,	//COM2
	GPIO_Pin_09,	//COM3
};

//矩阵按键键值映射表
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
	Key_val_10,
	Key_val_11,
	Key_val_12,
	Key_val_13,
	Key_val_14,
	Key_val_15,
};

#define	KEY_MATRIX_SEG_NUM		(sizeof(key_matrix_seg_pins)/sizeof(key_matrix_seg_pins[0]))
#define	KEY_MATRIX_COM_NUM		(sizeof(key_matrix_com_pins)/sizeof(key_matrix_com_pins[0]))

#define	KEY_MATRIX_NUM	(KEY_MATRIX_SEG_NUM * KEY_MATRIX_COM_NUM)

static uint32_t key_level_buf[(KEY_MATRIX_NUM + 31)/32] = {0};	//按键电平缓存

/*----------------------------------------------------------------------------*/
/**@brief   矩阵按键初始化
   @param   void
   @param   void
   @return  void
   @note    void key_matrix_init(void)
*/
/*----------------------------------------------------------------------------*/
static int32_t key_matrix_init(void)
{
	for(uint32_t i=0;i<KEY_MATRIX_SEG_NUM;i++)
	{
		gpio_init_pin(key_matrix_seg_pins[i],GPIO_Mode_Input_PU_300Kohm);
	}
	for(uint32_t i=0;i<KEY_MATRIX_COM_NUM;i++)
	{
		gpio_init_pin(key_matrix_com_pins[i],GPIO_Mode_Floating);
	}
	return 0;
}

/**@brief   矩阵按键内部扫描
   @param   void
   @param   void
   @return  void
   @note    快速扫描矩阵按键的状态并缓存
*/
void key_matrix_scan_inner(void)
{
	for(uint32_t i=0;i<KEY_MATRIX_COM_NUM;i++)
	{
		for(uint32_t j=0;j<KEY_MATRIX_SEG_NUM;j++)
		{
			//SEG口输出1，快速拉高电平
			gpio_init_pin(key_matrix_seg_pins[j], GPIO_Mode_Output_DS_8mA);
			gpio_set_pin_output(key_matrix_seg_pins[j]);
			//SEG口设置为输入上拉
			gpio_init_pin(key_matrix_seg_pins[j], GPIO_Mode_Input_PU_300Kohm);
		}

		//对应COM口输出低电平
		gpio_init_pin(key_matrix_com_pins[i], GPIO_Mode_Output_DS_8mA);
		gpio_reset_pin_output(key_matrix_com_pins[i]);

		//读取SEG口电平
		for(uint32_t j=0;j<KEY_MATRIX_SEG_NUM;j++)
		{
			uint32_t bit_pos = i * KEY_MATRIX_SEG_NUM + j;
			if(gpio_read_pin_input(key_matrix_seg_pins[j]))
			{
				key_level_buf[bit_pos/32] |= (1u << (bit_pos%32));
			}
			else
			{
				key_level_buf[bit_pos/32] &= ~(1u << (bit_pos%32));
			}
		}

		//悬空COM口
		gpio_init_pin(key_matrix_com_pins[i], GPIO_Mode_Floating);
	}
}

/*----------------------------------------------------------------------------*/
/**@brief   获取矩阵按键电平值
   @param   void
   @param   void
   @return  none
   @note    uint8_t key_matrix_scan(void)
*/
/*----------------------------------------------------------------------------*/
static void key_matrix_scan(uint32_t *bitmap_buf)
{
	key_matrix_scan_inner();
	for(uint32_t i=0;i<KEY_MATRIX_NUM;i++)
	{
		uint32_t bmp_idx = pins2bitmap[i] / 32;
		uint32_t bit_idx = pins2bitmap[i] % 32;
		if(key_level_buf[i/32] & (1u << (i%32)))
		{
			bitmap_buf[bmp_idx] &= ~(1u << bit_idx);
		}
		else
		{
			bitmap_buf[bmp_idx] |= (1u << bit_idx);
		}
	}
}

const key_interface_t key_matrix_info = {
    .key_type = Key_Type_Matrix,
    .key_init = key_matrix_init,
    .key_scan = key_matrix_scan,
};

#endif/*KEY_MATRIX_EN*/
