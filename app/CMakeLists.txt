cmake_minimum_required(VERSION 3.20.0)

set(MODULE module1 CACHE STRING "Course module to build (app/<MODULE>/src/main.c)")

# Optional module-specific Kconfig fragment, merged on top of app/prj.conf
if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/${MODULE}/prj.conf)
    set(EXTRA_CONF_FILE ${CMAKE_CURRENT_SOURCE_DIR}/${MODULE}/prj.conf)
endif()

# Optional module-specific Kconfig menu
if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/${MODULE}/Kconfig)
    set(KCONFIG_ROOT ${CMAKE_CURRENT_SOURCE_DIR}/${MODULE}/Kconfig)
endif()

# Optional module-specific devicetree overlay
if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/${MODULE}/app.overlay)
    set(DTC_OVERLAY_FILE ${CMAKE_CURRENT_SOURCE_DIR}/${MODULE}/app.overlay)
endif()

# Drivers shipped as Zephyr modules: app/<any module>/<driver>/zephyr/module.yml
# (each driver is only enabled when the devicetree declares its node)
file(GLOB MODULE_DRIVER_YMLS ${CMAKE_CURRENT_SOURCE_DIR}/*/*/zephyr/module.yml)
foreach(yml ${MODULE_DRIVER_YMLS})
    get_filename_component(zephyr_dir ${yml} DIRECTORY)
    get_filename_component(driver_dir ${zephyr_dir} DIRECTORY)
    list(APPEND ZEPHYR_EXTRA_MODULES ${driver_dir})
endforeach()

# Custom boards in <repo>/boards/
list(APPEND BOARD_ROOT ${CMAKE_CURRENT_SOURCE_DIR}/..)

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(${MODULE})

if(NOT EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/${MODULE}/src/main.c)
    message(FATAL_ERROR "Unknown module '${MODULE}': app/${MODULE}/src/main.c not found")
endif()

file(GLOB MODULE_SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/${MODULE}/src/*.c)
target_sources(app PRIVATE ${MODULE_SOURCES})
