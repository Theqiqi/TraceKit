enable_testing()
find_package(GTest CONFIG REQUIRED)

file(GLOB integration_SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/accessor/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/session/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/system/*.cpp"
)

add_executable(integration-tests ${integration_SOURCES})


target_include_directories(integration-tests
PRIVATE
    ${CMAKE_SOURCE_DIR}/src
)

target_link_libraries(integration-tests PRIVATE
    GTest::gtest
    GTest::gtest_main
    tracekitcore
)

add_test(NAME IntegrationTests COMMAND integration-tests)
