cmake_minimum_required(VERSION 3.16)

project(uhal
  VERSION 1.0
  LANGUAGES C)

add_library(uhal INTERFACE)
add_library(uhal::uhal ALIAS uhal)

target_compile_features(uhal INTERFACE c_std_99)

target_include_directories(uhal
  INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)
  
include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

install(
  TARGETS uhal
  EXPORT uhal_targets
  INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

install(
  DIRECTORY include/
  DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

install(
  EXPORT uhal_targets
  FILE uhal_targets.cmake
  NAMESPACE uhal::
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/uhal
)

configure_package_config_file(
  cmake/uhal_config.cmake.in
  ${CMAKE_CURRENT_BINARY_DIR}/uhalConfig.cmake
  INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/uhal
)

write_basic_package_version_file(
  ${CMAKE_CURRENT_BINARY_DIR}/uhalConfigVersion.cmake
  VERSION ${PROJECT_VERSION}
  COMPATIBILITY SameMajorVersion
)

install(
  FILES
    ${CMAKE_CURRENT_BINARY_DIR}/uhalConfig.cmake
    ${CMAKE_CURRENT_BINARY_DIR}/uhalConfigVersion.cmake
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/uhal
)

option(UHAL_BUILD_TESTS "Build tests for uhal" OFF)

if(UHAL_BUILD_TESTS)
  include(CTest)
  include(FetchContent)
  add_subdirectory(tests)
endif()
