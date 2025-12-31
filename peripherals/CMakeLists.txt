idf_component_register(SRCS "can.c" "i2c.c" "lvds.c" "spi.c"
                    INCLUDE_DIRS "."
                    PRIV_REQUIRES esp_driver_spi)