cmake_minimum_required(VERSION 3.5)
project(SoftwareVersionSystem VERSION 1.0.0 LANGUAGES CXX)

# Detect Qt version and set appropriate C++ standard
if(Qt5Core_VERSION VERSION_LESS 5.9.0)
    set(CMAKE_CXX_STANDARD 11)
    message(STATUS "Using C++11 for Qt ${Qt5Core_VERSION}")
else()
    set(CMAKE_CXX_STANDARD 17)
    message(STATUS "Using C++17 for Qt ${Qt5Core_VERSION}")
endif()
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Qt auto features
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

# Find Qt components
find_package(Qt5 COMPONENTS Widgets Network Core REQUIRED)

# Define paths
set(LIB_DIR ${CMAKE_SOURCE_DIR}/../../bin)
set(VERSION_CHECKER_LIB ${LIB_DIR}/libVersionCheckerLib.a)


# Set application sources
set(APP_SOURCES
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    ${RESOURCES}
)

# Create executable
add_executable(SoftwareVersionSystem ${APP_SOURCES})

# Link directly to the static library file AND Qt libraries
target_link_libraries(SoftwareVersionSystem
    PRIVATE
        ${VERSION_CHECKER_LIB}
        Qt5::Core
        Qt5::Network
        Qt5::Widgets
)

# Set output directory to bin folder
set_target_properties(SoftwareVersionSystem PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${LIB_DIR}
)

# Include directories
target_include_directories(SoftwareVersionSystem PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/../library
)
