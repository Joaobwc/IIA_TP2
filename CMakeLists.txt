cmake_minimum_required(VERSION 4.4)
project(IIA_TP2 C)

set(CMAKE_C_STANDARD 99)

include_directories(CodigoTrepaColinas_TP)

add_executable(IIA_TP2
        CodigoTrepaColinas_TP/algoritmo.c
        CodigoTrepaColinas_TP/algoritmo.h
        CodigoTrepaColinas_TP/funcao.c
        CodigoTrepaColinas_TP/funcao.h
        CodigoTrepaColinas_TP/main.c
        CodigoTrepaColinas_TP/utils.c
        CodigoTrepaColinas_TP/utils.h)


target_link_libraries(IIA_TP2 m)