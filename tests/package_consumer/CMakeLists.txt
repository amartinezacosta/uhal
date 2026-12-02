cmake_minimum_required(VERSION 3.16)

project(uchal_package_consumer LANGUAGES C)

find_package(uchal 1.0 CONFIG REQUIRED)

add_executable(uchal_package_consumer main.c)
target_link_libraries(uchal_package_consumer PRIVATE uchal::uchal)
