cmake_minimum_required(VERSION 3.20)
project(agent_bench LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.tar.gz
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)  # MSVC: match runtime library
FetchContent_MakeAvailable(googletest)

add_library(bench INTERFACE)
target_include_directories(bench INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)

enable_testing()
file(GLOB TEST_SOURCES CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/tests/*.cpp)
add_executable(bench_tests ${TEST_SOURCES})
target_link_libraries(bench_tests PRIVATE bench GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(bench_tests)
