@echo off
setlocal EnableDelayedExpansion

set PROJECT_ROOT=%~dp0
set BIN_DIR=%PROJECT_ROOT%bin
set DEPLOY_DIR=%PROJECT_ROOT%deployed
set ZIP_NAME=SoftwareVersionSystem_v2.0.3.zip

:: Qt installation paths (adjust these to match your setup)
set QT5_DIR=C:\Qt\5.15.2\mingw81_32

:: Detect which Qt version is being used
set QT_DIR=
if exist "%QT6_DIR%\bin\windeployqt.exe" (
    set QT_DIR=%QT6_DIR%
) else if exist "%QT5_DIR%\bin\windeployqt.exe" (
    set QT_DIR=%QT5_DIR%
)

:: MinGW paths
if exist "C:\Qt\Tools\mingw810_32\bin\g++.exe" (
    set "MINGW_BIN=C:\Qt\Tools\mingw810_32\bin"
) else if exist "C:\Qt\Tools\mingw1120_64\bin\g++.exe" (
    set "MINGW_BIN=C:\Qt\Tools\mingw1120_64\bin"
) else if exist "%QT_DIR%\bin\g++.exe" (
    set "MINGW_BIN=%QT_DIR%\bin"
)

:: Check if required tools are available
if not defined QT_DIR (
    echo ERROR: Qt directory not found!
    echo Please adjust QT5_DIR or QT6_DIR variables in this script
    echo Current Qt5 path: %QT5_DIR%
    echo Current Qt6 path: %QT6_DIR%
    pause
    exit /b 1
)

if not defined MINGW_BIN (
    echo ERROR: MinGW not found!
    echo Please install MinGW via Qt Maintenance Tool
    pause
    exit /b 1
)

echo ========================================
echo Software Version System - Deployment
echo ========================================
echo Project Root: %PROJECT_ROOT%
echo Qt Directory: %QT_DIR%
echo MinGW Bin: %MINGW_BIN%
echo.

:: Check if executable exists
if not exist "%BIN_DIR%\SoftwareVersionSystem.exe" (
    echo ERROR: Executable not found in bin directory!
    echo Please build the project first
    echo Expected: %BIN_DIR%\Software_Version_System.exe
    pause
    exit /b 1
)

:: Check if static library exists (for verification)
if not exist "%BIN_DIR%\libVersionCheckerLib.a" (
    echo WARNING: Static library not found in bin directory!
    echo Expected: %BIN_DIR%\libVersionCheckerLib.a
    echo The executable may not function properly without it.
    echo.
)

:: Check if config.ini exists (for verification)
if not exist "%BIN_DIR%\config.ini" (
    echo WARNING: config.ini not found in bin directory!
    echo Expected: %BIN_DIR%\config.ini
    echo The executable may not function properly without it.
    echo.
)

:: Clean and create deploy directory
echo Cleaning deploy directory...
rmdir /s /q "%DEPLOY_DIR%" 2>nul
mkdir "%DEPLOY_DIR%"

:: Copy application executable
echo Copying application files...
copy "%BIN_DIR%\SoftwareVersionSystem.exe" "%DEPLOY_DIR%\"
:: Copy config.ini (required for the key validation)
if exist  "%BIN_DIR%\config.ini" (
    echo Copying config.ini...
    copy "%BIN_DIR%\config.ini" "%DEPLOY_DIR%\"
)

:: Copy static library (required for the executable)
if exist "%BIN_DIR%\libVersionCheckerLib.a" (
    echo Copying static library...
    copy "%BIN_DIR%\libVersionCheckerLib.a" "%DEPLOY_DIR%\"
)

:: Copy admin - application executable
echo Copying admin - application files...
copy "%BIN_DIR%\VersionManagerAdmin.exe" "%DEPLOY_DIR%\"
:: Copy VersionManagerAdmin.exe (required for the admin-tool)
if exist  "%BIN_DIR%\VersionManagerAdmin.exe" (
    echo Copying VersionManagerAdmin.exe...
    copy "%BIN_DIR%\VersionManagerAdmin.exe" "%DEPLOY_DIR%\"
)

echo Copying language files ...
:: Copy all .qm Files (required for Language select)
if exist "%BIN_DIR%\version_checker_en.qm" (
    copy "%BIN_DIR%\version_checker_en.qm" "%DEPLOY_DIR%\"
)

