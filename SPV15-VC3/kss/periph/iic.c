/*
 * iic.c
 *
 *  Created on: 2023年6月5日
 *      Author: mglsq
 */
#include "iic.h"
#include "board.h"

#define	IIC_TIMEOUT			(250)	//IIC操作超时时间：250us
#define	TOUT_CNT			((u32)(IIC_TIMEOUT * 24.576 / 32))

#define	EC_IIC_NONE			(0)		//无错误
#define	EC_IIC_NACK			(-1)	//NACK错误
#define	EC_IIC_TIMEOUT		(-2)	//操作超时
#define	EC_IIC_STA			(-3)	//状态错误

#if IIC_PIN_PU_EN > 0
	#define	IIC_PIN_PU_CFG	(DEV_GPIO_CTL_DS_MASK | DEV_GPIO_CTL_PU_ENABLE)
#else
	#define	IIC_PIN_PU_CFG	(0)
#endif

/**
* @brief      	iic初始化
* @details		iic初始化
* @param[in]	baud:iic波特率，理论范围48188~24576000
* @return		none
* @note			iic使用OSC_DEV时钟，固定带有2分频，波特率分频范围为1~255
*/
void iic_init(uint32_t baud)
{
	#if __USE_IIC_PIN_CFG > 0
	DEV_GPIO->CTL[IIC_SDA_PIN] = IIC_SDA_MFP | IIC_PIN_PU_CFG;
	DEV_GPIO->CTL[IIC_SCL_PIN] = IIC_SCL_MFP | IIC_PIN_PU_CFG;
	#endif

	DEV_CMU->I2CnCLK_f.SEL = DEV_CMU_I2CnCLK_SEL_OSC_DEV;
	DEV_CMU->CLKEN0_f.I2C0 = Enable;
	DEV_RMU->RSTEN0_f.I2C0 = Enable;

	if(baud > 800000)
	{
		baud = 800000;
	}
	else if(baud < (SoC_Runtime->Osc_Audio_Frequency /2 / 2 / 255))
	{
		baud = SoC_Runtime->Osc_Audio_Frequency /2 / 2 / 255;
	}
	uint32_t div = SoC_Runtime->Osc_Audio_Frequency /2 / 2 / baud;

	DEV_I2C->CFG =
			(IIC_TIMEOUT << 24)	|
			DEV_I2C_CFG_TOUT_EN_ENABLE	|
			DEV_I2C_CFG_I2C_EN_ENABLE	|
			(div << 8)	|
			DEV_I2C_CFG_MODE_MASTER;
}

/**
* @brief      	iic去初始化
* @details		iic去初始化
* @param[in]	none
* @return		none
* @note			none
*/
void iic_deinit(void)
{
	DEV_CMU->CLKEN0_f.I2C0 = Disable;
	DEV_RMU->RSTEN0_f.I2C0 = Disable;

	#if __USE_IIC_PIN_CFG > 0
	DEV_GPIO->CTL[IIC_SDA_PIN] = 0;
	DEV_GPIO->CTL[IIC_SCL_PIN] = 0;
	#endif
}

/**
* @brief      	iic起始信号+器件地址
* @details		iic起始信号+器件地址
* @param[in]	dev_addr：器件地址，7bit地址+读写位
* @return		0表示成功，其他值表示出错
* @note			内部函数
*/
__STATIC_FORCEINLINE int32_t _iic_start(uint8_t dev_addr)
{
	int32_t err = EC_IIC_NONE;
	DEV_I2C->PD = (uint32_t)DEV_I2C->PD;
	DEV_I2C->CTL = DEV_I2C_CTL_CMD_STARTCMD | dev_addr;
	do
	{
		volatile uint32_t pd = DEV_I2C->PD;
		if(pd & DEV_I2C_PD_NACK_DET)
		{
			err = EC_IIC_NACK;
			break;
		}
		else if(pd & DEV_I2C_PD_TIMEOUT_END)
		{
			err = EC_IIC_TIMEOUT;
			break;
		}
		else if((pd & (DEV_I2C_PD_START_END )) ==
				(DEV_I2C_PD_START_END ))
		{
			err = EC_IIC_NONE;
			break;
		}
	}while(1);
	return err;
}

