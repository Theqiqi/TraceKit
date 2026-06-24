# src/CMakeLists.txt

# 收集所有核心头文件（用于 IDE 浏览，不影响编译）
file(GLOB_RECURSE PROCESS_CORE_HEADERS
    "${CMAKE_CURRENT_SOURCE_DIR}/accessor/*.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/backend/*.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/component/*.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/service/*.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/session/*.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/system/*.h"
)

# 平台后端（Win32）
add_subdirectory(backend)

# ============================================================
# tracekitcore — 跨平台核心
# 包含模板 Accessor/Session/System、服务、数据组件。
# PUBLIC 链接 tracekitbackend，使模板实例化（在 GUI 编译单元中）
# 能够找到 Win32Runtime 的实现符号。
# ============================================================
add_library(tracekitcore STATIC
    service/HexService.cpp
    service/PointerService.cpp
    infra/LogService.cpp
)
target_include_directories(tracekitcore PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)
target_link_libraries(tracekitcore PUBLIC
    tracekitbackend
)

# GUI 单独构建
#add_subdirectory(app/gui)
