cmake_minimum_required(VERSION 3.14)
project(cpp_quality_automation CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# --- Library under test ---
add_library(qa_lib
    src/bank_account.cpp
    src/string_utils.cpp
)
target_include_directories(qa_lib PUBLIC include)

# --- Google Test (fetched automatically, no manual install needed) ---
include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
# Keep gtest's own settings from clashing with ours
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

# --- Test binary ---
add_executable(run_tests
    tests/test_bank_account.cpp
    tests/test_string_utils.cpp
)
target_link_libraries(run_tests PRIVATE qa_lib GTest::gtest_main)
add_test(NAME run_tests COMMAND run_tests)

include(GoogleTest)
gtest_discover_tests(run_tests)
