if(CONFIG_LED_SENSOR)
  zephyr_include_directories(include)

  zephyr_library()
  zephyr_library_sources(led_sensor.c)
endif()
