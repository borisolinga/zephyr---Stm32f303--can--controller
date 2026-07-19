cmake_minimum_required(VERSION 3.20.0)

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})

project(controller_tests)

target_sources(app PRIVATE
    src/main.c
    ../../../application/controller.c
    ../../../application/state_machine.c
    ../../../application/fault_manager.c
)

target_include_directories(app PRIVATE
    ../../../application
    ../../../domain
)