/**
* @brief      	iic重复起始信号+器件地址
* @details		iic重复起始信号+器件地址
* @param[in]	dev_addr：器件地址，7bit地址+读写位
* @return		0表示成功，其他值表示出错
* @note			内部函数
*/
__STATIC_FORCEINLINE int32_t _iic_restart(uint8_t dev_addr)
{
	int32_t err = EC_IIC_NONE;
	DEV_I2C->PD = (uint32_t)DEV_I2C->PD;
	DEV_I2C->CTL = DEV_I2C_CTL_CMD_RESTARTCMD | dev_addr;
	do
	{
		volatile uint32_t pd = DEV_I2C->PD;
		if(pd & DEV_I2C_PD_NACK_DET)
		{
			err = EC_IIC_NACK;
			break;
		}
		else if(pd & DEV_I2C_PD_TIMEOUT_END)
		{
			err = EC_IIC_TIMEOUT;
			break;
		}
		else if((pd & (DEV_I2C_PD_START_END | DEV_I2C_PD_BYTE_END)) ==
				(DEV_I2C_PD_START_END | DEV_I2C_PD_BYTE_END))
		{
			err = EC_IIC_NONE;
			break;
		}
	}while(1);
	return err;
}

/**
* @brief      	iic停止信号
* @details		iic停止信号
* @param[in]	none
* @return		0表示成功，其他值表示出错
* @note			内部函数
*/
__STATIC_FORCEINLINE int32_t _iic_stop(void)
{
	int32_t err = EC_IIC_NONE;

	//已经处于IDLE状态，不再发STOP
	if((DEV_I2C->STA & DEV_I2C_STA_I2C_FSM_MASK) == DEV_I2C_STA_I2C_FSM_IDLE)
	{
		return EC_IIC_STA;
	}

	//等待进入HOLDON状态
	uint64_t timeout = brom_get_cycle() + (IIC_TIMEOUT * (SoC_Runtime->Sysclk_Frequency / MHZ));
	do
	{
		if(brom_get_cycle() >= timeout)
		{
			return EC_IIC_STA;
		}
	}while((DEV_I2C->STA & DEV_I2C_STA_I2C_FSM_MASK) != DEV_I2C_STA_I2C_FSM_HOLDON);

	DEV_I2C->PD = (uint32_t)DEV_I2C->PD;
	DEV_I2C->CTL = DEV_I2C_CTL_CMD_STOPCMD;
	do
	{
		volatile uint32_t pd = DEV_I2C->PD;
		if(pd & DEV_I2C_PD_TIMEOUT_END)
		{
			err = EC_IIC_TIMEOUT;
			break;
		}
		else if(pd & DEV_I2C_PD_STOP_DET)
		{
			err = EC_IIC_NONE;
			break;
		}
	}while(1);
	return err;
}

/**
* @brief      	iic发送1字节+检测应答位
* @details		iic发送1字节+检测应答位
* @param[in]	val：要发送的字节
* @return		0表示成功，其他值表示出错
* @note			内部函数
*/
__STATIC_FORCEINLINE int32_t _iic_send_byte(uint8_t val)
{
	int32_t err = EC_IIC_NONE;
	DEV_I2C->PD = (uint32_t)DEV_I2C->PD;
	DEV_I2C->CTL = DEV_I2C_CTL_CMD_RELEASEBUS | val;

	do
	{
		volatile uint32_t pd = DEV_I2C->PD;
		if(pd & DEV_I2C_PD_NACK_DET)
		{
			err = EC_IIC_NACK;
			break;
		}
		else if(pd & DEV_I2C_PD_TIMEOUT_END)
		{

			err = EC_IIC_TIMEOUT;
			break;
		}
		else if(pd & DEV_I2C_PD_BYTE_END)
		{
			err = EC_IIC_NONE;
			break;
		}
	}while(1);

	return err;
}

