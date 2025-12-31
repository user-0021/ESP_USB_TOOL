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

typedef enum{
	SPI_DONT_RUNNING = 0,
	SPI_MASTER_MODE  = 1,
	SPI_SLAVE_MODE   = 2,
} spi_state;

typedef struct spi_device_t{
	int pin_cs;
	spi_bus_config_t buscfg;
	spi_device_handle_t handle;
	spi_state state;
} spi_device;

spi_device devices[SPI_DRIVER_COUNT] = {0};

void close_spi_device(int driver_num);

void open_spi_device(int driver_num,int sck,int sdi,int sdo,int cs){
	//clear device
	memset(devices + driver_num,0,sizeof(spi_device));
	
	//set device
	devices[driver_num].pin_cs = cs;
	devices[driver_num].buscfg = (spi_bus_config_t){
		.mosi_io_num = sdo,
		.miso_io_num = sdi,
		.sclk_io_num = sck,
		.quadwp_io_num = -1,
		.quadhd_io_num = -1,
		.max_transfer_sz = 4092,
	};

	esp_err_t ret;
	//init bus
	ret = spi_bus_initialize(SPI_MODULE, &devices[driver_num].buscfg, SPI_DMA_CH_AUTO);
	ESP_ERROR_CHECK(ret);
}

void set_master_mode(int driver_num,int freq){
	close_spi_device(driver_num);

	//create dev cfg
	spi_device_interface_config_t devcfg = {
		.mode = SPI_MODE0,
		.clock_speed_hz = freq,
		.spics_io_num = devices[driver_num].pin_cs,
		.queue_size = 7,
	};

	esp_err_t ret;
	//add device
	ret = spi_bus_add_device(SPI_MODULE, &devcfg, &devices[driver_num].handle);
	ESP_ERROR_CHECK(ret);

	//set master mode
	devices[driver_num].state = SPI_MASTER_MODE;
}

void set_slave_mode(int driver_num){
	close_spi_device(driver_num);

	//set slv cfg
	spi_slave_interface_config_t slvcfg = {
		.mode = SPI_MODE0,
		.spics_io_num = devices[driver_num].pin_cs,
		.queue_size = 3,
		.flags = 0
	};

	esp_err_t ret;
	//slave init
	ret = spi_slave_initialize(SPI2_HOST, &devices[driver_num].buscfg, &slvcfg, SPI_DMA_CH_AUTO);
	ESP_ERROR_CHECK(ret);

	//set slave mode
	devices[driver_num].state = SPI_SLAVE_MODE;
}

void close_spi_device(int driver_num){
	esp_err_t ret;

	if(devices[driver_num].state == SPI_MASTER_MODE){
		//remove device
		ret = spi_bus_remove_device(devices[driver_num].handle);
		ESP_ERROR_CHECK(ret);	

		//free bus
		ret = spi_bus_free(SPI_MODULE);
		ESP_ERROR_CHECK(ret);
	}else if(devices[driver_num].state == SPI_SLAVE_MODE){
		//free slave 
		ret = spi_slave_free(SPI_MODULE);
	}
}