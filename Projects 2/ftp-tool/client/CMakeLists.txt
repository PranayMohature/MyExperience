cmake_minimum_required(VERSION 3.10)

project(ftpClient)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_INCLUDE_CURRENT_DIR ON)


set(CMAKE_PREFIX_PATH "C:/Qt/5.6.3/mingw492_32")
set(CMAKE_C_COMPILER "C:/Qt/Qt5.6.3/Tools/mingw492_32/bin/gcc.exe")
set(CMAKE_CXX_COMPILER "C:/Qt/Qt5.6.3/Tools/mingw492_32/bin/g++.exe")

# Find Qt5 packages
find_package(Qt5Widgets REQUIRED)
find_package(Qt5Core REQUIRED)
find_package(Qt5 REQUIRED COMPONENTS Core Network)
# Source and header files
set(SOURCES
    src/main.cpp
    src/ftpClient.cpp
)

set(HEADERS
    src/ftpClient.h
)

qt5_wrap_cpp(MOC_SOURCES ${HEADERS})

# Add executable 
add_executable(ftpClient ${SOURCES} ${MOC_SOURCES})

# Include directories
target_include_directories(ftpClient PRIVATE src)

# Link Qt libraries
target_link_libraries(ftpClient Qt5::Widgets Qt5::Core Qt5::Network)
