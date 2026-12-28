@echo off
setlocal enabledelayedexpansion

REM ============================================================
REM Script: makeSDL_ttf_ohos.bat
REM Usage:  makeSDL_ttf_ohos.bat [ABI]
REM         makeSDL_ttf_ohos.bat help
REM
REM Builds SDL_ttf for HarmonyOS.
REM 输出目录：SDL_ttf/build_ohos_<ABI>
REM 依赖：SDL/build_ohos_<ABI>（需先构建 SDL3）
REM ============================================================

set "SCRIPT_DIR=%~dp0"
cd /d "%SCRIPT_DIR%"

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

echo Building SDL_ttf for OHOS ABI: %ABI%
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
REM 与 makeSDL_ohos.bat 保持一致的 SDK 配置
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

if not exist "SDL_ttf" (
    echo ERROR: SDL_ttf directory not found in current folder.
    exit /b 1
)

REM 检查依赖的 SDL3 构建目录
set "SDL3_BUILD_DIR=SDL\build_ohos_%ABI%"
if not exist "%SDL3_BUILD_DIR%" (
    echo ERROR: SDL3 build directory for %ABI% not found at %SDL3_BUILD_DIR%.
    echo Please run: makeSDL_ohos.bat %ABI%
    exit /b 1
)
if not exist "%SDL3_BUILD_DIR%\libSDL3.so" (
    echo ERROR: libSDL3.so not found in %SDL3_BUILD_DIR%.
    echo Please rebuild SDL3: makeSDL_ohos.bat %ABI%
    exit /b 1
)

cd SDL_ttf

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
    -DSDLTTF_VENDORED=ON ^
    -DSDLTTF_SAMPLES=OFF ^
    -DSDLTTF_HARFBUZZ=ON ^
    -DSDL3_DIR="../%SDL3_BUILD_DIR%" ^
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
echo Output: 3rd\SDL_ttf\%BUILD_DIR%\libSDL3_ttf.so

cd /d "%SCRIPT_DIR%"
exit /b 0