if exist "%BIN_DIR%\version_checker_fr.qm" (
    copy "%BIN_DIR%\version_checker_fr.qm" "%DEPLOY_DIR%\"
)

if exist "%BIN_DIR%\version_checker_zh_TW.qm" (
    copy "%BIN_DIR%\version_checker_zh_TW.qm" "%DEPLOY_DIR%\"
)

if exist "%BIN_DIR%\version_checker_zh_CN.qm" (
    copy "%BIN_DIR%\version_checker_zh_CN.qm" "%DEPLOY_DIR%\"
)


:: Copy any other required files from bin directory
if exist "%BIN_DIR%\*.dll" copy "%BIN_DIR%\*.dll" "%DEPLOY_DIR%\"
if exist "%BIN_DIR%\*.json" copy "%BIN_DIR%\*.json" "%DEPLOY_DIR%\"
if exist "%BIN_DIR%\*.config" copy "%BIN_DIR%\*.config" "%DEPLOY_DIR%\"

:: Qt deployment
echo Running Qt deployment...
"%QT_DIR%\bin\windeployqt.exe" --verbose --release --no-translations --no-compiler-runtime "%DEPLOY_DIR%\SoftwareVersionSystem.exe"

:: Manually copy essential Qt DLLs if windeployqt missed them
echo Copying essential Qt DLLs...
copy "%QT_DIR%\bin\Qt5Core.dll" "%DEPLOY_DIR%\"
copy "%QT_DIR%\bin\Qt5Gui.dll" "%DEPLOY_DIR%\"
copy "%QT_DIR%\bin\Qt5Widgets.dll" "%DEPLOY_DIR%\"
copy "%QT_DIR%\bin\Qt5Network.dll" "%DEPLOY_DIR%\"

:: Copy MinGW libraries
echo Copying MinGW libraries...
for %%d in (
    libgcc_s_dw2-1.dll
    libstdc++-6.dll
    libwinpthread-1.dll
) do if exist "%MINGW_BIN%\%%d" copy "%MINGW_BIN%\%%d" "%DEPLOY_DIR%"

:: Copy any platform plugins that might be needed
if exist "%QT_DIR%\plugins\platforms\qwindows.dll" (
    mkdir "%DEPLOY_DIR%\platforms" 2>nul
    copy "%QT_DIR%\plugins\platforms\qwindows.dll" "%DEPLOY_DIR%\platforms\"
)

:: Copy network plugins (important for HTTP requests)
if exist "%QT_DIR%\plugins\networkinformation" (
    mkdir "%DEPLOY_DIR%\networkinformation" 2>nul
    copy "%QT_DIR%\plugins\networkinformation\*.dll" "%DEPLOY_DIR%\networkinformation\" 2>nul
)

:: Copy SSL libraries (required for HTTPS if used)
if exist "%QT_DIR%\bin\libssl-1_1.dll" (
    copy "%QT_DIR%\bin\libssl-1_1.dll" "%DEPLOY_DIR%\"
)
if exist "%QT_DIR%\bin\libcrypto-1_1.dll" (
    copy "%QT_DIR%\bin\libcrypto-1_1.dll" "%DEPLOY_DIR%\"
)


:: Verify essential files exist
echo Verifying deployment...
if not exist "%DEPLOY_DIR%\Qt5Core.dll" (
    echo ERROR: Qt5Core.dll not found!
    pause
    exit /b 1
)
if not exist "%DEPLOY_DIR%\Qt5Gui.dll" (
    echo ERROR: Qt5Gui.dll not found!
    pause
    exit /b 1
)
if not exist "%DEPLOY_DIR%\Qt5Widgets.dll" (
    echo ERROR: Qt5Widgets.dll not found!
    pause
    exit /b 1
)
if not exist "%DEPLOY_DIR%\Qt5Network.dll" (
    echo ERROR: Qt5Network.dll not found!
    pause
    exit /b 1
)


:: Create ZIP file
echo Creating ZIP archive...
powershell -Command "if (Test-Path '%ZIP_NAME%') { Remove-Item '%ZIP_NAME%' -Force }"
powershell -Command "Compress-Archive -Path '%DEPLOY_DIR%\*' -DestinationPath '%ZIP_NAME%' -CompressionLevel Optimal"

pause