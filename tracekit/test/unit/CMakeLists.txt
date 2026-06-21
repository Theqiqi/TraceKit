enable_testing()
find_package(GTest CONFIG REQUIRED)

file(GLOB unit_SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
)

add_executable(unit-tests ${unit_SOURCES})

target_include_directories(unit-tests
PRIVATE
${CMAKE_SOURCE_DIR}/src
)

target_link_libraries(unit-tests PRIVATE

    GTest::gtest
    GTest::gtest_main
     tracekitcore
)

add_test(NAME UnitTests COMMAND unit-tests)
