cmake_minimum_required(VERSION 3.20)
project(Lab9 LANGUAGES CXX)

option(ENABLE_DEBUG "Include debugger symbols" OFF)
set(SOURCES
    app.cpp
    app.hpp
    main.cpp
)
add_executable(lab9 ${SOURCES})
target_compile_features(lab9 PRIVATE cxx_std_20)
if(MSVC)
    target_compile_options(lab9 PRIVATE /W4 /WX)
else()
    target_compile_options(lab9 PRIVATE -Wall -Wextra -Wpedantic -Werror)
    if(ENABLE_DEBUG)
        target_compile_options(lab9 PRIVATE -g)
    endif()
endif()

add_custom_target(clang-format
    COMMAND clang-format --dry-run -Werror ${SOURCES}
    WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
    VERBATIM
)
