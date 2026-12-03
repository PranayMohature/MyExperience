cmake_minimum_required(VERSION 3.16)

project(ManualViewer VERSION 1.0 LANGUAGES CXX)
set(CMAKE_TOOLCHAIN_FILE "C:/vcpkg/scripts/buildsystems/vcpkg.cmake" CACHE STRING "Vcpkg toolchain file")

set(VCPKG_INSTALLED_DIR "C:/vcpkg/installed/x64-windows")
# Enable automatic Qt features
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find Qt packages
find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Pdf PdfWidgets Network)
message(STATUS "Setting up poppler-qt6 manually")

set(POPPLER_INCLUDE_DIRS
    "${VCPKG_INSTALLED_DIR}/include"
    "${VCPKG_INSTALLED_DIR}/include/poppler"
    "${VCPKG_INSTALLED_DIR}/include/poppler/qt6"
)

set(POPPLER_LIBRARIES
    "${VCPKG_INSTALLED_DIR}/lib/poppler-qt6.lib"
    "${VCPKG_INSTALLED_DIR}/lib/poppler-cpp.lib"
)

add_library(poppler-qt6 SHARED IMPORTED)
set_target_properties(poppler-qt6 PROPERTIES
    IMPORTED_LOCATION "${VCPKG_INSTALLED_DIR}/bin/poppler-qt6.dll"
    IMPORTED_IMPLIB "${VCPKG_INSTALLED_DIR}/lib/poppler-qt6.lib"
    INTERFACE_INCLUDE_DIRECTORIES "${POPPLER_INCLUDE_DIRS}"
)

# Set output directory
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin)

# Include directories
include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_BINARY_DIR}
    ${POPPLER_INCLUDE_DIRS}
)

# Source files
set(SOURCES
    src/main.cpp
    src/chapterhandler.cpp
    src/displaymanual.cpp
    src/handledocument.cpp
    src/handlesearch.cpp
    src/loadermanual.cpp
    src/mainwindow.cpp
    src/manualjsongenerator.cpp
    src/navigator.cpp
    src/pdfanalyzer.cpp
    src/pdfselectionhandler.cpp
    src/selectedmanual.cpp
    src/zoomselector.cpp
    src/searchresultdelegate.cpp
    src/popplerwrapper.cpp
    src/popplerrenderer.cpp
    src/pageselector.cpp
)

# Header files
set(HEADERS
    src/mainwindow.h
    src/chapterhandler.h
    src/displaymanual.h
    src/handledocument.h
    src/handlesearch.h
    src/loadermanual.h
    src/manualjsongenerator.h
    src/navigator.h
    src/pdfanalyzer.h
    src/pdfselectionhandler.h
    src/selectedmanual.h
    src/zoomselector.h
    src/searchresultdelegate.h
    src/popplerwrapper.h
    src/popplerrenderer.h
    src/pageselector.h
)

# UI files - point to correct path
set(FORMS
    src/mainwindow.ui
)

set(RESOURCES
    resources.qrc
)

# Create executable
add_executable(ManualViewer
    ${SOURCES}
    ${HEADERS}
    ${FORMS}
    ${RESOURCES}
)

# Set include directories - CRITICAL FIX
target_include_directories(ManualViewer PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_BINARY_DIR}  # For generated ui_*.h files
    ${POPPLER_INCLUDE_DIRS}
)

# Link Qt libraries
target_link_libraries(ManualViewer PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Pdf
    Qt6::PdfWidgets
    Qt6::Network
    poppler-qt6
)

# Windows-specific settings
if(WIN32)
    # Copy dependencies to bin directory
        add_custom_command(TARGET ManualViewer POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy
                "C:/vcpkg/installed/x64-windows/bin/poppler-qt6.dll"
                ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
            COMMAND ${CMAKE_COMMAND} -E copy
                "C:/vcpkg/installed/x64-windows/bin/poppler-cpp.dll"
                ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
            COMMAND ${CMAKE_COMMAND} -E copy
                "C:/vcpkg/installed/x64-windows/bin/freetype.dll"
                ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
            COMMAND ${CMAKE_COMMAND} -E copy
                "C:/vcpkg/installed/x64-windows/bin/zlib1.dll"
                ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
            COMMENT "Copying Poppler DLLs to bin directory"
        )
    # Add static linking flag
    set_target_properties(ManualViewer PROPERTIES
        WIN32_EXECUTABLE TRUE
        LINK_FLAGS "/SUBSYSTEM:WINDOWS"
    )

    # Copy config.json to bin directory
    add_custom_command(TARGET ManualViewer POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy
            ${CMAKE_SOURCE_DIR}/config.json
            ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/config.json
        COMMENT "Copying config.json to bin directory"
    )

    # Copy manuals directory to bin directory
    add_custom_command(TARGET ManualViewer POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E remove_directory ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/manuals
        COMMAND ${CMAKE_COMMAND} -E make_directory ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/manuals
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/manuals
            ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/manuals
        COMMENT "Copying manuals directory to bin directory"
    )

    if(EXISTS "${CMAKE_SOURCE_DIR}/app_icon.rc")
        target_sources(ManualViewer PRIVATE ${CMAKE_SOURCE_DIR}/app_icon.rc)
    endif()

endif()

# For Qt6 finalization
qt_finalize_executable(ManualViewer)
