enable_testing()
find_package(GTest CONFIG REQUIRED)

add_executable(process-unit-tests
    test.cpp
)

target_include_directories(process-unit-tests
PRIVATE
${CMAKE_SOURCE_DIR}/src
)

target_link_libraries(process-unit-tests PRIVATE

    GTest::gtest
    GTest::gtest_main
)

add_test(NAME UnitTests COMMAND process-unit-tests)
