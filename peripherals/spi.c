#include "spi.h"
#include "esp_log.h"
#include "driver/spi_master.h"
#include "driver/spi_slave.h"

#include <string.h>

#define SPI_MODE0 0
#define SPI_MODE1 1
#define SPI_MODE2 2
#define SPI_MODE3 3

#define SPI_MODULE SPI1_HOST 

static const char *TAG = "SPI_CONTROL";

//device struct
typedef struct spi_device_t{
	int pin_cs;
	spi_state state;
	spi_bus_config_t buscfg;
	spi_device_handle_t handle;

	void* txBuffer;
	void* rxBuffer;
	int bufferSize;
	int bufferCount;
	int doneItr;
	int headItr;
	int endItr;
} spi_device;

spi_device devices[SPI_DRIVER_COUNT] = {0};

void close_spi_device(int driverNum);

void open_spi_device(int driverNum,int sck,int sdi,int sdo,int cs,int bufferSize,int bufferCount){
	//clear device
	memset(devices + driverNum,0,sizeof(spi_device));

	//set device
	devices[driverNum].pin_cs = cs;
	devices[driverNum].buscfg = (spi_bus_config_t){
		.mosi_io_num = sdo,
		.miso_io_num = sdi,
		.sclk_io_num = sck,
		.quadwp_io_num = -1,
		.quadhd_io_num = -1,
		.max_transfer_sz = 4092,
	};

	esp_err_t ret;
	//init bus
	ret = spi_bus_initialize(SPI_MODULE, &devices[driverNum].buscfg, SPI_DMA_CH_AUTO);
	ESP_ERROR_CHECK(ret);

	//allocate buffer memory
	devices[driverNum].txBuffer = spi_bus_dma_memory_alloc(SPI_MODULE,bufferSize * bufferCount,0);
	devices[driverNum].rxBuffer = spi_bus_dma_memory_alloc(SPI_MODULE,bufferSize * bufferCount,0);
  assert(devices[driverNum].txBuffer && devices[driverNum].rxBuffer);
	devices[driverNum].bufferSize = bufferSize;
	devices[driverNum].bufferCount = bufferCount;
	devices[driverNum].headItr = 0;
	devices[driverNum].endItr = 0;
}

void set_master_mode(int driverNum,int freq){
	close_spi_device(driverNum);

	//create dev cfg
	spi_device_interface_config_t devcfg = {
		.mode = SPI_MODE0,
		.clock_speed_hz = freq,
		.spics_io_num = devices[driverNum].pin_cs,
		.queue_size = 7,
	};

	esp_err_t ret;
	//add device
	ret = spi_bus_add_device(SPI_MODULE, &devcfg, &devices[driverNum].handle);
	ESP_ERROR_CHECK(ret);

	//set master mode
	devices[driverNum].state = SPI_MASTER_MODE;
}

void set_slave_mode(int driverNum){
	close_spi_device(driverNum);

	//set slv cfg
	spi_slave_interface_config_t slvcfg = {
		.mode = SPI_MODE0,
		.spics_io_num = devices[driverNum].pin_cs,
		.queue_size = 3,
		.flags = 0
	};

	esp_err_t ret;
	//slave init
	ret = spi_slave_initialize(SPI2_HOST, &devices[driverNum].buscfg, &slvcfg, SPI_DMA_CH_AUTO);
	ESP_ERROR_CHECK(ret);

	//set slave mode
	devices[driverNum].state = SPI_SLAVE_MODE;
}

spi_state get_spi_status(int driverNum){
	return devices[driverNum].state;
}

void close_spi_device(int driverNum){
	esp_err_t ret;

	if(devices[driverNum].state == SPI_MASTER_MODE){
		//remove device
		ret = spi_bus_remove_device(devices[driverNum].handle);
		ESP_ERROR_CHECK(ret);	

		//free bus
		ret = spi_bus_free(SPI_MODULE);
		ESP_ERROR_CHECK(ret);
	}else if(devices[driverNum].state == SPI_SLAVE_MODE){
		//free slave 
		ret = spi_slave_free(SPI_MODULE);
	}
}
