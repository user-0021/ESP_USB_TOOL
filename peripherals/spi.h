#pragma once

#ifndef SPI_DRIVER_COUNT
	#define SPI_DRIVER_COUNT 1
#endif

/**
 * @brief open spi driver
 * 
 * @param [in] driver_num driver number
 * @param [in] sck sck pin num
 * @param [in] sdi sdi pin num
 * @param [in] sdo sdo pin num
 * @param [in] cs  cs pin num
 */
void open_spi_device(int driver_num,int sck,int sdi,int sdo,int cs);

/**
 * @brief Set the master mode object
 * 
 * @param [in] driver_num driver number 
 * @param [in] freq spi frequency
 */
void set_master_mode(int driver_num,int freq);


/**
 * @brief Set the master mode object
 * 
 * @param [in] driver_num driver number  
 */
void set_slave_mode(int driver_num);