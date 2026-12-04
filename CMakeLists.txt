cmake_minimum_required(VERSION 3.16)
project(Roboter C CXX)

add_subdirectory(lib/RaspiLib)

add_executable(roboter
  src/main.cpp
  src/LegControl.cpp
)
target_compile_features(roboter PRIVATE cxx_std_17)
target_link_libraries(roboter PRIVATE Spider RaspiBlocks RaspiLib BCM2835 smbus)

if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
  find_path(I2C_INCLUDE_DIR NAMES i2c/smbus.h)
  find_library(I2C_LIBRARY NAMES i2c)
  if(NOT I2C_INCLUDE_DIR OR NOT I2C_LIBRARY)
    message(FATAL_ERROR "libi2c fehlt. Auf Debian: sudo apt install libi2c-dev")
  endif()
  target_sources(roboter PRIVATE src/I2cBus.cpp)
  target_compile_definitions(roboter PRIVATE SPIDEY_HAS_I2C)
  target_include_directories(roboter PRIVATE "${I2C_INCLUDE_DIR}")
  target_link_libraries(roboter PRIVATE "${I2C_LIBRARY}")
endif()
