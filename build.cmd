@echo off
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
set "bin=C:\Program Files\obs-studio\bin\64bit"
set "PATH=%bin%;%PATH%"
if not exist obs.lib (
echo LIBRARY obs.dll>obs.def
echo EXPORTS>>obs.def
for /f "tokens=4" %%i in ('dumpbin /exports "%bin%\obs.dll" ^| findstr /R /C:"^ *[0-9][0-9]*  *[0-9A-F][0-9A-F]*  *[0-9A-F]"') do echo %%i>>obs.def
lib /nologo /def:obs.def /machine:x64 /out:obs.lib
)
echo #pragma once>obsconfig.h
cl /nologo /utf-8 /O2 /MD /std:c11 /I. /Isdk\libobs /LD fsr.c obs.lib /Fe:obs-fsr1.dll || exit /b 1
cl /nologo /utf-8 /O2 /MD /std:c11 /I. /Isdk\libobs test.c obs.lib || exit /b 1
test.exe
