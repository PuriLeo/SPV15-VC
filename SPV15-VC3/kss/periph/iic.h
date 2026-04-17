/*
 * iic.c
 *
 *  Created on: 2023年6月5日
 *      Author: mglsq
 */

#ifndef __IIC_H__
#define __IIC_H__

#include "kss.h"

void iic_init(uint32_t baud);
void iic_deinit(void);
int32_t iic_read(uint8_t dev_addr,uint8_t reg_addr,uint8_t *buf,uint32_t len);
int32_t iic_write(uint8_t dev_addr,uint8_t reg_addr,uint8_t *buf,uint32_t len);

#endif /* __IIC_H__ */
