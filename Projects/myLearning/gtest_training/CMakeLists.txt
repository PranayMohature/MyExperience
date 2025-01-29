cmake_minimum_required(VERSION 3.10)
project(gtest_training)
 
# Set C++ standard
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
 
# Set C standard
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
 
# Specify the path to your Google Test installation
# Set Google Test root directory
set(GTEST_ROOT "C:/Software/googletest")
 
# Specify paths for GTest
set(GTEST_INCLUDE_DIR "${GTEST_ROOT}/googletest/include")
set(GTEST_LIBRARY "${GTEST_ROOT}/build/lib/libgtest.a")
set(GTEST_MAIN_LIBRARY "${GTEST_ROOT}/build/lib/libgtest_main.a")
 
# Specify paths for GMock
set(GMOCK_INCLUDE_DIR "${GTEST_ROOT}/googlemock/include")
set(GMOCK_LIBRARY "${GTEST_ROOT}/build/lib/libgmock.a")
set(GMOCK_MAIN_LIBRARY "${GTEST_ROOT}/build/lib/libgmock_main.a")
 
# For coverage
# set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fprofile-arcs -ftest-coverage")
# set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -fprofile-arcs -ftest-coverage")
 
# Add the source files
add_library(add STATIC src/add.cpp)

 
# Option to build tests
option(BUILD_TESTS "Build the tests" ON)
 
if(BUILD_TESTS)
  # Find Google Test
  find_package(GTest REQUIRED)
  include_directories(${GTEST_INCLUDE_DIRS})
 
  # Enable testing
  enable_testing()
 
  # Add the test executables
  add_executable(test_add test/test_add.cpp)
 
 
  # Link the test executables with Google Test and the respective libraries
  target_link_libraries(test_add ${GTEST_BOTH_LIBRARIES})
 
 
  # Add the tests
  add_test(NAME test_add COMMAND test_add)
 
endif()
 