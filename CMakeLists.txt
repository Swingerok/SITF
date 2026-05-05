cmake_minimum_required(VERSION 3.5)

project(The_SITF VERSION 0.1 LANGUAGES CXX)

set(CMAKE_INCLUDE_CURRENT_DIR ON)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 COMPONENTS Widgets REQUIRED)
find_package(Qt${QT_VERSION_MAJOR} COMPONENTS Widgets REQUIRED)


set(PROJECT_SOURCES
        main.cpp
        resources.qrc
        mainwindow.cpp
        mainwindow.h
        mainwindow.ui
        object.cpp
        object.h
        unit.cpp
        unit.h
        wise.cpp
        wise.h
        camera.h
        map.cpp
        map.h
        hand.cpp
        hand.h
        scene.cpp
        scene.h
        enemy.cpp
        enemy.h
        fireball.cpp
        fireball.h
        bullet.cpp
        bullet.h
        diflector.cpp
        diflector.h
        commonenemy.cpp
        commonenemy.h
        tempitem.cpp
        tempitem.h
        weakenemy.cpp
        weakenemy.h
        strongenemy.cpp
        strongenemy.h
        level.cpp
        level.h
        level.ui
        training.cpp
        training.h
        training.ui
        boss.cpp
        boss.h
        segment.cpp
        segment.h
        bosslevel.cpp
        bosslevel.h
        practice.cpp
        practice.h
        hpbar.cpp
        hpbar.h
        bulletparams.cpp
        bulletparams.h
        spriteitem.cpp
        spriteitem.h
        camera.h

)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(The_SITF
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
    )
# Define target properties for Android with Qt 6 as:
#    set_property(TARGET The_SITF APPEND PROPERTY QT_ANDROID_PACKAGE_SOURCE_DIR
#                 ${CMAKE_CURRENT_SOURCE_DIR}/android)
# For more information, see https://doc.qt.io/qt-6/qt-add-executable.html#target-creation
else()
    if(ANDROID)
        add_library(The_SITF SHARED
            ${PROJECT_SOURCES}
        )
# Define properties for Android with Qt 5 after find_package() calls as:
#    set(ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/android")
    else()
        add_executable(The_SITF
            ${PROJECT_SOURCES}
        )
    endif()
endif()

target_link_libraries(The_SITF PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)

set_target_properties(The_SITF PROPERTIES
    MACOSX_BUNDLE_GUI_IDENTIFIER my.example.com
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(The_SITF)
endif()
