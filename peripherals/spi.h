#pragma once

#ifndef SPI_DRIVER_COUNT
	#define SPI_DRIVER_COUNT 1
#endif

typedef enum{
	SPI_DONT_RUNNING = 0,
	SPI_MASTER_MODE  = 1,
	SPI_SLAVE_MODE   = 2,
} spi_state;

/**
 * @brief open spi driver
 * 
 * @param [in] driverNum driver number
 * @param [in] sck sck pin num
 * @param [in] sdi sdi pin num
 * @param [in] sdo sdo pin num
 * @param [in] cs  cs pin num
 * @param [in] bufferSize  transfer buffer size
 */
void open_spi_device(int driverNum,int sck,int sdi,int sdo,int cs,int bufferSize);

/**
 * @brief Set the master mode object
 * 
 * @param [in] driverNum driver number 
 * @param [in] freq spi frequency
 */
void set_master_mode(int driverNum,int freq);

/**
 * @brief Set the master mode object
 * 
 * @param [in] driverNum driver number  
 */
void set_slave_mode(int driverNum);

/**
 * @brief Get the spi status object
 * 
 * @param [in] driverNum driver number  
 * @return spi_state 
 */
spi_state get_spi_status(int driverNum);

/**
 * @brief push transfer task queue
 * 
 * @param [in] driverNum driver number  
 * @param [in] sendData send data buffer
 * @param [in] dataLen  send data length
 */
int spi_push_transfer_queue(int driverNum,void* sendData,int dataLen);