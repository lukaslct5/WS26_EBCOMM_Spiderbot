cmake_minimum_required(VERSION 3.16)
project(SpideyLeg LANGUAGES CXX)

add_executable(spidey-leg main.cpp LegControl.cpp)
target_compile_features(spidey-leg PRIVATE cxx_std_17)
set_target_properties(spidey-leg PROPERTIES CXX_EXTENSIONS OFF)

if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
  find_path(I2C_INCLUDE_DIR NAMES i2c/smbus.h)
  find_library(I2C_LIBRARY NAMES i2c)
  if(NOT I2C_INCLUDE_DIR OR NOT I2C_LIBRARY)
    message(FATAL_ERROR "libi2c fehlt. Auf Raspberry Pi OS: sudo apt install libi2c-dev")
  endif()
  target_sources(spidey-leg PRIVATE I2cBus.cpp)
  target_compile_definitions(spidey-leg PRIVATE SPIDEY_HAS_I2C)
  target_include_directories(spidey-leg PRIVATE "${I2C_INCLUDE_DIR}")
  target_link_libraries(spidey-leg PRIVATE "${I2C_LIBRARY}")
endif()

include(CTest)
if(BUILD_TESTING AND NOT CMAKE_CROSSCOMPILING)
  add_test(NAME leg_channels_and_motion
    COMMAND "${CMAKE_COMMAND}" "-DAPP=$<TARGET_FILE:spidey-leg>"
      -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/CheckMotion.cmake")

  add_executable(spidey-leg-i2c-test tests/CheckI2c.cpp LegControl.cpp)
  target_compile_features(spidey-leg-i2c-test PRIVATE cxx_std_17)
  target_compile_definitions(spidey-leg-i2c-test PRIVATE SPIDEY_HAS_I2C)
  target_include_directories(spidey-leg-i2c-test PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")
  set_target_properties(spidey-leg-i2c-test PROPERTIES CXX_EXTENSIONS OFF)
  add_test(NAME leg_i2c_registers_and_errors COMMAND spidey-leg-i2c-test)
endif()
