/*
 * @Description: 
 * @Version: 1.0
 * @Author: leo@purichip.com
 * @Date: 2026-02-06 04:26:55
 * @LastEditors: leo@purichip.com
 * @LastEditTime: 2026-03-07 18:45:10
 */

 /*C Lib*/
#include "stdint.h"

/*PL lib*/
#include  "kss.h"
#include  "msg.h"
#include  "dsm_api.h"

#include "log.h"
#define LOG_TAG_CONST       NORM
#define LOG_TAG             "[IIC SLAVE]"
#include "app_config.h"

/*PIC lib*/
#include "iic_slave.h"
  

 static iic_slave_t iic_slave = {0};


/// @brief IIC0中断服务函数，IIC0从机模式
/// @param  
/// @return 
AT_IRAM AS_ISR void iic0_irq_entry(void)
{
	if(DEV_I2C->PD_f.BUS_ERR)	//总线错误，屏蔽中断
	{
		DEV_I2C->PD = DEV_I2C_PD_BUS_ERR;
		log_info("BUS_ERROR\n");
	}
	if(DEV_I2C->PD_f.START_END)	//起始信号，进入获取地址步骤
	{

		iic_slave.iic_step = IIC_Step_Dev_Addr;
		iic_slave.flag_read_end = 0;
		iic_slave.index = 0;
		iic_slave.flag_write_end = 0;
		
		DEV_I2C->PD = DEV_I2C_PD_START_END;
	}
	if(DEV_I2C->PD_f.NACK_DET)	//nack信号
	{
		DEV_I2C->PD = DEV_I2C_PD_NACK_DET;
		iic_slave.flag_read_end = 1;
	}
	if(DEV_I2C->PD_f.BYTE_END)	//处理每一字节数据
	{
		if(iic_slave.iic_step == IIC_Step_Dev_Addr)	//器件寻址
		{


			if(DEV_I2C->STA_f.RW_FLAG)	//主机发送读地址，直接进入数据发送阶段
			{
				if(iic_slave.iic_slave_read_callback != NULL)
				{
					iic_slave.iic_slave_read_callback(iic_slave.reg_index);  //read callback,update rw_buf
					iic_slave.index = 0;
				}
				
				DEV_I2C->CTL = DEV_I2C_CTL_CMD_RELEASEBUS | iic_slave.rw_buf[iic_slave.index++];
				iic_slave.index &= 0xffu;
				iic_slave.iic_step = IIC_Step_MISO;
			}
			else	//主机发送写地址，进入寄存器地址接收阶段
			{
				DEV_I2C->CTL = DEV_I2C_CTL_CMD_RELEASEBUS;
				iic_slave.iic_step = IIC_Step_Reg_Addr;

			}
		}
		else if(iic_slave.iic_step == IIC_Step_Reg_Addr)	//寄存器寻址
		{
			DEV_I2C->CTL = DEV_I2C_CTL_CMD_RELEASEBUS;
			iic_slave.iic_step = IIC_Step_MOSI;
			iic_slave.reg_index = DEV_I2C->RX_DAT;
            //iic_slave.index = 0;  
           
		}
		else if(iic_slave.iic_step == IIC_Step_MISO)	//主机读数据，从机写数据
		{
			if(iic_slave.flag_read_end)
			{
				DEV_I2C->CTL = DEV_I2C_CTL_CMD_RELEASEBUS;
			}
			else
			{
				
				DEV_I2C->CTL = DEV_I2C_CTL_CMD_RELEASEBUS | iic_slave.rw_buf[iic_slave.index++];
				iic_slave.index &= 0xffu;
			}
		}
		else if(iic_slave.iic_step == IIC_Step_MOSI)	//主机写数据，从机读数据
		{
			DEV_I2C->CTL = DEV_I2C_CTL_CMD_RELEASEBUS;
		  	iic_slave.rw_buf[iic_slave.index++] = DEV_I2C->RX_DAT;
			iic_slave.index &= 0xffu;
            
		}
		else{

			log_info("BYTE_ERROR\n");
		}
		DEV_I2C->PD = DEV_I2C_PD_BYTE_END;
	}
	if(DEV_I2C->PD_f.STOP_DET)	//停止信号
	{
		iic_slave.iic_step = IIC_Step_Idle;
		DEV_I2C->PD = DEV_I2C_PD_STOP_DET;

		if(iic_slave.flag_read_end == 0)   //write end,not read end
		{

			iic_slave.flag_write_end = 1;
		}
			
		
		log_info("stop\r\n");
	}
}

/// @brief IIC从机初始化
/// @param  none
/// @return none
void iic_slave_init(uint8_t slaveAddr,void (*read_callback)(uint8_t))
{
	//iic引脚初始化
	log_info("++iic init\n");
	DEV_GPIO->CTL[IIC_SLAVE_SDA_PIN] = IIC_SLAVE_SDA_MFP | DEV_GPIO_CTL_PU_ENABLE;
	DEV_GPIO->CTL[IIC_SLAVE_SCL_PIN] = IIC_SLAVE_SCL_MFP | DEV_GPIO_CTL_PU_ENABLE;

	//设置时钟
	DEV_CMU->I2CnCLK_f.SEL = DEV_CMU_I2CnCLK_SEL_OSC_DEV;
	DEV_CMU->CLKEN0_f.I2C0 = 1;
	DEV_RMU->RSTEN0_f.I2C0 = 1;

	DEV_I2C->CFG =
			DEV_I2C_CFG_I2C_EN_ENABLE	|	// 模块使能
			(8u << 8)	|					// 分频比 主机SCL时钟频率越高，配置值越小，建议范围8~120。
			(slaveAddr << 1)	|				// 从设备地址
			DEV_I2C_CFG_MODE_SLAVE;			// 从机模式

	DEV_I2C->CFG_f.DIV_COE = 31;	//分频比

	DEV_I2C->IE =
			DEV_I2C_IE_BUS_ERR	|		//总线错误
			DEV_I2C_IE_START_END	|	//起始信号
			DEV_I2C_IE_NACK_DET	|		//nack信号
			DEV_I2C_IE_BYTE_END	|		//字节传输完成
			DEV_I2C_IE_STOP_DET;		//停止信号

	hwi_install(IRQ_Source_I2C0,iic0_irq_entry,IRQ_Priority_7);

	// iic_slave struct init
	iic_slave.iic_step = IIC_Step_Idle;
    iic_slave.flag_read_end = 0;  
    iic_slave.index = 0;
    iic_slave.flag_write_end = 0;
    iic_slave.iic_slave_read_callback = read_callback ; //register read callback,if not need read,must be NULL

    log_info("--iic init\n");

}
/// @brief IIC从机反初始化
/// @param  none
/// @return none
void iic_slave_deinit(void)
{
	/*
	DEV_I2C->CFG_f.I2C_EN = 0;  //disable iic module
	iic_slave.iic_step = IIC_Step_Idle;
	iic_slave.flag_read_end = 0;  
	iic_slave.index = 0;
	iic_slave.flag_write_end = 0;
	iic_slave.iic_slave_read_callback = NULL ; //clear read callback

	hwi_uninstall(IRQ_Source_I2C0);

	*/
	 
}




/// @brief 获取IIC从机句柄
/// @param  none
/// @return IIC从机句柄
iic_slave_t* get_iic_slave_handle(void)
{
	return &iic_slave;
}
