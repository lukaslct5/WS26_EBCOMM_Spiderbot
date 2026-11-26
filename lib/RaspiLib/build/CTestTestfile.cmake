# CMake generated Testfile for 
# Source directory: C:/Users/lukas/Documents/EBCOM/WS26_EBCOMM_Spiderbot/lib/RaspiLib
# Build directory: C:/Users/lukas/Documents/EBCOM/WS26_EBCOMM_Spiderbot/lib/RaspiLib/build
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
add_test(UTest "C:/Users/lukas/Documents/EBCOM/WS26_EBCOMM_Spiderbot/lib/RaspiLib/build/RaspiLibTest/RaspiLibTest.exe")
set_tests_properties(UTest PROPERTIES  _BACKTRACE_TRIPLES "C:/Users/lukas/Documents/EBCOM/WS26_EBCOMM_Spiderbot/lib/RaspiLib/CMakeLists.txt;25;add_test;C:/Users/lukas/Documents/EBCOM/WS26_EBCOMM_Spiderbot/lib/RaspiLib/CMakeLists.txt;0;")
subdirs("BCM2835")
subdirs("smbus")
subdirs("RaspiLib")
subdirs("RaspiBlocks")
subdirs("Spider")
subdirs("RaspiLibTest")
subdirs("SpiderTest")
subdirs("Samples/TestApp")
subdirs("Samples/TestSpider")
subdirs("Samples/I2C-Test")
