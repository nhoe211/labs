cmake_minimum_required(VERSION 3.20)
project(Lab05 LANGUAGES CXX)

option(ENABLE_DEBUG "Include debugger symbols" OFF)
set(SOURCES main.cpp app.cpp app.hpp)
add_executable(lab5 ${SOURCES})
target_compile_features(lab5 PRIVATE cxx_std_20)

if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
    target_compile_options(lab5 PRIVATE -Wall -Wextra -Werror -Wpedantic)
    if(ENABLE_DEBUG)
        target_compile_options(lab5 PRIVATE -g)
    endif()
endif()

find_program(CLANG_FORMAT NAMES clang-format REQUIRED)
add_custom_target(clang-format
    COMMAND "${CLANG_FORMAT}" --dry-run -Werror ${SOURCES}
    WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
    VERBATIM)
