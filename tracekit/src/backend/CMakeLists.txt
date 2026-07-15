# src/backend/CMakeLists.txt
# 平台相关实现（Win32）。GUI 不可直接链接此库。

add_library(tracekitbackend STATIC
    Win32Runtime/Win32Runtime.cpp
)
target_include_directories(tracekitbackend PRIVATE
    ${CMAKE_SOURCE_DIR}/src
)
target_link_libraries(tracekitbackend PRIVATE
    shell32
)
