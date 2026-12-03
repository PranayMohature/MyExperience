@echo off
setlocal enabledelayedexpansion

:: Default paths (can be overridden)
set "PROJECT_ROOT=%~dp0"
set "BUILD_DIR=%PROJECT_ROOT%build"
set "BIN_DIR=%PROJECT_ROOT%bin"
set "SRC_DIR=%PROJECT_ROOT%src"

:: Define available Qt kits
set "KIT_COUNT=0"

:: Kit 1: Qt 5.6.3 (32-bit, MinGW 4.9.2)
set /a "KIT_COUNT+=1"
set "KIT_1_NAME=Qt 5.6.X (32-bit)"
set "KIT_1_QTPATH=C:\Qt\Qt5.6.3\5.6.3\mingw49_32"
set "KIT_1_MINGW=C:\Qt\Tools\mingw492_32\bin"
set "KIT_1_GENERATOR=MinGW Makefiles"
set "KIT_1_COMPILER=g++"
set "KIT_1_MAKE=mingw32-make.exe"
set "KIT_1_CMAKE_PREFIX=!KIT_1_QTPATH!"
set "KIT_1_Qt5_DIR=!KIT_1_QTPATH!\lib\cmake\Qt5"

:: Kit 2: Qt 5.15.2 (32-bit, MinGW 8.1)
set /a "KIT_COUNT+=1"
set "KIT_2_NAME=Qt 5.15.X (32-bit)"
set "KIT_2_QTPATH=C:\Qt\5.15.2\mingw81_32"
set "KIT_2_MINGW=C:\Qt\Tools\mingw810_32\bin"
set "KIT_2_GENERATOR=MinGW Makefiles"
set "KIT_2_COMPILER=g++"
set "KIT_2_MAKE=mingw32-make.exe"
set "KIT_2_CMAKE_PREFIX=!KIT_2_QTPATH!"
set "KIT_2_Qt5_DIR=!KIT_2_QTPATH!\lib\cmake\Qt5"

:: Kit 3: Qt 5.15.2 (64-bit, MinGW 8.1)
set /a "KIT_COUNT+=1"
set "KIT_3_NAME=Qt 5.15.X (64-bit)"
set "KIT_3_QTPATH=C:\Qt\5.15.2\mingw81_64"
set "KIT_3_MINGW=C:\Qt\Tools\mingw810_64\bin"
set "KIT_3_GENERATOR=MinGW Makefiles"
set "KIT_3_COMPILER=g++"
set "KIT_3_MAKE=mingw32-make.exe"
set "KIT_3_CMAKE_PREFIX=!KIT_3_QTPATH!"
set "KIT_3_Qt5_DIR=!KIT_3_QTPATH!\lib\cmake\Qt5"

:: Kit 4: Qt 6.7.3 (64-bit, MinGW 11.2.0) - REPLACED WITH MINGW
set /a "KIT_COUNT+=1"
set "KIT_4_NAME=Qt 6.7.X (64-bit)"
set "KIT_4_QTPATH=C:\Qt\6.7.3\mingw_64"
set "KIT_4_MINGW=C:\Qt\Tools\mingw1120_64\bin"
set "KIT_4_GENERATOR=MinGW Makefiles"
set "KIT_4_COMPILER=g++"
set "KIT_4_MAKE=mingw32-make.exe"
set "KIT_4_CMAKE_PREFIX=!KIT_4_QTPATH!"
set "KIT_4_Qt6_DIR=!KIT_4_QTPATH!\lib\cmake\Qt6"

cls
echo ========================================
echo    VERSION CHECKER MULTI-QT BUILDER
echo ========================================
echo.
echo Available Qt Kits:
echo.

for /l %%i in (1,1,%KIT_COUNT%) do (
    echo   %%i. !KIT_%%i_NAME!
)

echo.
echo   C. Custom Path (Enter manually)
echo.
set /p "KIT_SELECTION=Select Qt kit (1-%KIT_COUNT% or C for custom): "

if /i "!KIT_SELECTION!"=="C" (
    goto :custom_path
)

:: Validate selection is a number
echo !KIT_SELECTION!| findstr /r "^[1-%KIT_COUNT%]$" >nul
if errorlevel 1 (
    echo Invalid selection!
    pause
    exit /b 1
)

:: Set variables based on selection
set "SELECTED_KIT=!KIT_%KIT_SELECTION%_NAME!"
set "QTPATH=!KIT_%KIT_SELECTION%_QTPATH!"
set "GENERATOR=!KIT_%KIT_SELECTION%_GENERATOR!"
set "CMAKE_PREFIX=!KIT_%KIT_SELECTION%_CMAKE_PREFIX!"

:: All kits are now MinGW
set "BUILD_TYPE=mingw"
set "MINGW_PATH=!KIT_%KIT_SELECTION%_MINGW!"
set "COMPILER=!KIT_%KIT_SELECTION%_COMPILER!"
set "MAKE_PROGRAM=!KIT_%KIT_SELECTION%_MAKE!"

