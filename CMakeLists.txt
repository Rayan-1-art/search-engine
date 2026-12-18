cmake_minimum_required(VERSION 3.20)
project(search_engine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(search_core src/hello.cpp src/tokenizer.cpp src/index.cpp)
target_include_directories(search_core PUBLIC include)
target_compile_options(search_core PUBLIC -Wall -Wextra)

add_executable(search src/main.cpp)
target_link_libraries(search PRIVATE search_core)

# --- tests ---
include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.17.0.tar.gz
)
FetchContent_MakeAvailable(googletest)

enable_testing()
add_executable(search_tests tests/test_hello.cpp tests/test_tokenizer.cpp tests/test_index.cpp)
target_link_libraries(search_tests PRIVATE search_core GTest::gtest_main)
include(GoogleTest)
gtest_discover_tests(search_tests)

