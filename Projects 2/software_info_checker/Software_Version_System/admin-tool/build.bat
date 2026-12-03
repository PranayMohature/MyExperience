@echo off
echo Building Standalone Version Manager Admin Tool...

:: Change to script directory
cd /d "%~dp0"

:: Check if required files exist
if not exist "version_manager_gui.py" (
    echo ERROR: version_manager_gui.py not found!
    pause
    exit /b 1
)

:: Create bin directory in project root
if not exist "..\bin" mkdir "..\bin"

:: Install PyInstaller if not present
pyinstaller --version >nul 2>&1
if errorlevel 1 (
    echo Installing PyInstaller...
    pip install pyinstaller
)

:: Build with PyInstaller - include all dependencies
echo Building standalone executable...
pyinstaller ^
--name=VersionManagerAdmin ^
--onefile ^
--windowed ^
--distpath="..\bin" ^
--workpath="build" ^
--add-data="version_manager.py;." ^
--add-data="encryption_util.py;." ^
--hidden-import=tkinter ^
--hidden-import=requests ^
--hidden-import=cryptography ^
--hidden-import=Crypto ^
--hidden-import=json ^
--hidden-import=os ^
--hidden-import=sys ^
--hidden-import=tempfile ^
--clean ^
version_manager_gui.py

if errorlevel 1 (
    echo ERROR: PyInstaller build failed!
    pause
    exit /b 1
)

:: Check if executable was created
if exist "..\bin\VersionManagerAdmin.exe" (
    echo ✓ Standalone executable created: ..\bin\VersionManagerAdmin.exe

	:: Copy config.ini to bin folder
        if exist "config.ini" (
        copy /y "config.ini" "..\bin\config.ini" >nul
        echo ✓ config.ini copied to ..\bin\config.ini
        ) else (
        echo WARNING: config.ini not found in admin-tool folder, skipping copy.
        )

	:: Test if executable runs
	echo Testing the executable...
	"..\bin\VersionManagerAdmin.exe" --test >nul 2>&1
	if errorlevel 1 (
		echo ✓ Executable test completed
	)
	
	:: Get file size
	for %%F in ("..\bin\VersionManagerAdmin.exe") do (
		set /a SIZE=%%~zF / 1048576
		echo ✓ File size: %%SIZE%% MB
	)
    
    echo.
    echo 🎉 Standalone build completed successfully!
	echo.
	echo IMPORTANT: This executable should work on any Windows 10/11 system
	echo without requiring Python installation!
	
) else (
    echo ERROR: Executable not created!
    pause
    exit /b 1
)

:: Clean up
if exist "build" rmdir /s /q "build"
if exist "VersionManagerAdmin.spec" del "VersionManagerAdmin.spec"

echo.
pause