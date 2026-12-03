@echo off

set PROJECT_ROOT=%~dp0
set BIN_DIR=%PROJECT_ROOT%\bin
set DEPLOY_DIR=%PROJECT_ROOT%\deploy
set QT_DIR=C:\Qt\6.7.3\mingw_64

:: remove this code for not creating the zip
set ZIP_NAME=RTDTC_Tool_UPDATE_041125.zip

if not defined MINGW_BIN (
    if exist "C:\Qt\Tools\mingw1120_64\bin\g++.exe" (
        set "MINGW_BIN=C:\Qt\Tools\mingw1120_64\bin"
    )
)

:found_mingw
if not defined MINGW_BIN (
    echo.
    echo ERROR: MinGW not found in standard locations
    echo Please either:
    echo 1. Install MinGW via Qt Maintenance Tool, OR
    echo 2. Uncomment and edit METHOD 2 in this script
    echo.
    pause
    exit /b 1
)

:: Clean and create deploy directory
rmdir /s /q "%DEPLOY_DIR%" 2>nul
mkdir "%DEPLOY_DIR%"

:: Copy application files
xcopy /Y /E "%BIN_DIR%\*" "%DEPLOY_DIR%\"

:: Qt deployment
call "%QT_DIR%\bin\windeployqt.exe" --release --no-translations --no-compiler-runtime ^ --no-pdf ^ "%DEPLOY_DIR%\RTDTC_Tool.exe"

:: Copy MinGW libraries
for %%d in (
    libgcc_s_seh-1.dll
    libstdc++-6.dll
    libwinpthread-1.dll
) do if exist "%MINGW_BIN%\%%d" copy "%MINGW_BIN%\%%d" "%DEPLOY_DIR%"

:: Copy VC++ runtime
for %%d in (
    vcruntime140.dll
    vcruntime140_1.dll
    msvcp140.dll
) do if exist "C:\Windows\System32\%%d" copy "C:\Windows\System32\%%d" "%DEPLOY_DIR%"

:: Remove this too for stoping the zip creation everytime
powershell -Command "if (Test-Path '%ZIP_NAME%') { Remove-Item '%ZIP_NAME%' -Force }"
powershell -Command "Compress-Archive -Path '%DEPLOY_DIR%\*' -DestinationPath '%ZIP_NAME%' -CompressionLevel Optimal"
::-------------------------------------------------

echo Standalone application is in: %DEPLOY_DIR%
pause
