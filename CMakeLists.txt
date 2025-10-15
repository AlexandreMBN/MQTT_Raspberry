# == NÃO EDITE AS LINHAS ABAIXO para que a extensão Raspberry Pi Pico do VS Code funcione ==
if(WIN32)
    set(USERHOME $ENV{USERPROFILE})
else()
    set(USERHOME $ENV{HOME})
endif()
set(sdkVersion 2.2.0)
set(toolchainVersion 14_2_Rel1)
set(picotoolVersion 2.2.0-a4)
set(picoVscode ${USERHOME}/.pico-sdk/cmake/pico-vscode.cmake)
if (EXISTS ${picoVscode})
    include(${picoVscode})
endif()
# ====================================================================================
set(PICO_BOARD pico_w)

cmake_minimum_required(VERSION 3.13)
include(pico_sdk_import.cmake)

# Gera compile_commands.json para o C/C++ IntelliSense (útil para o VS Code)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

project(MQTT C CXX ASM)
pico_sdk_init()

add_executable(MQTT
    MQTT.c
    mqtt_configuracao.c
    leitura_sensor.c
)

# Expor o diretório local 'include' para que lwipopts.h (e outros headers do projeto) sejam encontrados
target_include_directories(MQTT PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/include
    ${CMAKE_CURRENT_LIST_DIR}/include/arch
    # Ensure lwIP contrib ports (which provide arch/sys_arch.h) are on include path
    ${PICO_SDK_PATH}/lib/lwip/contrib/ports/freertos/include
    ${PICO_SDK_PATH}/lib/lwip/contrib/ports/freertos/include/arch
)

target_link_libraries(MQTT
    pico_stdlib
    pico_cyw43_arch_lwip_threadsafe_background
    pico_lwip_mqtt
    hardware_adc
    hardware_gpio
)

pico_enable_stdio_usb(MQTT 1)
pico_enable_stdio_uart(MQTT 0)

pico_add_extra_outputs(MQTT)
