#ifndef DEVICE_SPI_PARAM_H_
#define DEVICE_SPI_PARAM_H_

typedef enum
{
	Spi_Baud_500K = 96 - 1,
	Spi_Baud_1M = 48 - 1,
	Spi_Baud_2M = 24 - 1,
	Spi_Baud_4M = 12 - 1,
	Spi_Baud_8M = 6 - 1,
	Spi_Baud_12M = 4 - 1,
	Spi_Baud_16M = 3 - 1,
	Spi_Baud_24M = 2 - 1,
	Spi_Baud_48M = 1 - 1,
}spi_baud_div_t;

typedef enum
{
	Spi_Ch0 = 0,
	Spi_Ch1
}spi_chx_t;


#endif
