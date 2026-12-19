idf_component_register(SRCS "oled.cpp"
                       INCLUDE_DIRS "include"
                       REQUIRES esp_driver_i2c PRIV_REQUIRES esp_timer)
