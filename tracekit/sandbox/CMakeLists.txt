project(sandbox CXX)

file(GLOB SANDBOX_SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
)

add_executable(sandbox ${SANDBOX_SOURCES})

# 关键：让 sandbox 能 include src/ 下所有头文件
target_include_directories(sandbox PRIVATE
    ${PROJECT_SOURCE_DIR}/src
)

# 关键：链接 tracekitcore（包含 Win32Runtime.cpp）
target_link_libraries(sandbox PRIVATE
    tracekitcore
)
