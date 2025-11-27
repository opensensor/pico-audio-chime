cmake_minimum_required(VERSION 3.12)

# Set board type for Pico W
set(PICO_BOARD pico_w)

include(pico_sdk_import.cmake)
project(Pico_Doorbell)
pico_sdk_init()


#添加编译子目录
add_subdirectory(lib/audio_data)
add_subdirectory(lib/audio_pio)


#添加头文件目录
include_directories(./lib/audio_data)
include_directories(./lib/audio_pio)
include_directories(.)


add_executable(audio_firmware
	lib/audio_pio/audio_pio.c
    lib/audio_data/audio_data.c
    doorbell_server.c
	main.c
)


pico_generate_pio_header(audio_firmware ${CMAKE_CURRENT_LIST_DIR}/audio_pio.pio)


target_link_libraries(audio_firmware
    audio_pio
    audio_data
    pico_stdlib
    pico_cyw43_arch_lwip_threadsafe_background
    hardware_pio
    hardware_dma
)


# enable usb output, uart output
pico_enable_stdio_usb(audio_firmware 1)
pico_enable_stdio_uart(audio_firmware 1)

# create map/bin/hex/uf2 file etc.
pico_add_extra_outputs(audio_firmware)


