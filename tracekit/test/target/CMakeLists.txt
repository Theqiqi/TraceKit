add_executable(TestTarget TestTarget.cpp)

# Windows 必须导出符号
target_compile_definitions(TestTarget PRIVATE _CRT_SECURE_NO_WARNINGS)

# 放到输出目录（方便 integration test 启动）
set_target_properties(TestTarget PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY 
    ${CMAKE_BINARY_DIR}/test_target
)

# 固定模块基址 + 关闭 ASLR
target_link_options(TestTarget PRIVATE
    "/DYNAMICBASE:NO"
    "/FIXED"
    "/BASE:0x140000000"
)
