cmake_minimum_required(VERSION 3.20)
project(TraceKit VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 让 src/ 和 sandbox/ 自己管理自己
add_subdirectory(src)
add_subdirectory(sandbox)

option(BUILD_TESTS "Build test suite" ON)

if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(test/target)
    add_subdirectory(test/unit)
    add_subdirectory(test/integration)
endif()
