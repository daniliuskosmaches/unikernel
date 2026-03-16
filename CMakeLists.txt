cmake_minimum_required(VERSION 4.0)
project(unikernel)

set(CMAKE_CXX_STANDARD 26)

add_executable(unikernel main.cpp
        src/hal/kmain.cpp
        src/hal/include/kmain.h
        src/hal/idt.cpp
        src/hal/include/idt.h
        src/hal/gdt.cpp
        src/hal/include/gdt.h)
