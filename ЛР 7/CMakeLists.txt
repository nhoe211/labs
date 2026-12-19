cmake_minimum_required(VERSION 3.20)
project(Lab7 LANGUAGES CXX)

option(ENABLE_DEBUG "Include debugger symbols" OFF)
set(SOURCES
    app.cpp
    app.hpp
    main.cpp
    matrix_print.cpp
    matrix_print.hpp
)
add_executable(lab7 ${SOURCES})
target_compile_features(lab7 PRIVATE cxx_std_20)
if(MSVC)
    target_compile_options(lab7 PRIVATE /W4 /WX)
else()
    target_compile_options(lab7 PRIVATE -Wall -Wextra -Wpedantic -Werror)
    if(ENABLE_DEBUG)
        target_compile_options(lab7 PRIVATE -g)
    endif()
endif()

add_custom_target(clang-format
    COMMAND clang-format --dry-run -Werror ${SOURCES}
    WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
    VERBATIM
)
