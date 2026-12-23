@echo off
setlocal
set "VSROOT=C:\Program Files (x86)\Microsoft Visual Studio\2019\BuildTools"
if not exist "%VSROOT%\VC\Auxiliary\Build\vcvars64.bat" set "VSROOT=C:\Program Files\Microsoft Visual Studio\18\Community"
if not exist "%VSROOT%\VC\Auxiliary\Build\vcvars64.bat" (
    echo A supported Visual Studio C++ installation was not found.
    exit /b 1
)

call "%VSROOT%\VC\Auxiliary\Build\vcvars64.bat" >nul
if errorlevel 1 exit /b 1

set "OUT=%~dp0build"
if not exist "%OUT%" mkdir "%OUT%"
set "DSP=%~dp0..\Plugins\GoldSrcAudio\Source\GoldSrcAudio\Private\DSP"
pushd "%OUT%"
cl /nologo /std:c++17 /EHsc /O2 /W4 "%~dp0GoldSrcDspSmoke.cpp" "%DSP%\*.cpp" /Fe:GoldSrcDspSmoke.exe
if errorlevel 1 (
    popd
    exit /b 1
)
GoldSrcDspSmoke.exe
set "RESULT=%ERRORLEVEL%"
popd
exit /b %RESULT%
