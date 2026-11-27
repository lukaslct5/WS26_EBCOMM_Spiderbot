cmake_minimum_required(VERSION 3.16)
project(SpiderbotApp CXX C)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Helper: every lib under lib/<Name>/ registers itself with this
function(spiderbot_add_library NAME)
  file(GLOB_RECURSE _srcs CONFIGURE_DEPENDS
       ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp
       ${CMAKE_CURRENT_SOURCE_DIR}/src/*.c)
  add_library(${NAME} ${_srcs})
  target_include_directories(${NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/inc)
  if(ARGN)
    target_link_libraries(${NAME} PUBLIC ${ARGN})
  endif()
  set_property(GLOBAL APPEND PROPERTY SPIDERBOT_LIBS ${NAME})
endfunction()

# 1) vendor library
add_subdirectory(lib/RaspiLib)

# 2) all other libs in lib/ are picked up automatically
file(GLOB _libdirs LIST_DIRECTORIES true CONFIGURE_DEPENDS
     RELATIVE ${CMAKE_SOURCE_DIR}/lib ${CMAKE_SOURCE_DIR}/lib/*)
foreach(d ${_libdirs})
  if(NOT d STREQUAL "RaspiLib" AND EXISTS ${CMAKE_SOURCE_DIR}/lib/${d}/CMakeLists.txt)
    add_subdirectory(lib/${d})
  endif()
endforeach()

# 3) application: every .cpp under src/ is compiled
file(GLOB_RECURSE APP_SOURCES CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/src/*.cpp)
add_executable(spiderbot ${APP_SOURCES})
target_include_directories(spiderbot PRIVATE ${CMAKE_SOURCE_DIR}/src)

get_property(_user_libs GLOBAL PROPERTY SPIDERBOT_LIBS)
target_link_libraries(spiderbot PRIVATE
  Spider RaspiBlocks RaspiLib BCM2835 smbus ${_user_libs} pthread)

target_compile_options(spiderbot PRIVATE -Wall -Wextra)