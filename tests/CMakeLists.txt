cmake_minimum_required(VERSION 3.16)

FetchContent_Declare(
  unity
  GIT_REPOSITORY https://github.com/ThrowTheSwitch/Unity.git
  GIT_TAG        v2.6.0
)

FetchContent_MakeAvailable(unity)

add_executable(gpio_uchal_tests 
  gpio_uchal_tests.c)

target_link_libraries(gpio_uchal_tests
  PRIVATE
    unity
    uchal::uchal)

add_test(NAME gpio_uchal_tests COMMAND $<TARGET_FILE:gpio_uchal_tests>)