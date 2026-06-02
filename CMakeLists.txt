cmake_minimum_required(VERSION 4.0)
project(collisions C)

set(CMAKE_C_STANDARD 11)
set(RAYLIB_VERSION 5.5)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
find_package(raylib)

add_executable(collisions
        collisions.c)
target_link_libraries(${PROJECT_NAME} raylib)
