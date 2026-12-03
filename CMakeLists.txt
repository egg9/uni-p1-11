cmake_minimum_required(VERSION 3.14)
project(Project1 C)
set(CMAKE_C_STANDARD 11)
set (CMAKE_RUNTIME_OUTPUT_DIRECTORY ${Project1_SOURCE_DIR})

# 1. Automatically find all .c files inside the sources directory
file(GLOB SOURCES CONFIGURE_DEPENDS "sources/*.c")

#unity testing framework
add_library(unity unity/unity.c)
target_include_directories(unity PUBLIC unity)
target_compile_definitions(unity PUBLIC UNITY_INCLUDE_DOUBLE)

#The program code without main.c, so tests can call it
add_library(my_code ${SOURCES})
target_include_directories(my_code PUBLIC headers)

#Main program
add_executable(main main.c)
target_link_libraries(main PRIVATE my_code)

#Tests
enable_testing()
add_executable(my_tests unit_test1.c)
target_link_libraries(my_tests PRIVATE my_code unity)
add_test(NAME my_test COMMAND my_tests)

