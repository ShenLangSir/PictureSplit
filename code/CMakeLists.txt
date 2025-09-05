cmake_minimum_required(VERSION 3.1.0)
project(PictureSplit VERSION "1.0.0.0")

include_directories("${PictureSplit_BINARY_DIR}")
set(CMAKE_INCLUDE_CURRENT_DIR ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_CXX_STANDARD 14)

set(CMAKE_LIBRARY_OUTPUT_DIRECTORY_RELEASE ${PROJECT_SOURCE_DIR}/lib)

if(WIN32)
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_DEBUG ${PROJECT_SOURCE_DIR}/bin/win32/Debug)
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE ${PROJECT_SOURCE_DIR}/bin/win32/Release)
elseif(UNIX)
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_DEBUG ${PROJECT_SOURCE_DIR}/bin/unix/Debug)
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE ${PROJECT_SOURCE_DIR}/bin/unix/Release)
else()
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_DEBUG ${PROJECT_SOURCE_DIR}/bin/Debug)
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE ${PROJECT_SOURCE_DIR}/bin/Release)
endif()

if(WIN32)
elseif(UNIX)
    option(BUILD_PACK "Build Pack Programs" OFF)
    if(APPLE)
        set(Qt5_DIR "/Users/arteryflow/Qt5.12.1/5.12.1/clang_64/lib/cmake/Qt5")
    else()
        set(Qt5_DIR "/home/arteryflow/Qt5.11.3/5.11.3/gcc_64/lib/cmake/Qt5")
    endif()
endif()

find_package(Qt5 REQUIRED COMPONENTS Core Gui Widgets Multimedia MultimediaWidgets Concurrent)

set(Resource
    resources/resource.qrc
)

file(GLOB_RECURSE App
    ${PictureSplit_SOURCE_DIR}/App/*.cpp
    ${PictureSplit_SOURCE_DIR}/App/*.h
    ${PictureSplit_SOURCE_DIR}/App/*.ui
)

set(Source
    ${App}
    ${Resource}
)

add_definitions(-DQT_MESSAGELOGCONTEXT)

if(WIN32)
    add_executable(${PROJECT_NAME} WIN32 ${Source} main.cpp)
else()
    add_executable(${PROJECT_NAME} MACOSX_BUNDLE ${Source} main.cpp)
endif()

target_link_libraries(${PROJECT_NAME}
    Qt5::Core
    Qt5::Gui
    Qt5::Widgets
    Qt5::Multimedia
    Qt5::MultimediaWidgets
    Qt5::Concurrent
)

find_program(CCACHE_FOUND ccache)
if(CCACHE_FOUND)
    set_property(GLOBAL PROPERTY RULE_LAUNCH_COMPILE ccache)
    set_property(GLOBAL PROPERTY RULE_LAUNCH_LINK ccache)
endif()
