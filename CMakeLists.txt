cmake_minimum_required(VERSION 3.16)
project(Roboter C CXX)

add_subdirectory(lib/raspilib)

add_executable(roboter src/main.cpp)
target_link_libraries(roboter PRIVATE Spider RaspiBlocks RaspiLib BCM2835 smbus)