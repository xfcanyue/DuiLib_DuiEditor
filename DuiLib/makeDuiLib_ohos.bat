@echo off
setlocal enabledelayedexpansion

REM ============================================================
REM Script: makeDuiLib_ohos.bat
REM Location: E:\MyLibrary\DuiLib-SDL\DuiLib\
REM Usage:  makeDuiLib_ohos.bat [ABI] [BuildType]
REM         makeDuiLib_ohos.bat arm64-v8a           (默认 Release)
REM         makeDuiLib_ohos.bat arm64-v8a Debug     (调试版)
REM
REM 输出目录：
REM   Release: DuiLib\build_ohos_<ABI>\
REM   Debug  : DuiLib\build_ohos_<ABI>_debug\
REM ============================================================

set "SCRIPT_DIR=%~dp0"
cd /d "%SCRIPT_DIR%"

set "VALID_ABIS=arm64-v8a x86_64"
set "DEFAULT_BUILD_TYPE=Release"

if "%1"=="" goto :show_help
if /i "%1"=="help" goto :show_help

set "ABI=%1"
set "VALID=0"
for %%a in (%VALID_ABIS%) do (
    if /i "%%a"=="%ABI%" set "VALID=1"
)
if %VALID%==0 (
    echo ERROR: Invalid ABI "%ABI%".
    goto :show_help
)

REM 第二个参数：构建类型，默认 Release
set "BUILD_TYPE=%2"
if "%BUILD_TYPE%"=="" set "BUILD_TYPE=%DEFAULT_BUILD_TYPE%"
if /i not "%BUILD_TYPE%"=="Release" if /i not "%BUILD_TYPE%"=="Debug" (
    echo ERROR: Invalid BuildType "%BUILD_TYPE%". Use Release or Debug.
    exit /b 1
)
if /i "%BUILD_TYPE%"=="Debug" (
    set "BUILD_SUFFIX=_debug"
) else (
    set "BUILD_SUFFIX="
)

echo Building DuiLib for OHOS ABI: %ABI%  BuildType: %BUILD_TYPE%
goto :build

:show_help
echo Usage: %~nx0 [ABI] [BuildType]
echo.
echo Available ABIs:
echo   arm64-v8a    - 64-bit ARM  (真机)
echo   x86_64       - 64-bit x86  (模拟器)
echo.
echo Available BuildTypes:
echo   Release  (默认)
echo   Debug    (带调试符号，用于 DevEco Studio 断点调试)
echo.
echo Examples:
echo   %~nx0 arm64-v8a
echo   %~nx0 arm64-v8a Debug
exit /b 0

:build
set "SDK_ROOT=F:\Program Files\Huawei\DevEco Studio\sdk\default\openharmony\native"
set "CMAKE=%SDK_ROOT%\build-tools\cmake\bin\cmake.exe"
set "NINJA=%SDK_ROOT%\build-tools\cmake\bin\ninja.exe"
set "TOOLCHAIN=%SDK_ROOT%\build\cmake\ohos.toolchain.cmake"

if not exist "%CMAKE%" (
    echo ERROR: cmake not found at %CMAKE%
    exit /b 1
)
if not exist "%TOOLCHAIN%" (
    echo ERROR: toolchain not found at %TOOLCHAIN%
    exit /b 1
)

set "SDL3_BUILD_DIR=%SCRIPT_DIR%..\3rd\SDL\build_ohos_%ABI%"
set "SDLTTF_BUILD_DIR=%SCRIPT_DIR%..\3rd\SDL_ttf\build_ohos_%ABI%"
set "SDL3_INCLUDE_DIR=%SCRIPT_DIR%..\3rd\SDL\include"
set "SDLTTF_INCLUDE_DIR=%SCRIPT_DIR%..\3rd\SDL_ttf\include"

if not exist "%SDL3_BUILD_DIR%\libSDL3.so" (
    echo ERROR: libSDL3.so not found at %SDL3_BUILD_DIR%\libSDL3.so
    exit /b 1
)
if not exist "%SDLTTF_BUILD_DIR%\libSDL3_ttf.so" (
    echo ERROR: libSDL3_ttf.so not found at %SDLTTF_BUILD_DIR%\libSDL3_ttf.so
    exit /b 1
)

set "BUILD_DIR=%SCRIPT_DIR%build_ohos_%ABI%%BUILD_SUFFIX%"

if exist "%BUILD_DIR%" (
    echo Build directory %BUILD_DIR% already exists. Removing...
    rmdir /s /q "%BUILD_DIR%"
)

mkdir "%BUILD_DIR%"
if errorlevel 1 (
    echo ERROR: Failed to create build directory.
    exit /b 1
)
cd "%BUILD_DIR%"

echo Configuring CMake for OHOS ABI %ABI% BuildType %BUILD_TYPE% ...
"%CMAKE%" "%SCRIPT_DIR%." -G Ninja ^
    -DCMAKE_TOOLCHAIN_FILE="%TOOLCHAIN%" ^
    -DCMAKE_MAKE_PROGRAM="%NINJA%" ^
    -DOHOS_ARCH=%ABI% ^
    -DOHOS_STL=c++_shared ^
    -DCMAKE_BUILD_TYPE=%BUILD_TYPE% ^
    -DBUILD_SHARED_LIBS=ON ^
    -DDUI_PLATFORM_OHOS=ON ^
    -DSDL3_DIR="%SDL3_BUILD_DIR%" ^
    -DSDL3_INCLUDE_DIR="%SDL3_INCLUDE_DIR%" ^
    -DSDL3_ttf_DIR="%SDLTTF_BUILD_DIR%" ^
    -DSDLTTF_DIR="%SDLTTF_BUILD_DIR%" ^
    -DSDLTTF_INCLUDE_DIR="%SDLTTF_INCLUDE_DIR%" ^
    -DCMAKE_PREFIX_PATH="%SDL3_BUILD_DIR%;%SDLTTF_BUILD_DIR%"

if errorlevel 1 (
    echo ERROR: CMake configuration failed.
    cd /d "%SCRIPT_DIR%"
    exit /b 1
)

echo Building with Ninja ...
"%CMAKE%" --build . --parallel

if errorlevel 1 (
    echo ERROR: Build failed.
    cd /d "%SCRIPT_DIR%"
    exit /b 1
)

echo.
echo Build succeeded for %ABI% (%BUILD_TYPE%)!
echo Output: %BUILD_DIR%\libDuiLib.so

cd /d "%SCRIPT_DIR%"
exit /b 0