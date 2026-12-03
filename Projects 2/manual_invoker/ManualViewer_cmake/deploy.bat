@echo off
setlocal enabledelayedexpansion

:: ====================================================
:: Configuration - Update these paths according to your system
:: ====================================================
set PROJECT_ROOT=%~dp0
set BIN_DIR=%PROJECT_ROOT%\bin
set DEPLOY_DIR=%PROJECT_ROOT%\deploy
set QT_DIR=C:\Qt\6.7.3\msvc2022_64
set VCPKG_DIR=C:\vcpkg\installed\x64-windows\bin
set VC_TOOLS_DIR=C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Redist\MSVC\14.40.33810\x64\Microsoft.VC143.CRT

:: Optional ZIP creation
set ZIP_NAME=ManualViewer_%date:~6,4%%date:~3,2%%date:~0,2%_V1.0.1.zip

:: ====================================================
:: Clean and create deploy directory
:: ====================================================
echo Cleaning deploy directory...
rmdir /s /q "%DEPLOY_DIR%" 2>nul
mkdir "%DEPLOY_DIR%"

:: ====================================================
:: Copy application files
:: ====================================================
echo Copying application files...
xcopy /Y /E /I "%BIN_DIR%\*" "%DEPLOY_DIR%\"

:: ====================================================
:: Qt deployment using windeployqt
:: ====================================================
echo Running windeployqt...
call "%QT_DIR%\bin\windeployqt.exe" --release --no-translations --no-compiler-runtime ^
    --no-angle --no-opengl-sw --pdb --qmldir "%PROJECT_ROOT%" ^
    "%DEPLOY_DIR%\ManualViewer.exe"

:: ====================================================
:: Copy additional required Qt DLLs that windeployqt might miss
:: ====================================================
echo Copying additional Qt DLLs...
copy "%QT_DIR%\bin\Qt6Pdf.dll" "%DEPLOY_DIR%"
copy "%QT_DIR%\bin\Qt6PdfWidgets.dll" "%DEPLOY_DIR%"
copy "%QT_DIR%\bin\Qt6Widgets.dll" "%DEPLOY_DIR%"
copy "%QT_DIR%\bin\Qt6Gui.dll" "%DEPLOY_DIR%"
copy "%QT_DIR%\bin\Qt6Core.dll" "%DEPLOY_DIR%"
copy "%QT_DIR%\bin\Qt6Network.dll" "%DEPLOY_DIR%"
:: Copy poppler DLLs from vcpkg
copy "%VCPKG_DIR%\poppler-qt6.dll" "%DEPLOY_DIR%"
copy "%VCPKG_DIR%\poppler-cpp.dll" "%DEPLOY_DIR%"
copy "%VCPKG_DIR%\freetype.dll" "%DEPLOY_DIR%"
copy "%VCPKG_DIR%\jpeg62.dll" "%DEPLOY_DIR%"
copy "%VCPKG_DIR%\png16.dll" "%DEPLOY_DIR%"
copy "%VCPKG_DIR%\tiff.dll" "%DEPLOY_DIR%"
copy "%VCPKG_DIR%\zlib1.dll" "%DEPLOY_DIR%"
)

:: ====================================================
:: Copy VC++ runtime libraries
:: ====================================================
echo Copying VC++ runtime libraries...
if exist "%VC_TOOLS_DIR%" (
    copy "%VC_TOOLS_DIR%\vcruntime140.dll" "%DEPLOY_DIR%"
    copy "%VC_TOOLS_DIR%\vcruntime140_1.dll" "%DEPLOY_DIR%"
    copy "%VC_TOOLS_DIR%\msvcp140.dll" "%DEPLOY_DIR%"
    copy "%VC_TOOLS_DIR%\vcomp140.dll" "%DEPLOY_DIR%"
    copy "%VC_TOOLS_DIR%\concrt140.dll" "%DEPLOY_DIR%"
) else (
    echo WARNING: VC++ Redistributable directory not found at %VC_TOOLS_DIR%
    echo Please install the correct Visual C++ Redistributable package
)

:: ====================================================
:: Copy Qt plugins
:: ====================================================
echo Copying Qt plugins...
mkdir "%DEPLOY_DIR%\platforms"
mkdir "%DEPLOY_DIR%\imageformats"
mkdir "%DEPLOY_DIR%\printsupport"
mkdir "%DEPLOY_DIR%\styles"

copy "%QT_DIR%\plugins\platforms\qwindows.dll" "%DEPLOY_DIR%\platforms\"
copy "%QT_DIR%\plugins\imageformats\qjpeg.dll" "%DEPLOY_DIR%\imageformats\"
copy "%QT_DIR%\plugins\printsupport\windowsprintersupport.dll" "%DEPLOY_DIR%\printsupport\"
copy "%QT_DIR%\plugins\styles\qwindowsvistastyle.dll" "%DEPLOY_DIR%\styles\"

:: ====================================================
:: Copy additional required files
:: ====================================================
echo Copying additional resources...
if exist "%PROJECT_ROOT%\config.json" (
    copy "%PROJECT_ROOT%\config.json" "%DEPLOY_DIR%"
)
if exist "%PROJECT_ROOT%\manuals" (
    xcopy /E /I /Y "%PROJECT_ROOT%\manuals" "%DEPLOY_DIR%\manuals\"
)

:: ====================================================
:: Create qt.conf file to handle plugin paths
:: ====================================================
echo Creating qt.conf...
echo [Paths] > "%DEPLOY_DIR%\qt.conf"
echo Plugins = . >> "%DEPLOY_DIR%\qt.conf"
echo Libraries = . >> "%DEPLOY_DIR%\qt.conf"

:: ====================================================
:: Optional: Create ZIP archive
:: ====================================================
echo Creating ZIP archive...
powershell -Command "if (Test-Path '%ZIP_NAME%') { Remove-Item '%ZIP_NAME%' -Force }"
powershell -Command "Compress-Archive -Path '%DEPLOY_DIR%\*' -DestinationPath '%ZIP_NAME%' -CompressionLevel Optimal"

:: ====================================================
:: Deployment complete
:: ====================================================
echo.
echo Deployment complete!
echo Standalone application is in: %DEPLOY_DIR%
if exist "%ZIP_NAME%" echo ZIP archive created: %ZIP_NAME%
echo.
pause