:: Check Qt version for proper CMake config
if "!KIT_%KIT_SELECTION%_Qt6_DIR!"=="" (
    set "Qt5_DIR=!KIT_%KIT_SELECTION%_Qt5_DIR!"
    set "QT_VERSION=5"
) else (
    set "Qt6_DIR=!KIT_%KIT_SELECTION%_Qt6_DIR!"
    set "QT_VERSION=6"
)

goto :build_start

:custom_path
echo.
echo ===== Custom Qt Path Configuration =====
echo.
set /p "QTPATH=Enter Qt path (e.g., C:\Qt\6.7.3\mingw_64): "
set /p "MINGW_PATH=Enter MinGW bin path (e.g., C:\Qt\Tools\mingw1120_64\bin): "
set /p "QT_VERSION=Qt version (5 or 6): "

set "GENERATOR=MinGW Makefiles"
set "COMPILER=g++"
set "MAKE_PROGRAM=mingw32-make.exe"
set "BUILD_TYPE=mingw"
set "CMAKE_PREFIX=!QTPATH!"

if "!QT_VERSION!"=="5" (
    set "Qt5_DIR=!QTPATH!\lib\cmake\Qt5"
) else if "!QT_VERSION!"=="6" (
    set "Qt6_DIR=!QTPATH!\lib\cmake\Qt6"
) else (
    echo Invalid Qt version!
    pause
    exit /b 1
)

set "SELECTED_KIT=Custom Path (Qt !QT_VERSION!)"

:build_start
echo.
echo ========================================
echo Building with: !SELECTED_KIT!
echo ========================================
echo.

:: Check Qt existence
if not exist "!QTPATH!\bin\qmake.exe" (
    if not exist "!QTPATH!\bin\qmake6.exe" (
        echo ERROR: Qt not found at !QTPATH!
        echo Please check the Qt installation path
        pause
        exit /b 1
    )
)

:: Check MinGW existence
if not exist "!MINGW_PATH!\!COMPILER!.exe" (
    echo ERROR: MinGW compiler not found at !MINGW_PATH!
    echo.
    echo Please check if MinGW is installed at:
    echo !MINGW_PATH!
    echo.
    echo Common MinGW paths for Qt 6.7:
    echo - C:\Qt\Tools\mingw1120_64\bin
    echo - C:\Qt\Tools\mingw1310_64\bin
    pause
    exit /b 1
)

echo Using MinGW from: !MINGW_PATH!
echo Using Qt from: !QTPATH!
echo Qt Version: !QT_VERSION!
echo.

:: Set environment
set "PATH=!MINGW_PATH!;!QTPATH!\bin;%PATH%"
set "QTDIR=!QTPATH!"

:: Verify tools
echo Checking tools...
"!MINGW_PATH!\!COMPILER!.exe" --version
if errorlevel 1 (
    echo ERROR: Compiler check failed!
    pause
    exit /b 1
)

echo.
if exist "!QTPATH!\bin\qmake.exe" (
    "!QTPATH!\bin\qmake.exe" --version
) else if exist "!QTPATH!\bin\qmake6.exe" (
    "!QTPATH!\bin\qmake6.exe" --version
)
if errorlevel 1 (
    echo ERROR: qmake not found!
    pause
    exit /b 1
)

echo.
cmake --version
if errorlevel 1 (
    echo ERROR: CMake not found! Please install CMake and add to PATH.
    pause
    exit /b 1
)
echo.

:: Clean and create directories
if exist "%BUILD_DIR%" rmdir /s /q "%BUILD_DIR%"
mkdir "%BUILD_DIR%"
mkdir "%BIN_DIR%" 2>nul

echo ========================================
echo Building VersionCheckerLib...
echo ========================================
cd "%BUILD_DIR%"

:: Configure library with appropriate CMake options based on Qt version
echo Configuring library with CMake...
if "!QT_VERSION!"=="5" (
    cmake -G "!GENERATOR!" ^
          -DCMAKE_BUILD_TYPE=Release ^
          -DCMAKE_CXX_STANDARD=11 ^
          -DCMAKE_CXX_STANDARD_REQUIRED=ON ^
          -DCMAKE_CXX_COMPILER="!MINGW_PATH!\!COMPILER!.exe" ^
          -DCMAKE_C_COMPILER="!MINGW_PATH!\gcc.exe" ^
          -DCMAKE_MAKE_PROGRAM="!MINGW_PATH!\!MAKE_PROGRAM!" ^
          -DCMAKE_PREFIX_PATH="!CMAKE_PREFIX!" ^
          -DQt5_DIR="!Qt5_DIR!" ^
          "%SRC_DIR%\library"
) else (
    cmake -G "!GENERATOR!" ^
          -DCMAKE_BUILD_TYPE=Release ^
          -DCMAKE_CXX_STANDARD=17 ^
          -DCMAKE_CXX_STANDARD_REQUIRED=ON ^
          -DCMAKE_CXX_COMPILER="!MINGW_PATH!\!COMPILER!.exe" ^
          -DCMAKE_C_COMPILER="!MINGW_PATH!\gcc.exe" ^
          -DCMAKE_MAKE_PROGRAM="!MINGW_PATH!\!MAKE_PROGRAM!" ^
          -DCMAKE_PREFIX_PATH="!CMAKE_PREFIX!" ^
          -DQt6_DIR="!Qt6_DIR!" ^
          "%SRC_DIR%\library"
)

