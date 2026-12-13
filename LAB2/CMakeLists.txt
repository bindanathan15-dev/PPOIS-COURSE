cmake_minimum_required(VERSION 3.14)
project(SportsClubLab2 VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(--coverage -O0 -g -Wall -Wextra)
    add_link_options(--coverage)
endif()

file(GLOB_RECURSE DOMAIN_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")

add_library(SportsClubCore STATIC ${DOMAIN_SOURCES})
target_include_directories(SportsClubCore PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")

add_executable(SportsClubCLI "${CMAKE_CURRENT_SOURCE_DIR}/cli/main.cpp")
target_link_libraries(SportsClubCLI PRIVATE SportsClubCore)

enable_testing()
add_executable(SportsClubTests "${CMAKE_CURRENT_SOURCE_DIR}/tests/SportsClubTests.cpp")
target_link_libraries(SportsClubTests PRIVATE SportsClubCore)
add_test(NAME SportsClubTests COMMAND SportsClubTests)
