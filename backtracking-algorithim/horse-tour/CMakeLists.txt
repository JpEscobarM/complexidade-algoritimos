cmake_minimum_required(VERSION 3.16)
project(horse_tour C)

set(CMAKE_C_STANDARD 99)

add_executable(horse_tour main.c
        src/horse.c
        src/backtracking.c
)

include_directories(house_tour PRIVATE include )
