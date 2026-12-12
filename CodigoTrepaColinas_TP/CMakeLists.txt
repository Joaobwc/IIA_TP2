cmake_minimum_required(VERSION 4.1)
project(CodigoTrepaColinas_TP C)

set(CMAKE_C_STANDARD 11)

include_directories(.)

add_executable(CodigoTrepaColinas_TP
        algoritmo.c
        algoritmo.h
        funcao.c
        funcao.h
        main.c
        utils.c
        utils.h)

target_link_libraries(CodigoTrepaColinas_TP m)