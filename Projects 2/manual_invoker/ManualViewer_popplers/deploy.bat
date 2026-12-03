@echo off
setlocal enabledelayedexpansion

:: ====================================================
:: Configuration - Update these paths according to your system
:: ====================================================
set PROJECT_ROOT=%~dp0
set BIN_DIR=%PROJECT_ROOT%\bin
set DEPLOY_DIR=%PROJECT_ROOT%\deployed
set RUNTIME_DIR=%DEPLOY_DIR%\Runtime
set QT_DIR=C:\Qt\6.8.3\msvc2022_64
set VCPKG_DIR=C:\vcpkg\installed\x64-windows\bin
set VC_TOOLS_DIR=C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Redist\MSVC\14.40.33810\x64\Microsoft.VC143.CRT

:: Optional ZIP creation
:: set ZIP_NAME=ManualViewer_%date:~6,4%%date:~3,2%%date:~0,2%_V2.0.2.zip

:: ====================================================
:: Clean and create deploy directory
:: ====================================================
echo Cleaning deploy directory...
rmdir /s /q "%DEPLOY_DIR%" 2>nul
mkdir "%DEPLOY_DIR%"
mkdir "%RUNTIME_DIR%"

:: ====================================================
:: Copy application executable (standalone in deploy folder)
:: ====================================================
echo Copying application files...
xcopy /Y /E /I "%BIN_DIR%\*" "%RUNTIME_DIR%\"

:: ====================================================
:: Qt deployment using windeployqt (pointing to Runtime folder)
:: ====================================================
echo Running windeployqt...
call "%QT_DIR%\bin\windeployqt.exe" --release --no-translations --no-compiler-runtime ^
    --no-angle --no-opengl-sw --pdb --qmldir "%PROJECT_ROOT%" ^
    "%RUNTIME_DIR%\ManualViewer.exe"

:: ====================================================
:: Copy additional required Qt DLLs that windeployqt might miss
:: ====================================================
echo Copying additional Qt DLLs...
copy "%QT_DIR%\bin\Qt6Pdf.dll" "%RUNTIME_DIR%"
copy "%QT_DIR%\bin\Qt6PdfWidgets.dll" "%RUNTIME_DIR%"
copy "%QT_DIR%\bin\Qt6Widgets.dll" "%RUNTIME_DIR%"
copy "%QT_DIR%\bin\Qt6Gui.dll" "%RUNTIME_DIR%"
copy "%QT_DIR%\bin\Qt6Core.dll" "%RUNTIME_DIR%"
copy "%QT_DIR%\bin\Qt6Network.dll" "%RUNTIME_DIR%"

:: Copy poppler DLLs from vcpkg
echo Copying poppler and dependency DLLs...
copy "%VCPKG_DIR%\poppler-qt6.dll" "%RUNTIME_DIR%"
copy "%VCPKG_DIR%\poppler-cpp.dll" "%RUNTIME_DIR%"
copy "%VCPKG_DIR%\freetype.dll" "%RUNTIME_DIR%"
copy "%VCPKG_DIR%\jpeg62.dll" "%RUNTIME_DIR%"
copy "%VCPKG_DIR%\png16.dll" "%RUNTIME_DIR%"
copy "%VCPKG_DIR%\tiff.dll" "%RUNTIME_DIR%"
copy "%VCPKG_DIR%\zlib1.dll" "%RUNTIME_DIR%"
copy "%VCPKG_DIR%\poppler.dll" "%RUNTIME_DIR%"
copy "%VCPKG_DIR%\libpng16.dll" "%RUNTIME_DIR%"
copy "%VCPKG_DIR%\bz2.dll" "%RUNTIME_DIR%"
copy "%VCPKG_DIR%\brotlidec.dll" "%RUNTIME_DIR%"
copy "%VCPKG_DIR%\openjp2.dll" "%RUNTIME_DIR%"
copy "%VCPKG_DIR%\liblzma.dll" "%RUNTIME_DIR%"
copy "%VCPKG_DIR%\brotlicommon.dll" "%RUNTIME_DIR%"

