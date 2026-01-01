#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h" 
#include <peripherals/spi.h>
#include "pinmap.h"

void app_main(void) {
    vTaskDelay(pdMS_TO_TICKS(5000));
    esp_log_level_set("*", ESP_LOG_INFO);
    open_spi_device(0,PIN_SPI_SCK,PIN_SPI_SDI,PIN_SPI_SDO,PIN_SPI_CS,100);

    while(1) {
        printf("Hello from USB Serial!\n");
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}