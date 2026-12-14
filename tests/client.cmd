@echo off
rem The C API from a library that doesn't link to GMJobs (Windows): tests\client.cmd [work folder]. Build GMJobs.dll first.
setlocal
set O=%~1
if "%O%"=="" set O=%TEMP%\gmjobs_client
set E=%~dp0..\source\GMJobs_gml\extensions\GMJobs
if not exist "%O%" mkdir "%O%"
for /f "usebackq delims=" %%i in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -property installationPath`) do call "%%i\VC\Auxiliary\Build\vcvars64.bat" >nul
cl /nologo /W3 /O1 /LD /I"%E%\source\src\include" "%~dp0client_lib.c" /Fo"%O%\\" /Fe"%O%\client.dll" || exit /b 1
cl /nologo /W3 /O1 "%~dp0client_host.c" /Fo"%O%\\" /Fe"%O%\client_host.exe" || exit /b 1
"%O%\client_host.exe" "%O%\client.dll" "%E%\GMJobs.dll"
