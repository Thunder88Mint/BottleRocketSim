cmake_minimum_required(VERSION 3.23)
project(CAEFinalProject LANGUAGES CXX VERSION 1.0.0)

find_package(Qt6 COMPONENTS Widgets Concurrent Gui OpenGLWidgets REQUIRED)
find_package(VTK REQUIRED)
find_package(GTest REQUIRED)

SET(CMAKE_INCLUDE_CURRENT_DIR ON)
SET(CMAKE_AUTOMOC ON)
SET(CMAKE_AUTOUIC ON)
SET(CMAKE_AUTORCC ON)


#Create Library
add_library(${PROJECT_NAME}_lib
    bottlerocketutility.hpp bottlerocketutility.cpp
    environment.hpp environment.cpp)
target_sources(${PROJECT_NAME}_lib
    PRIVATE
        simulation.cpp
        bottlerocket.cpp
    PUBLIC
        simulation.hpp
        irocket.h
        bottlerocket.hpp
)
target_compile_features(${PROJECT_NAME}_lib PRIVATE cxx_std_20)


#Create GUI
add_executable(${PROJECT_NAME})
target_sources(${PROJECT_NAME}
    PRIVATE
        main.cpp
        MainWindow.hpp
        MainWindow.cpp
        MainWindow.ui
        resources.qrc
        igraphics.h
        graphics2d.hpp
        graphics2d.cpp
        graphics3dvtk.hpp
        graphics3dvtk.cpp
)
target_compile_features(${PROJECT_NAME} PRIVATE cxx_std_20)

target_include_directories(${PROJECT_NAME}
    PRIVATE
    ${VTK_INCLUDE_DIRS}
)

target_link_libraries(${PROJECT_NAME}
    Qt6::Widgets
    Qt6::Gui
    Qt6::OpenGL
    ${VTK_LIBRARIES}
    ${PROJECT_NAME}_lib
)

#Create Library Unit tests
add_executable(${PROJECT_NAME}_lib_unittests)
target_sources(${PROJECT_NAME}_lib_unittests
    PRIVATE
        CAEFinalProject_lib_unittests.cpp
)
target_compile_features(${PROJECT_NAME}_lib_unittests PRIVATE cxx_std_20)
target_include_directories(${PROJECT_NAME}_lib_unittests
    PRIVATE
        "${GTEST_INCLUDE_DIRS}"
)

target_link_libraries(${PROJECT_NAME}_lib_unittests
    GTest::GTest
    GTest::Main
    ${PROJECT_NAME}_lib
)

