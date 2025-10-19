cmake_minimum_required(VERSION 3.20.0)

set(BOARD msp_exp432p401r_launchxl CACHE STRING "Board name")
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(microcomputer_principle_assignment)

file(GLOB_RECURSE app_sources 
    src/*.cpp
    src/*.c
    src/*.cc
    src/*.hpp
    include/*.cpp
    include/*.c
    include/*.cc
    include/*.hpp
    ${ZEPHYR_BASE}/../modules/hal/ti/simplelink/source/ti/devices/msp432p4xx/driverlib/*.c
)

target_sources(app PRIVATE ${app_sources})

target_include_directories(app SYSTEM BEFORE PRIVATE 
    include
)

target_compile_options(app PRIVATE
    -include
    ${ZEPHYR_BASE}/../modules/hal/ti/simplelink/source/ti/devices/msp432p4xx/inc/msp432p401r.h
    -flto
    -ffast-math
    -mcpu=cortex-m4
    -mthumb
    -mfpu=fpv4-sp-d16
    -mfloat-abi=hard
    -fomit-frame-pointer
    -fno-exceptions
    -fno-unwind-tables
)

target_link_options(app PRIVATE
    -flto
    -Wl,--gc-sections
    -Wl,--strip-all
    -Wl,--print-memory-usage
)


