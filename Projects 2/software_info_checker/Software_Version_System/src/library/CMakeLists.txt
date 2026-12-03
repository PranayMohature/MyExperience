cmake_minimum_required(VERSION 3.5)
project(VersionCheckerLib VERSION 1.0.0 LANGUAGES CXX)

# C++ standard
if(Qt5Core_VERSION VERSION_LESS 5.9.0)
    set(CMAKE_CXX_STANDARD 11)
    message(STATUS "Using C++11 for Qt ${Qt5Core_VERSION}")
else()
    set(CMAKE_CXX_STANDARD 17)
    message(STATUS "Using C++17 for Qt ${Qt5Core_VERSION}")
endif()

set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Qt auto-features
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)


# Qt  –  LinguistTools needed for qt5_add_translation
find_package(Qt5 COMPONENTS Core Network Widgets LinguistTools REQUIRED)

set(LIB_RESOURCES
    encryption-config.qrc
)

# Library sources
set(LIB_SOURCES
    versionchecker.cpp
    versionchecker.h
    encryptionhandler.h
    encryptionhandler.cpp
    versionqueryapi.cpp
    versionqueryapi.h
    queryresult.h
    versionpopupdialog.h
    versionpopupdialog.cpp
    translationhelper.h
)

set(TS_DIR "${CMAKE_CURRENT_SOURCE_DIR}/translations")

set(TS_FILES
    "${TS_DIR}/version_checker_en.ts"
    "${TS_DIR}/version_checker_zh_CN.ts"
    "${TS_DIR}/version_checker_zh_TW.ts"
    "${TS_DIR}/version_checker_fr.ts"
)

qt5_add_translation(QM_FILES ${TS_FILES})

# ── Make .qm files
add_custom_target(VersionCheckerTranslations ALL DEPENDS ${QM_FILES})

# ── Copy every .qm to bin/
foreach(QM_FILE ${QM_FILES})
    get_filename_component(QM_NAME "${QM_FILE}" NAME)
    add_custom_command(
        TARGET  VersionCheckerTranslations POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${QM_FILE}"
                "${CMAKE_SOURCE_DIR}/../../bin/${QM_NAME}"
        COMMENT "Copying ${QM_NAME} → bin/"
    )
endforeach()

# ---------------------------------------------------------------------------
# HOW TO UPDATE .ts FILES WHEN YOU ADD NEW tr() STRINGS
# ---------------------------------------------------------------------------
# Do NOT switch back to qt5_create_translation in the CMakeLists.
# Instead, run lupdate MANUALLY from the Qt Creator terminal:
#
#   lupdate ../library -ts translations/version_checker_en.ts \
#                          translations/version_checker_zh_CN.ts \
#                          translations/version_checker_zh_TW.ts \
#                          translations/version_checker_fr.ts
#
# This adds new source strings to the .ts files as "unfinished" entries
# WITHOUT wiping existing translations.  Then open the .ts files in
# Qt Linguist to fill in the new strings and save.
# Then rebuild normally — qt5_add_translation will pick up the changes.
# ---------------------------------------------------------------------------


# Static library

add_library(VersionCheckerLib STATIC ${LIB_SOURCES} ${LIB_RESOURCES})
add_dependencies(VersionCheckerLib VersionCheckerTranslations)

target_link_libraries(VersionCheckerLib PUBLIC
    Qt5::Widgets
    Qt5::Core
    Qt5::Network
)

set_target_properties(VersionCheckerLib PROPERTIES
    ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/../../bin
    LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/../../bin
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/../../bin
    POSITION_INDEPENDENT_CODE ON
)

target_include_directories(VersionCheckerLib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

message(STATUS "VersionCheckerLib: translations → ${QM_FILES}")
