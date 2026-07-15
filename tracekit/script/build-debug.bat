@echo off
cd /d "%~dp0.."
setlocal

call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"
set GIT_SSL_NO_VERIFY=1

rem Qt path -- set your own if using a different location
rem You can also set QT6_DEBUG_DIR as a persistent system/user environment variable
if "%QT6_DEBUG_DIR%"=="" set QT6_DEBUG_DIR=C:/d/ccpplib/qt6.10.2-windows-x86_64-msvc2022-shared_debug

cmake --preset debug
cmake --build --preset debug --parallel
endlocal
