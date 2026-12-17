cmake_minimum_required(VERSION 3.22...4.2)

project(customGBT LANGUAGES CXX)

# Default to Release if no build type was given
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_SCAN_FOR_MODULES 0)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(GBT
    src/main.cpp
    src/Loss.cpp
    src/Binning.cpp
    src/Splitter.cpp
    src/Histogram.h
)

# Warnings: every build
target_compile_options(GBT PRIVATE
    -Wall -Wextra -Wconversion -Wshadow
)

# Debug only: sanitizers and vector bounds checks (compile side)
target_compile_options(GBT PRIVATE
    $<$<CONFIG:Debug>:-fsanitize=address>
    $<$<CONFIG:Debug>:-fsanitize=undefined>
    $<$<CONFIG:Debug>:-fno-omit-frame-pointer>
    $<$<CONFIG:Debug>:-D_GLIBCXX_ASSERTIONS>
)

# Debug only: sanitizers (link side)
target_link_options(GBT PRIVATE
    $<$<CONFIG:Debug>:-fsanitize=address>
    $<$<CONFIG:Debug>:-fsanitize=undefined>
)

# Release only: use every instruction set this CPU supports
target_compile_options(GBT PRIVATE
    $<$<CONFIG:Release>:-march=native>
)