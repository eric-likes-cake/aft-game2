@ECHO off

:: Set variables

SET PROJECT_DIRECTORY="%~dp0\.."
SET GENERATOR=Visual Studio 16 2019
:: User's desired build directory, not the project/build directory (with this script in it).
SET BUILD_DIR="%cd%"
SET CMAKE_BUILD_TYPE=Release
SET CMAKE_BUILD_TYPE=Debug

:: Delete CMakeCache.txt

DEL /F/Q/S "%BUILD_DIR%\CMakeCache.txt"

:: Generate and build project

xcopy /Y "%PROJECT_DIRECTORY%\build\CMakeLists-windows.txt" "%PROJECT_DIRECTORY%\CMakeLists.txt"
cmake -G "%GENERATOR%" -S "%PROJECT_DIRECTORY%" -B "%BUILD_DIR%"
cmake --build "%BUILD_DIR%" --config "%CMAKE_BUILD_TYPE%"

:: Copy fonts and DLLs

xcopy /Y "%PROJECT_DIRECTORY%\dll\*.dll" "%BUILD_DIR%\"
xcopy /Y "%PROJECT_DIRECTORY%\dll\*.dll" "%BUILD_DIR%\Debug\"
xcopy /Y "%PROJECT_DIRECTORY%\fonts\*.ttf" "%BUILD_DIR%\"
xcopy /Y "%PROJECT_DIRECTORY%\fonts\*.ttf" "%BUILD_DIR%\Debug\"

pause
