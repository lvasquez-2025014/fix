@echo off
setlocal enabledelayedexpansion
chcp 65001 >nul

set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWHERE%" (
    echo [ERROR] No se encontro vswhere.exe en "%VSWHERE%".
    if /i not "%~1"=="--nopause" pause
    exit /b 1
)

for /f "usebackq delims=" %%i in (`"%VSWHERE%" -latest -requires Microsoft.Component.MSBuild -find MSBuild\**\Bin\MSBuild.exe`) do (
    set "MSBUILD=%%i"
    goto :found_msbuild
)

:found_msbuild
if not defined MSBUILD (
    echo [ERROR] No se encontro MSBuild.exe. Verifica la instalacion de Visual Studio.
    if /i not "%~1"=="--nopause" pause
    exit /b 1
)

set "PROJ=%~dp0example_win32_directx11.vcxproj"
set "TARGET=Build"
if /i "%~1"=="rebuild" set "TARGET=Rebuild"
if /i "%~2"=="rebuild" set "TARGET=Rebuild"

echo ==================================================
echo  Compilando proyecto (Release ^| x64 - %TARGET%)
echo  MSBuild: "%MSBUILD%"
echo ==================================================

"%MSBUILD%" "%PROJ%" /t:%TARGET% /p:Configuration=Release /p:Platform=x64 /m /v:minimal
set "ERR=%errorlevel%"

echo.
if %ERR% equ 0 (
    echo [OK] Compilacion exitosa: "%~dp0Release\example_win32_directx11.dll"
) else (
    echo [ERROR] La compilacion fallo con codigo %ERR%.
)

if /i not "%~1"=="--nopause" if /i not "%~2"=="--nopause" pause
exit /b %ERR%

