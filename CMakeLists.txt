cmake_minimum_required(VERSION 3.16)
project(discovery_station VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(PkgConfig REQUIRED)
pkg_check_modules(SDL2 REQUIRED IMPORTED_TARGET sdl2)

add_executable(discovery-station
    src/main.cpp
    src/app.cpp
    src/ui.cpp
)

target_include_directories(discovery-station PRIVATE include)
target_link_libraries(discovery-station PRIVATE PkgConfig::SDL2)
target_compile_options(discovery-station PRIVATE -Wall -Wextra -Wpedantic)
