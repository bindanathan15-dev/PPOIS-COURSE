cmake_minimum_required(VERSION 3.14)
project(GenericSortingAndGraphLab4 VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(--coverage -O0 -g -Wall -Wextra)
    add_link_options(--coverage)
endif()

add_executable(Lab4CLI "${CMAKE_CURRENT_SOURCE_DIR}/cli/main.cpp")
target_include_directories(Lab4CLI PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")

enable_testing()
add_executable(Lab4Tests "${CMAKE_CURRENT_SOURCE_DIR}/tests/Lab4Tests.cpp")
target_include_directories(Lab4Tests PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")
add_test(NAME Lab4Tests COMMAND Lab4Tests)
