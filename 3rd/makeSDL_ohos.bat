@echo off
setlocal enabledelayedexpansion

REM ============================================================
REM Script: makeSDL_ohos.bat
REM Usage:  makeSDL_ohos.bat [ABI]
REM         makeSDL_ohos.bat help
REM
REM Builds SDL3 for HarmonyOS (OpenHarmony).
REM 输出目录：SDL/build_ohos_<ABI>
REM ============================================================

set "SCRIPT_DIR=%~dp0"
cd /d "%SCRIPT_DIR%"

REM 鸿蒙有效 ABI（真机 arm64-v8a，模拟器 x86_64）
set "VALID_ABIS=arm64-v8a x86_64"

if "%1"=="" goto :show_help
if /i "%1"=="help" goto :show_help

set "ABI=%1"
set "VALID=0"
for %%a in (%VALID_ABIS%) do (
    if /i "%%a"=="%ABI%" set "VALID=1"
)
if %VALID%==0 (
    echo ERROR: Invalid ABI "%ABI%".
    echo.
    goto :show_help
)

echo Building SDL3 for OHOS ABI: %ABI%
goto :build

:show_help
echo Usage: %~nx0 [ABI]
echo.
echo Available ABIs (HarmonyOS):
echo   arm64-v8a    - 64-bit ARM  (真机)
echo   x86_64       - 64-bit x86  (模拟器)
echo.
echo Example: %~nx0 arm64-v8a
exit /b 0

:build
REM ============================================================
REM SDK 路径配置
REM 默认使用 DevEco Studio 内置的 OpenHarmony SDK。
REM
REM 如需切到 HarmonyOS NEXT 的 BiSheng 工具链（和 HAP 构建完全一致），
REM 把下面两行改成：
REM   set "SDK_ROOT=F:\Program Files\Huawei\DevEco Studio\sdk\default\hms\native"
REM   set "TOOLCHAIN=%SDK_ROOT%\build\cmake\hmos.toolchain.bisheng.cmake"
REM 注意：DuiLib 也必须用同一套 SDK 重编，否则 libc++ ABI 可能不兼容。
REM ============================================================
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

echo Using SDK      : %SDK_ROOT%
echo Using cmake    : %CMAKE%
echo Using toolchain: %TOOLCHAIN%
echo.

if not exist "SDL" (
    echo ERROR: SDL directory not found in current folder.
    exit /b 1
)
cd SDL

set "BUILD_DIR=build_ohos_%ABI%"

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

echo Configuring CMake for OHOS ABI %ABI% ...
"%CMAKE%" .. -G Ninja ^
    -DCMAKE_TOOLCHAIN_FILE="%TOOLCHAIN%" ^
    -DCMAKE_MAKE_PROGRAM="%NINJA%" ^
    -DOHOS_ARCH=%ABI% ^
    -DOHOS_STL=c++_shared ^
    -DCMAKE_BUILD_TYPE=Release ^
    -DBUILD_SHARED_LIBS=ON ^
    -DSDL_X11=OFF ^
    -DSDL_WAYLAND=OFF ^
    -DSDL_COCOA=OFF ^
    -DSDL_VULKAN=OFF ^
    -DSDL_OPENGL=OFF ^
    -DSDL_TESTS=OFF ^
	-DCMAKE_PLATFORM_NO_VERSIONED_SONAME=1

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

echo Build succeeded for %ABI%!
echo Output: 3rd\SDL\%BUILD_DIR%\libSDL3.so

cd /d "%SCRIPT_DIR%"
exit /b 0