/*
 * @Description: 
 * @Version: 1.0
 * @Author: leo@purichip.com
 * @Date: 2026-02-06 04:26:55
 * @LastEditors: leo@purichip.com
 * @LastEditTime: 2026-03-21 21:52:17
 */

#ifndef __IIC_SLAVE_H
#define __IIC_SLAVE_H

#include "stdint.h"

///IIC从机工作步骤
typedef enum
{
	IIC_Step_Idle = 0,
	IIC_Step_Dev_Addr,
	IIC_Step_Reg_Addr,
	IIC_Step_MOSI,
	IIC_Step_MISO,
	IIC_step_Stop
}iic_step_t;


///IIC从机结构体
typedef struct
{
	uint32_t iic_step;
	uint32_t flag_read_end;
	uint32_t flag_write_end;
	uint32_t index;
	uint8_t  rw_buf[256];
	uint32_t reg_index;
	void (*iic_slave_read_callback)(uint8_t) ;

}	iic_slave_t;


#define IIC_SLAVE_SDA_PIN	GPIO_Pin_01
#define IIC_SLAVE_SDA_MFP	(5)
#define IIC_SLAVE_SCL_PIN	GPIO_Pin_00
#define IIC_SLAVE_SCL_MFP	(5)

//IIC wake pin define 
#define IIC_WAKE_PIN   IIC_SLAVE_SDA_PIN    //主机用IIC的引脚唤醒从机
#define IIC_WAKE_EDGE  ONOFF_Event_Edge_Fall   //IIC唤醒引脚下降沿触发唤醒
#define IIC_WAKE_PULL_MODE  ONOFF_Pull_Up_300K     //IIC唤醒引脚上拉300K
 


/*iic 做为从机初始化函数*/
void iic_slave_init(uint8_t slaveAddr,void (*read_callback)(uint8_t));
void iic_slave_deinit(void);
/*获取iic从机句柄,其中包含到的数据和数据长度等*/
iic_slave_t* get_iic_slave_handle(void);



#endif // __IIC_SLAVE_H