:: ====================================================
:: Copy VC++ runtime libraries
:: ====================================================
echo Copying VC++ runtime libraries...
if exist "%VC_TOOLS_DIR%" (
    copy "%VC_TOOLS_DIR%\vcruntime140.dll" "%RUNTIME_DIR%"
    copy "%VC_TOOLS_DIR%\vcruntime140_1.dll" "%RUNTIME_DIR%"
    copy "%VC_TOOLS_DIR%\msvcp140.dll" "%RUNTIME_DIR%"
    copy "%VC_TOOLS_DIR%\vcomp140.dll" "%RUNTIME_DIR%"
    copy "%VC_TOOLS_DIR%\concrt140.dll" "%RUNTIME_DIR%"
) else (
    echo WARNING: VC++ Redistributable directory not found at %VC_TOOLS_DIR%
    echo Please install the correct Visual C++ Redistributable package
)

:: ====================================================
:: Copy Qt plugins to Runtime folder (maintain subfolder structure)
:: ====================================================
echo Copying Qt plugins...
mkdir "%RUNTIME_DIR%\platforms"
mkdir "%RUNTIME_DIR%\imageformats"
mkdir "%RUNTIME_DIR%\printsupport"
mkdir "%RUNTIME_DIR%\styles"

copy "%QT_DIR%\plugins\platforms\qwindows.dll" "%RUNTIME_DIR%\platforms\"
copy "%QT_DIR%\plugins\imageformats\qjpeg.dll" "%RUNTIME_DIR%\imageformats\"
copy "%QT_DIR%\plugins\printsupport\windowsprintersupport.dll" "%RUNTIME_DIR%\printsupport\"
copy "%QT_DIR%\plugins\styles\qwindowsvistastyle.dll" "%RUNTIME_DIR%\styles\"

:: ====================================================
:: Copy additional required files
:: ====================================================
echo Copying additional resources...
if exist "%PROJECT_ROOT%\config.json" (
    copy "%PROJECT_ROOT%\config.json" "%RUNTIME_DIR%"
)
if exist "%PROJECT_ROOT%\manuals.json" (
    copy "%PROJECT_ROOT%\manuals.json" "%RUNTIME_DIR%"
)
if exist "%PROJECT_ROOT%\manuals" (
    xcopy /E /I /Y "%PROJECT_ROOT%\manuals" "%RUNTIME_DIR%\manuals\"
)
if exist "%PROJECT_ROOT%\_FV_manuals" (
    xcopy /E /I /Y "%PROJECT_ROOT%\_FV_manuals" "%RUNTIME_DIR%\_FV_manuals\"
)

:: ====================================================
:: Create qt.conf file to handle plugin paths
:: ====================================================
echo Creating qt.conf...
echo [Paths] > "%RUNTIME_DIR%\qt.conf"
echo Plugins = . >> "%RUNTIME_DIR%\qt.conf"
echo Libraries = . >> "%RUNTIME_DIR%\qt.conf"

:: ====================================================
:: Create a README file in the deploy folder
:: ====================================================
echo Creating README...
echo ManualViewer Deployment > "%DEPLOY_DIR%\README.txt"
echo ======================= >> "%DEPLOY_DIR%\README.txt"
echo. >> "%DEPLOY_DIR%\README.txt"
echo This deployment contains the ManualViewer application. >> "%DEPLOY_DIR%\README.txt"
echo. >> "%DEPLOY_DIR%\README.txt"
echo To run the application: >> "%DEPLOY_DIR%\README.txt"
echo   1. Navigate to the Runtime folder >> "%DEPLOY_DIR%\README.txt"
echo   2. Double-click ManualViewer.exe >> "%DEPLOY_DIR%\README.txt"
echo. >> "%DEPLOY_DIR%\README.txt"
echo All required dependencies are included in the Runtime folder. >> "%DEPLOY_DIR%\README.txt"
echo. >> "%DEPLOY_DIR%\README.txt"
echo Deployment created on: %DATE% %TIME% >> "%DEPLOY_DIR%\README.txt"
:: ====================================================
:: Optional: Create ZIP archive
:: ====================================================
:: echo Creating ZIP archive...
:: powershell -Command "if (Test-Path '%ZIP_NAME%') { Remove-Item '%ZIP_NAME%' -Force }"
:: powershell -Command "Compress-Archive -Path '%DEPLOY_DIR%\*' -DestinationPath '%ZIP_NAME%' -CompressionLevel Optimal"

:: ====================================================
:: Deployment complete
:: ====================================================
echo.
echo Deployment complete!
echo Structure:
echo   %DEPLOY_DIR%\Runtime\              - All dependency binaries and EXE
echo.
echo Run the application by double clicking the EXE
echo.
if exist "%ZIP_NAME%" echo ZIP archive created: %ZIP_NAME%
pause