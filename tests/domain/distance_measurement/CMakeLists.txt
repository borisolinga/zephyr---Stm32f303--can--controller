cmake_minimum_required(VERSION 3.20.0)

project(distance_measurement_tests)

find_package(
    Zephyr
    COMPONENTS unittest
    REQUIRED
    HINTS $ENV{ZEPHYR_BASE}
)

target_sources(testbinary PRIVATE
    src/main.c
    ../../../domain/distance_measurement.c
)

target_include_directories(testbinary PRIVATE
    ../../../domain
)