cmake_minimum_required(VERSION 3.16)

project(TankTurbulence VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)  # 开启资源文件自动编译

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets Network LinguistTools Multimedia)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets Network LinguistTools Multimedia)

set(TS_FILES TankTurbulence_zh_CN.ts)

# 定义资源文件（新增）
set(RESOURCE_FILES resource.qrc)

set(PROJECT_SOURCES
        main.cpp
        mainwindow.cpp
        mainwindow.h
        mainwindow.ui
        ${TS_FILES}
)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(TankTurbulence
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
        # 游戏模块源文件
        mainmenu.h
        mainmenu.cpp
        tankselection.cpp
        tankselection.h
        gameshop.cpp
        gameshop.h
        leaderboard.h
        leaderboard.cpp
        tank.h
        tank.cpp
        bullet.h
        bullet.cpp
        wall.h
        wall.cpp
        gameinterface.h
        gameinterface.cpp
        explosion.h
        explosion.cpp
        GenerateMap.hpp
        ${RESOURCE_FILES}
        patternselect.h
        patternselect.cpp  # 引入资源文件（新增）
        doubleIDinput.cpp
        doubleIDinput.h
        singleIDinput.cpp
        singleIDinput.h

    )

    # 生成翻译文件（新增）
    qt_create_translation(QM_FILES ${CMAKE_SOURCE_DIR} ${TS_FILES})

    # 处理资源文件（新增）
    qt_add_resources(TankTurbulence "resources" PREFIX "/" FILES ${RESOURCE_FILES})
    qt_finalize_executable(TankTurbulence)
else()
    if(ANDROID)
        add_library(TankTurbulence SHARED
            ${PROJECT_SOURCES}
            ${RESOURCE_FILES}  # 引入资源文件（新增）
        )
    else()
        add_executable(TankTurbulence
            ${PROJECT_SOURCES}
            ${RESOURCE_FILES}  # 引入资源文件（新增）
        )
    endif()

    # Qt5 翻译文件处理（新增）
    qt5_create_translation(QM_FILES ${CMAKE_SOURCE_DIR} ${TS_FILES})
endif()

target_link_libraries(TankTurbulence PRIVATE Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Network Qt${QT_VERSION_MAJOR}::Multimedia)

# 平台相关配置（保持不变）
if(${QT_VERSION} VERSION_LESS 6.1.0)
  set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.TankTurbulence)
endif()
set_target_properties(TankTurbulence PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS TankTurbulence
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
