cmake_minimum_required(VERSION 3.25)

project(YetiExamples)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(riscv_toolchain)

find_riscv_toolchain()

add_subdirectory(yeti-embox)

riscv_add_executable(example_rv32i BIN HEX
        LINK_SCRIPT basic_vm.ld
        SOURCES rv32i.S
        startup.S
)

riscv_add_executable(example_rv32m BIN HEX
        LINK_SCRIPT basic_vm.ld
        SOURCES rv32m.S
        startup.S
)

riscv_add_executable(example_sys_calls BIN HEX
        LINK_SCRIPT basic_vm.ld
        SOURCES sys_calls_asm.S sys_calls_main.c
        startup.c
)

# riscv_add_library: libraries is not supported
#riscv_add_library(
#        noname
#        SOURCES lib_test.c
#)

add_custom_target(examples ALL
        DEPENDS
        example_rv32i
        example_rv32m
        example_sys_calls
)