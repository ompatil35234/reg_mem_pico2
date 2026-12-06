cmake_minimum_required(VERSION 3.13)
include($ENV{PICO_SDK_PATH}/external/pico_sdk_import.cmake)

project(hello_world C CXX ASM)
pico_sdk_init()


file(GLOB_RECURSE ALL_SOURCES 
    LIST_DIRECTORIES false
    CONFIGURE_DEPENDS
    "src/*.cpp")


add_executable(hello_world ${ALL_SOURCES})

pico_enable_stdio_usb(hello_world 1)

target_link_libraries(hello_world pico_stdlib)
pico_add_extra_outputs(hello_world)

