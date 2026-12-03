cmake_minimum_required(VERSION 3.10)

project(ftpServer)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_INCLUDE_CURRENT_DIR ON)
set(CMAKE_AUTOMOC ON)

set(CMAKE_PREFIX_PATH "C:/Qt/5.6.3/mingw492_32")
set(CMAKE_C_COMPILER "C:/Qt/Qt5.6.3/Tools/mingw492_32/bin/gcc.exe")
set(CMAKE_CXX_COMPILER "C:/Qt/Qt5.6.3/Tools/mingw492_32/bin/g++.exe")

find_package(Qt5Core REQUIRED)
find_package(Qt5Network REQUIRED)


set(SOURCES
    src/main.cpp
    src/ftpServer.cpp
)

set(HEADERS
    src/ftpServer.h
)

# Include directories
include_directories(src)
add_executable(ftpServer ${SOURCES} ${HEADERS})

# Link Qt libraries
target_link_libraries(ftpServer Qt5::Core Qt5::Network)