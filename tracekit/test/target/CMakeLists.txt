add_executable(TestTarget TestTarget.cpp)

# Windows 必须导出符号
target_compile_definitions(TestTarget PRIVATE _CRT_SECURE_NO_WARNINGS)

# 固定模块基址 + 关闭 ASLR
target_link_options(TestTarget PRIVATE
    "/DYNAMICBASE:NO"
    "/FIXED"
    "/BASE:0x140000000"
)