/**
* @brief      	iic读取1字节+发送应答位
* @details		iic读取1字节+发送应答位
* @param[in]	pval：指向接收数据的缓冲区
* @param[in]	ack：0，发送NACK;1，发送ACK
* @return		0表示成功，其他值表示出错
* @note			内部函数
*/
__STATIC_FORCEINLINE int32_t _iic_recv_byte(uint8_t *pval,uint32_t flag_ack)
{
	int32_t err = EC_IIC_NONE;
	DEV_I2C->PD = (uint32_t)DEV_I2C->PD;
	DEV_I2C->CTL =
			DEV_I2C_CTL_CMD_RELEASEBUS |
			(flag_ack ? DEV_I2C_CTL_TX_ACK_ACK : DEV_I2C_CTL_TX_ACK_NACK);
	do
	{
		volatile uint32_t pd = DEV_I2C->PD;
		if(pd & DEV_I2C_PD_TIMEOUT_END)
		{
			err = EC_IIC_TIMEOUT;
			break;
		}
		else if(pd & DEV_I2C_PD_BYTE_END)
		{
			*pval = DEV_I2C->RX_DAT;
			err = EC_IIC_NONE;
			break;
		}
	}while(1);
	return err;
}

/**
* @brief      	iic读取数据
* @details		iic读取数据
* @param[in]	dev_addr：7bit器件地址
* @param[in]	reg_addr：器件寄存器地址
* @param[in]	buf：指向容纳数据的缓冲区
* @param[in]	len：读取的数据长度
* @return		0表示成功，其他值表示出错
* @note			none
*/
int32_t iic_read(uint8_t dev_addr,uint8_t reg_addr,uint8_t *buf,uint32_t len)
{
	int32_t err = EC_IIC_NONE;
	do
	{
		//发送起始位和设备写地址
		err = _iic_start((dev_addr << 1) | (0u << 0));
		if(err != EC_IIC_NONE)
		{
			break;
		}

		//发送寄存器地址
		err = _iic_send_byte(reg_addr);
		if(err != EC_IIC_NONE)
		{
			break;
		}

		//发送重复起始位和设备读地址
		err = _iic_restart((dev_addr << 1) | (1u << 0));
		if(err != EC_IIC_NONE)
		{
			break;
		}

		//读数据
		while(len--)
		{
			err = _iic_recv_byte(buf, !!len);
			if(err != EC_IIC_NONE)
			{
				break;
			}
			buf++;
		}
	}while(0);

	if(err != EC_IIC_NONE)	//如果已经出错，强行发送STOP，然后退出
	{
		_iic_stop();
		return err;
	}

	//发送停止位
	err = _iic_stop();
	return err;
}

/**
* @brief      	iic写数据
* @details		iic写数据
* @param[in]	dev_addr：7bit器件地址
* @param[in]	reg_addr：器件寄存器地址
* @param[in]	buf：指向要写入的数据
* @param[in]	len：写入的数据长度
* @return		0表示成功，其他值表示出错
* @note			none
*/
int32_t iic_write(uint8_t dev_addr,uint8_t reg_addr,uint8_t *buf,uint32_t len)
{
	int32_t err = EC_IIC_NONE;
	do
	{
		//发送起始位和设备写地址
		err = _iic_start((dev_addr << 1) |	(0u << 0));
		if(err != EC_IIC_NONE)
		{
			break;
		}

		//发送寄存器地址
		err = _iic_send_byte(reg_addr);
		if(err != EC_IIC_NONE)
		{
			break;
		}

		//写数据
		while(len--)
		{
			err = _iic_send_byte(*buf);
			if(err != EC_IIC_NONE)
			{
				break;
			}
			buf++;
		}
	}while(0);

	if(err != EC_IIC_NONE)	//如果已经出错，强行发送STOP，然后退出
	{
		_iic_stop();
		return err;
	}

	//发送停止位
	err = _iic_stop();
	return err;
}

