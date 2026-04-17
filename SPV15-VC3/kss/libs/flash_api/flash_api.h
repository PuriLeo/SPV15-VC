#ifndef __FLASH_API_H__
#define	__FLASH_API_H__

#include "kss.h"
#include "spi_param.h"

/**
* @brief      	flash操作初始化
* @param[in]	chx:用于操作flash的SPI通道选择，见spi_chx_t枚举
* @param[in]	spi_baud:用于操作flash的SPI速度选择，见spi_baud枚举
* @return		0,成功；其他值，错误
* @note			flash接线在GPIO00~03时，只能使用Spi_Ch0；flash接线在GPIO10~13时，可以使用Spi_Ch0或Spi_Ch1。
*/
int32_t flash_op_init(spi_chx_t chx,spi_baud_div_t spi_baud);

/**
* @brief      	flash读取ID
* @param[in]	id_out：指向存储flash ID的变量。低24位为ID信息。
* @return		0,成功；其他值，错误
* @note			none
*/
int32_t flash_op_read_id(uint32_t *id_out);

/**
* @brief      	flash进入掉电模式
* @param[in]	none
* @return		0,成功；其他值，错误
* @note			先设置flash进入掉电模式，然后设置SOC进入休眠模式
*/
int32_t flash_op_power_down(void);

/**
* @brief      	flash操作去初始化
* @param[in]	none
* @return		none
* @note			flash操作完成后调用
*/
void flash_op_deinit(void);

#endif
