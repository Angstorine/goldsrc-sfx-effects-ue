@echo off
setlocal
set "TARGET=GoldSrcAudioValidationEditor"
if not "%~1"=="" set "TARGET=%~1"
call "F:\UE4\UE_4.27\Engine\Build\BatchFiles\Build.bat" %TARGET% Win64 Development "-Project=%~dp0..\GoldSrcAudioValidation.uproject" -WaitMutex -NoHotReload
exit /b %ERRORLEVEL%
