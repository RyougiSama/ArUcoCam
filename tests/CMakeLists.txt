find_package(GTest REQUIRED)

add_executable(core_tests
    image_preprocess_test.cpp
)

target_link_libraries(core_tests PRIVATE
    core_lib
    GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(core_tests)