if errorlevel 1 (
    echo CMake configuration failed!
    echo.
    echo Check the error messages above for details.
    pause
    exit /b 1
)

echo CMake configuration successful! Building library...
cmake --build . --config Release --target VersionCheckerLib

if errorlevel 1 (
    echo Library build failed!
    pause
    exit /b 1
)

echo ✓ VersionCheckerLib built successfully!

:: Copy library to bin directory
if exist "%BUILD_DIR%\libVersionCheckerLib.a" (
    copy /y "%BUILD_DIR%\libVersionCheckerLib.a" "%BIN_DIR%\" >nul
    echo Library copied to bin directory
)
if exist "%BUILD_DIR%\*.dll" (
    copy /y "%BUILD_DIR%\*.dll" "%BIN_DIR%\" >nul
)
if exist "%BUILD_DIR%\*.lib" (
    copy /y "%BUILD_DIR%\*.lib" "%BIN_DIR%\" >nul
)

echo ========================================
echo Building SoftwareVersionSystem...
echo ========================================
cd "%BUILD_DIR%"
del /q * 2>nul

:: Configure application with appropriate CMake options based on Qt version
echo Configuring application with CMake...
if "!QT_VERSION!"=="5" (
    cmake -G "!GENERATOR!" ^
          -DCMAKE_BUILD_TYPE=Release ^
          -DCMAKE_CXX_STANDARD=11 ^
          -DCMAKE_CXX_STANDARD_REQUIRED=ON ^
          -DCMAKE_CXX_COMPILER="!MINGW_PATH!\!COMPILER!.exe" ^
          -DCMAKE_C_COMPILER="!MINGW_PATH!\gcc.exe" ^
          -DCMAKE_MAKE_PROGRAM="!MINGW_PATH!\!MAKE_PROGRAM!" ^
          -DCMAKE_PREFIX_PATH="!CMAKE_PREFIX!" ^
          -DQt5_DIR="!Qt5_DIR!" ^
          "%SRC_DIR%\app"
) else (
    cmake -G "!GENERATOR!" ^
          -DCMAKE_BUILD_TYPE=Release ^
          -DCMAKE_CXX_STANDARD=17 ^
          -DCMAKE_CXX_STANDARD_REQUIRED=ON ^
          -DCMAKE_CXX_COMPILER="!MINGW_PATH!\!COMPILER!.exe" ^
          -DCMAKE_C_COMPILER="!MINGW_PATH!\gcc.exe" ^
          -DCMAKE_MAKE_PROGRAM="!MINGW_PATH!\!MAKE_PROGRAM!" ^
          -DCMAKE_PREFIX_PATH="!CMAKE_PREFIX!" ^
          -DQt6_DIR="!Qt6_DIR!" ^
          "%SRC_DIR%\app"
)

if errorlevel 1 (
    echo CMake configuration failed for application!
    echo.
    echo Check the error messages above for details.
    pause     
    exit /b 1
)

echo CMake configuration successful! Building application...
cmake --build . --config Release --target SoftwareVersionSystem

if errorlevel 1 (
    echo Application build failed!
    pause
    exit /b 1
)

echo ✓ SoftwareVersionSystem built successfully!

:: Copy application to bin directory
if exist "%BUILD_DIR%\SoftwareVersionSystem.exe" (
    copy /y "%BUILD_DIR%\SoftwareVersionSystem.exe" "%BIN_DIR%\" >nul
    echo Application copied to bin directory
) else (
    echo Warning: SoftwareVersionSystem.exe not found in build directory
    dir "%BUILD_DIR%"
)

if exist "%BUILD_DIR%\*.dll" (
    copy /y "%BUILD_DIR%\*.dll" "%BIN_DIR%\" >nul
)

echo.
echo ========================================
echo BUILD COMPLETED SUCCESSFULLY!
echo ========================================
echo Kit: !SELECTED_KIT!
echo Output files in: %BIN_DIR%
echo.
if exist "%BIN_DIR%" (
    dir "%BIN_DIR%\*.*"
) else (
    echo Bin directory not found!
)

:: Create a build info file
echo Build Information > "%BIN_DIR%\build_info.txt"
echo ================= >> "%BIN_DIR%\build_info.txt"
echo Date: %date% %time% >> "%BIN_DIR%\build_info.txt"
echo Kit: !SELECTED_KIT! >> "%BIN_DIR%\build_info.txt"
echo Qt Version: !QT_VERSION! >> "%BIN_DIR%\build_info.txt"
echo.
echo Build info saved to %BIN_DIR%\build_info.txt

pause