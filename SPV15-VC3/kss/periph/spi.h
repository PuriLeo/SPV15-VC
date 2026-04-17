/*
 * spi.h
 *
 *  Created on: 2023年6月1日
 *      Author: mglsq
 */

#ifndef __SPI_H__
#define __SPI_H__

#include "kss.h"

void spi_init(uint32_t chx,uint32_t baud);
void spi_deinit(uint32_t chx);
void spi_reset_rx_fifo(uint32_t chx);
void spi_reset_tx_fifo(uint32_t chx);
void spi_nss_ctrl(uint32_t chx,soc_enable_t en);
uint8_t spi_transfer(uint32_t chx,uint8_t dat);
void spi_bulk_transfer(uint32_t chx,uint8_t *out,uint8_t *in,uint32_t len);
void spi_bulk_write(uint32_t chx,uint8_t *buf,uint32_t len);
void spi_bulk_read(uint32_t chx,uint8_t *buf,uint32_t len);

#endif /* __SPI_H__ */
