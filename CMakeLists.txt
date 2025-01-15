cmake_minimum_required(VERSION 3.27)
project(untitled C)
set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -Wl,--stack=250000000")
set(CMAKE_C_STANDARD 11)

add_executable(Praktikum_1 Praktikum_1.c)

add_executable(Praktikum_2 Praktikum_2.c)

add_executable(Praktikum_3 Praktikum_3.c)

add_executable(Praktikum_4 Praktikum_4.c)

add_executable(Praktikum_5 Praktikum_5.c)