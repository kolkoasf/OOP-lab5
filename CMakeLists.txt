cmake_minimum_required(VERSION 3.20)
project(lab5)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include_directories(${PROJECT_SOURCE_DIR}/include)

find_package(GTest QUIET)

if(NOT GTest_FOUND)
  message(STATUS "GTest not found. Fetching GTest...")
  include(FetchContent)
  FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.14.0
    QUIET
  )
  FetchContent_MakeAvailable(googletest)
  message(STATUS "GTest successfully fetched!")
endif()

enable_testing()

add_executable(lab5_tests tests/tests.cpp src/CustomMemoryResource.cpp)
target_link_libraries(lab5_tests PRIVATE GTest::gtest_main GTest::gtest)

gtest_discover_tests(lab5_tests WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR})