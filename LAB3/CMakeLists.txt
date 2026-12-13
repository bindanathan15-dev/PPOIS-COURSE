cmake_minimum_required(VERSION 3.14)
project(BankingSystemLab3 VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(--coverage -O0 -g -Wall -Wextra)
    add_link_options(--coverage)
endif()

file(GLOB_RECURSE DOMAIN_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")

add_library(BankingCore STATIC ${DOMAIN_SOURCES})
target_include_directories(BankingCore PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")

add_executable(BankingCLI "${CMAKE_CURRENT_SOURCE_DIR}/cli/main.cpp")
target_link_libraries(BankingCLI PRIVATE BankingCore)

enable_testing()
add_executable(BankingTests "${CMAKE_CURRENT_SOURCE_DIR}/tests/BankingTests.cpp")
target_link_libraries(BankingTests PRIVATE BankingCore)
add_test(NAME BankingTests COMMAND BankingTests)
