@ECHO off
SET PROJECT_DIRECTORY="%~dp0"
REM call "C:\Program Files (x86)\Microsoft Visual Studio\2019\Community\VC\Auxiliary\Buildvcvarsall.bat" amd64
cd "%PROJECT_DIRECTORY%\build"
DEL /F/Q/S "%PROJECT_DIRECTORY%\build\*.*" > NUL
SET CMAKE_PREFIX_PATH="%CMAKE_PREFIX_PATH%;C:\cpp-libraries\SDL2-2.0.9;C:\cpp-libraries\SDL2_ttf-2.0.15;C:\cpp-libraries\jsoncpp"
cmake -G"Visual Studio 16 2019" ..
REM MSBuild "%PROJECT_DIRECTORY%build\aft-game2.sln"
xcopy "%PROJECT_DIRECTORY%\fonts\NotoSans-Bold.ttf" "%PROJECT_DIRECTORY%build\"
xcopy "%PROJECT_DIRECTORY%\fonts\NotoSans-Bold.ttf" "%PROJECT_DIRECTORY%build\Debug\"
xcopy "%PROJECT_DIRECTORY%\fonts\NotoSans-Regular.ttf" "%PROJECT_DIRECTORY%build\"
xcopy "%PROJECT_DIRECTORY%\fonts\NotoSans-Regular.ttf" "%PROJECT_DIRECTORY%build\Debug\"
pause
