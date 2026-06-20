enable_testing()
find_package(GTest CONFIG REQUIRED)

add_executable(process-integration-tests
    test.cpp
)

target_include_directories(process-integration-tests
PRIVATE
    ${CMAKE_SOURCE_DIR}/src
)

target_link_libraries(process-integration-tests PRIVATE
    GTest::gtest
    GTest::gtest_main
)

add_test(NAME IntegrationTests COMMAND process-integration-tests)
