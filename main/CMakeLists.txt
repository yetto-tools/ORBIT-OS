idf_component_register(SRCS "orbit_os.cpp"
                       INCLUDE_DIRS "."
                       REQUIRES oled esp_driver_gpio esp_driver_ledc esp_timer nvs_flash esp_system)

# El código de los juegos inicializa structs parcialmente a propósito
target_compile_options(${COMPONENT_LIB} PRIVATE -Wno-missing-field-initializers)
