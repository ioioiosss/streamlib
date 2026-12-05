enable_testing()

add_executable(
    streamtosink_test
    router_test.cpp
)

target_link_libraries(
    streamtosink_test
    GTest::gtest_main
    streamtosink_lib
)

include(GoogleTest)
gtest_discover_tests(streamtosink_test)
