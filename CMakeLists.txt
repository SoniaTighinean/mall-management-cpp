cmake_minimum_required(VERSION 3.16)
project(mall_management LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(mall_management
    src/main.cpp
    src/produs.cpp
    src/electronice.cpp
    src/laptop.cpp
    src/telefon.cpp
    src/haina.cpp
    src/tricou.cpp
    src/pantaloni.cpp
    src/magazin.cpp
    src/magazin_electronice.cpp
    src/magazin_imbracaminte.cpp
    src/magazin_casual.cpp
    src/magazin_sport.cpp
    src/mall.cpp
)

target_include_directories(mall_management PRIVATE src)

if(MSVC)
    target_compile_options(mall_management PRIVATE /W4)
else()
    target_compile_options(mall_management PRIVATE -Wall -Wextra -Wpedantic)
endif()
