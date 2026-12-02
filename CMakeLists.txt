cmake_minimum_required(VERSION 3.16)

project(uchal
  VERSION 1.0
  LANGUAGES C)

add_library(uchal INTERFACE)
add_library(uchal::uchal ALIAS uchal)

target_compile_features(uchal INTERFACE c_std_99)

target_include_directories(uchal
  INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)
  
include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

install(
  TARGETS uchal
  EXPORT uchal_targets
  INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

install(
  DIRECTORY include/
  DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

install(
  EXPORT uchal_targets
  FILE uchal_targets.cmake
  NAMESPACE uchal::
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/uchal
)

configure_package_config_file(
  cmake/uchal_config.cmake.in
  ${CMAKE_CURRENT_BINARY_DIR}/uchalConfig.cmake
  INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/uchal
)

write_basic_package_version_file(
  ${CMAKE_CURRENT_BINARY_DIR}/uchalConfigVersion.cmake
  VERSION ${PROJECT_VERSION}
  COMPATIBILITY SameMajorVersion
)

install(
  FILES
    ${CMAKE_CURRENT_BINARY_DIR}/uchalConfig.cmake
    ${CMAKE_CURRENT_BINARY_DIR}/uchalConfigVersion.cmake
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/uchal
)

option(UCHAL_BUILD_TESTS "Build tests for uchal" OFF)

if(UCHAL_BUILD_TESTS)
  include(CTest)
  include(FetchContent)
  add_subdirectory(tests)
endif()
