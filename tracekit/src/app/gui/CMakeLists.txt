set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Core Gui Concurrent)

add_executable(TraceKit
    main.cpp
    mainwindow.cpp
    viewmodels/ProcessViewModel.cpp
    pages/ProcessPage.cpp
)

target_include_directories(TraceKit PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/src
)

target_link_libraries(TraceKit PRIVATE
    Qt6::Widgets
    Qt6::Core
    Qt6::Gui
    tracekitcore
    Qt6::Concurrent
)
