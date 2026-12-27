@echo off
setlocal
cd /d "%~dp0"
if not defined VSCMD_VER (
  for /f "usebackq tokens=*" %%i in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do call "%%i\Common7\Tools\VsDevCmd.bat" -arch=x64
)
if /i not "%VSCMD_ARG_TGT_ARCH%"=="x64" (
  echo Run build.cmd from an x64 Native Tools Command Prompt.
  exit /b 1
)
if not exist build mkdir build
lib /nologo /def:src\ViceHook.def /machine:x64 /out:build\ViceHook.lib || exit /b 1
cl /nologo /std:c++17 /O2 /MT /EHsc /LD /Ivendor\vicehook src\CodeTap.cpp /Fobuild\CodeTap.obj build\ViceHook.lib user32.lib /link /OUT:build\CodeTap.asi || exit /b 1
cl /nologo /std:c++17 /O2 /MT /EHsc /Isrc tests\KeypadTests.cpp user32.lib /Fobuild\KeypadTests.obj /Febuild\KeypadTests.exe || exit /b 1
build\KeypadTests.exe || exit /b 1
echo Tests passed. Plugin built in build\CodeTap.asi
