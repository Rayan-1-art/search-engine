cmake_minimum_required(VERSION 3.20)
project(search_engine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(search_core src/hello.cpp)
target_include_directories(search_core PUBLIC include)
target_compile_options(search_core PUBLIC -Wall -Wextra)

add_executable(search src/main.cpp)
target_link_libraries(search PRIVATE search_core)

