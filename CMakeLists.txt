cmake_minimum_required(VERSION 3.20)
project(kvstore VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Debug)
endif()

# usage: -DSANITIZE=address,undefined or -DSANITIZE=thread
set(SANITIZE "" CACHE STRING "")
if(SANITIZE)
  add_compile_options(-fsanitize=${SANITIZE} -fno-omit-frame-pointer)
  add_link_options(-fsanitize=${SANITIZE})
endif()

set(WARNINGS -Wall -Wextra -Wpedantic -Werror)

add_library(kv_core
  src/version.cpp
  src/socket.cpp
  src/echo.cpp
)
target_include_directories(kv_core PUBLIC include)
target_compile_options(kv_core PRIVATE ${WARNINGS})

add_executable(kvserver src/main.cpp)
target_link_libraries(kvserver PRIVATE kv_core)
target_compile_options(kvserver PRIVATE ${WARNINGS})

include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.17.0
  GIT_SHALLOW TRUE
)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()
add_executable(unit_tests
  tests/version_test.cpp
  tests/echo_test.cpp
)
target_link_libraries(unit_tests PRIVATE kv_core GTest::gtest_main)
include(GoogleTest)
gtest_discover_tests(unit_tests)