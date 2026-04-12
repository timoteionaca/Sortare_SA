cmake_minimum_required(VERSION 4.1)
project(sortare C)

set(CMAKE_C_STANDARD 11)

add_executable(sortare main.c
        algoritmi_sortare.c
        algoritmi_sortare.h
        functii_utilitare.c
        functii_utilitare.h
        generare_fisier.c
        generare_fisier.h)
