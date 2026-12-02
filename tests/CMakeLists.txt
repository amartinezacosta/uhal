cmake_minimum_required(VERSION 3.16)

FetchContent_Declare(
  unity
  GIT_REPOSITORY https://github.com/ThrowTheSwitch/Unity.git
  GIT_TAG        v2.6.0
)

FetchContent_MakeAvailable(unity)

add_executable(uhal_gpio_tests
  gpio_uchal_tests.c)

target_link_libraries(uhal_gpio_tests
  PRIVATE
    unity
    uhal::uhal)

add_test(NAME uhal_gpio_tests COMMAND $<TARGET_FILE:uhal_gpio_tests>)