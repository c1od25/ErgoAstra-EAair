# ErgoAstra BLE Connection Status LED Module
# SPDX-License-Identifier: MIT

if(CONFIG_ERGOASTRA_BLE_LED OR CONFIG_ERGOASTRA_BATTERY_LED)
    zephyr_library()
    zephyr_library_include_directories(${CMAKE_SOURCE_DIR}/include)
endif()

if(CONFIG_ERGOASTRA_UPDATE)
    target_include_directories(app PRIVATE ${CMAKE_CURRENT_LIST_DIR}/..)
    target_compile_definitions(app PRIVATE EA_VERSION="${FIRMWARE_VERSION}")
endif()

if(CONFIG_ERGOASTRA_BLE_LED)
    zephyr_library_sources(src/ble_led.c)
endif()

if(CONFIG_ERGOASTRA_BATTERY_LED)
    zephyr_library_sources(src/battery_led.c)
endif()
