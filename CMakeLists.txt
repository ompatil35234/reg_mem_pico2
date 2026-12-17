cmake_minimum_required(VERSION 3.13)
include($ENV{PICO_SDK_PATH}/external/pico_sdk_import.cmake)

project(hello_world C CXX ASM)
pico_sdk_init()


file(GLOB_RECURSE ALL_SOURCES
    LIST_DIRECTORIES false
    CONFIGURE_DEPENDS
    "src/*.cpp")

add_executable(hello_world ${ALL_SOURCES})

target_compile_options(hello_world PRIVATE
    "-Wa,-I${CMAKE_CURRENT_SOURCE_DIR}")

set_property(SOURCE ${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp APPEND PROPERTY
    OBJECT_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/rams/empty.ram)

pico_enable_stdio_usb(hello_world 1)
pico_enable_stdio_uart(hello_world 0)

target_link_libraries(hello_world pico_stdlib)
pico_add_extra_outputs(hello_world)
