cmake_minimum_required(VERSION 3.14)
project(Wrapper)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

#Google Test
include(FetchContent)
FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.14.0
)
FetchContent_MakeAvailable(googletest)

add_executable(Wrapper main.cpp)
target_include_directories(Wrapper PRIVATE src)

#тесты
add_executable(tests test/test.cpp)
target_include_directories(tests PRIVATE src)
target_link_libraries(tests gtest_main)
enable_testing()
add_test(NAME WrapperTests COMMAND tests)