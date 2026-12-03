@echo off
echo Excel Analyzer Build Script
echo ===========================
echo.

cd /d "%~dp0"

:: Check for required files
if not exist "run.py" (
    echo ERROR: run.py not found!
    pause
    exit /b 1
)

if not exist "gui.py" (
    echo ERROR: gui.py not found!
    pause
    exit /b 1
)

if not exist "excel_parser.py" (
    echo ERROR: excel_parser.py not found!
    pause
    exit /b 1
)

:: Create deployed folder
if not exist "..\deployed" mkdir "..\deployed"

:: Install packages
echo Installing required packages...
pip install pandas openpyxl pyinstaller xlrd

echo.
echo Building executable...
echo.

:: Simple PyInstaller command
pyinstaller ^
--onefile ^
--windowed ^
--name=ExcelAnalyzer ^
--distpath="..\deployed" ^
--workpath="build_temp" ^
--add-data="*.json;." ^
--hidden-import=pandas ^
--hidden-import=openpyxl ^
--hidden-import=tkinter ^
--hidden-import=xlrd ^
--clean ^
run.py

if errorlevel 1 (
    echo Build failed!
    pause
    exit /b 1
)

if exist "..\deployed\ExcelAnalyzer.exe" (
    echo.
    echo ✓ SUCCESS: Executable created at ..\deployed\ExcelAnalyzer.exe
    echo.
) else (
    echo ERROR: Executable not found!
)

:: Create empty JSON config file if it doesn't exist
if not exist "excel_analyzer_config.json" (
   echo Creating empty config file...
   echo {} > excel_analyzer_config.json
)
    
:: Copy JSON config file to deployed folder
copy "excel_analyzer_config.json" "..\deployed\" >nul 2>&1
   if errorlevel 0 (
       echo ✓ Config file copied to deployed folder
   ) else (
       echo ℹ No config file found, will be created on first run
   )

:: Cleanup
if exist "build_temp" rmdir /s /q "build_temp"
if exist "ExcelAnalyzer.spec" del "ExcelAnalyzer.spec"

echo.
echo Done!
pause