add_executable(tests
        test.cpp
)

target_link_libraries(tests
        wrapper_lib
        GTest::gtest_main
)

enable_testing()
add_test(NAME WrapperEngineTests COMMAND tests)

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_compile_options(tests PRIVATE -g -O0)
endif()