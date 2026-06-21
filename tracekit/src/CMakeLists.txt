# src/CMakeLists.txt

# 收集所有核心代码（不包含 GUI）
file(GLOB_RECURSE PROCESS_CORE_HEADERS
    "${CMAKE_CURRENT_SOURCE_DIR}/accessor/*.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/backend/*.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/component/*.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/service/*.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/session/*.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/system/*.h"
)

add_library(tracekitcore
    backend/Win32Runtime/Win32Runtime.cpp
    service/HexService.cpp
    service/PointerService.cpp
    infra/LogService.cpp
)

target_include_directories(tracekitcore PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)


# GUI 单独构建
add_subdirectory(app/gui)
