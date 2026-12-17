idf_component_register(SRCS "task4.c"
                    INCLUDE_DIRS "."
                    REQUIRES motor_control esp_driver_gpio
                    PRIV_REQUIRES esp_timer)
