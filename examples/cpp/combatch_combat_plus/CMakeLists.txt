cmake_minimum_required(VERSION 3.16)
project(combatch_combat_plus LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS ON)

add_library(combatch_combat_plus SHARED
    src/CombatchCombat.cpp
)

target_compile_definitions(combatch_combat_plus PRIVATE CAVER_MOD_SUPPORT=1)

set(BOOST_INCLUDE_DIR "" CACHE PATH "Matching engine Boost headers")
target_include_directories(combatch_combat_plus PRIVATE
    "${BOOST_INCLUDE_DIR}"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../include"
)

if(WIN32)
    message(FATAL_ERROR "This direct-C++ example requires the exact Windows host bindings; use the native_input_action or ProHook C example for a portable starter.")
else()
    if(NOT CMAKE_CXX_COMPILER_ID MATCHES "Clang")
        message(FATAL_ERROR "Use the matching Clang/libc++ toolchain for native C++ engine objects.")
    endif()
    target_compile_options(combatch_combat_plus PRIVATE -stdlib=libc++)
    target_link_options(combatch_combat_plus PRIVATE -stdlib=libc++)
    target_compile_options(combatch_combat_plus PRIVATE -fPIC -Wall -Wextra -Wno-deprecated-declarations)
endif()
