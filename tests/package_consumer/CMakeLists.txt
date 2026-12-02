cmake_minimum_required(VERSION 3.16)

project(uhal_package_consumer LANGUAGES C)

find_package(uhal 1.0 CONFIG REQUIRED)

add_executable(uhal_package_consumer main.c)
target_link_libraries(uhal_package_consumer PRIVATE uhal::uhal)
