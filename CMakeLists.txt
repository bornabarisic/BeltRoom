cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})

project(PojasProjektCentral)

target_sources(app PRIVATE 
    src/ble_scan.c
    src/data.c
    src/main.c
)

target_include_directories(app PRIVATE
    inc/
)
