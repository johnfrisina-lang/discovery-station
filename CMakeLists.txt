cmake_minimum_required(VERSION 3.20)
project(discovery_station VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(SDL2 REQUIRED)

add_executable(discovery-station
    src/main.cpp
    src/app.cpp
    src/ui.cpp
)

target_include_directories(discovery-station PRIVATE include)

if(TARGET SDL2::SDL2)
    target_link_libraries(discovery-station PRIVATE SDL2::SDL2)
else()
    target_include_directories(discovery-station PRIVATE ${SDL2_INCLUDE_DIRS})
    target_link_libraries(discovery-station PRIVATE ${SDL2_LIBRARIES})
endif()

if(TARGET SDL2::SDL2main)
    target_link_libraries(discovery-station PRIVATE SDL2::SDL2main)
endif()

if(MSVC)
    target_compile_options(discovery-station PRIVATE /W4 /permissive-)
else()
    target_compile_options(discovery-station PRIVATE -Wall -Wextra -Wpedantic)
endif()
