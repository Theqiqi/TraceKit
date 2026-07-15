@echo off
cd /d "%~dp0.."
setlocal

call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"
set GIT_SSL_NO_VERIFY=1

rem Qt path -- set your own if using a different location
rem You can also set QT6_RELEASE_DIR as a persistent system/user environment variable
if "%QT6_RELEASE_DIR%"=="" set QT6_RELEASE_DIR=C:/d/ccpplib/Qt_6.10.2-static-Release_msvc2022_64/msvc2022_64

cmake --preset release
cmake --build --preset release --parallel
endlocal
