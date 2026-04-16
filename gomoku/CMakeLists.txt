cmake_minimum_required(VERSION 3.16)

project(gomoku VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# 查找 Qt6
find_package(Qt6 REQUIRED COMPONENTS Widgets)

# 源文件
set(SOURCES
    src/main.cpp
    src/mainwindow.cpp
    src/gameboard.cpp
    src/gamecontroller.cpp
    src/gamelogic.cpp
    src/aiplayer.cpp
    src/controlpanel.cpp
    src/gamepersistence.cpp
    src/statspanel.cpp
)

# 头文件
set(HEADERS
    src/mainwindow.h
    src/gameboard.h
    src/gamecontroller.h
    src/gamelogic.h
    src/aiplayer.h
    src/controlpanel.h
    src/types.h
    src/gamepersistence.h
    src/statspanel.h
)

# 创建可执行文件
add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

# 链接 Qt 库
target_link_libraries(${PROJECT_NAME} PRIVATE Qt6::Widgets)

# Windows 特定设置
if(WIN32)
    set_target_properties(${PROJECT_NAME} PROPERTIES
        WIN32_EXECUTABLE TRUE
    )
endif()

# macOS 特定设置
if(APPLE)
    set_target_properties(${PROJECT_NAME} PROPERTIES
        MACOSX_BUNDLE TRUE
        MACOSX_BUNDLE_GUI_IDENTIFIER "com.gomoku.game"
        MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
        MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    )
endif()
