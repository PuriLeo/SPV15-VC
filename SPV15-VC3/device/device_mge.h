#ifndef __DEVICE_MGE_H__
#define __DEVICE_MGE_H__
#include "app_config.h"

enum
{
    INNER_FLASH_RO = 0, //只读内置flash，用于读取资源文件
    INNER_FLASH_RW,     //可读写内置flash，用于挂载norfs或访问虚拟设备
#if EXT_FLASH_EN
    EXT_FLASH_RW,       //可读写外挂flash
#endif
#if SPI_SDC_EN
	SDC_PFAT32_RO,		//只读sd卡，通过极简fat32文件系统
#endif
    MAX_DEVICE,
};

void *device_open(uint8_t device_id);
uint32_t device_close(uint8_t device_id);
void *device_obj(uint32_t index);
uint32_t device_online(void);
void device_update(uint8_t dev_idx);

#endif
