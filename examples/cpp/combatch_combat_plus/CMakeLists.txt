cmake_minimum_required(VERSION 3.16)
project(combatch_combat_plus LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS ON)

add_library(combatch_combat_plus SHARED
    src/CombatchCombat.cpp
)

target_include_directories(combatch_combat_plus PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../include"
)

if(NOT WIN32)
    target_compile_options(combatch_combat_plus PRIVATE -fPIC -Wall -Wextra -Wno-deprecated-declarations)
endif()
