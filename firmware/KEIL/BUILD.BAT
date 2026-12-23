@echo off
rem ===========================================================================
rem BUILD.bat - Keil C51 command line build for STC8H1K17
rem ===========================================================================
rem NOTE: Keil C51 must be installed at D:\Keil_v5\C51
rem   If installed elsewhere, edit KEIL path below.
rem ===========================================================================

setlocal enabledelayedexpansion

set KEIL=D:\Keil_v5\C51
set BIN=%KEIL%\BIN

for %%I in ("%~dp0..\src") do set SRC=%%~sI
for %%I in ("%~dp0..\include") do set INCLUDE_DIR=%%~sI
for %%I in ("%~dp0.") do set PROJ=%%~sI
if "%PROJ:~-1%"=="\" set PROJ=%PROJ:~0,-1%
set OUTPUT=%PROJ%\OUTPUT

if not exist "%OUTPUT%" mkdir "%OUTPUT%"

rem Copy include files to src dir so C51 can find them
copy /Y "%INCLUDE_DIR%\*.h" "%SRC%\" >nul 2>&1

echo.
echo === Compiling main.c ===
"%BIN%\C51.EXE" "%SRC%\main.c"

if %ERRORLEVEL% gtr 1 (
    echo ERROR: Compilation failed!
    exit /b %ERRORLEVEL%
)

echo.
echo === Compiling protocol.c ===
"%BIN%\C51.EXE" "%SRC%\protocol.c"

if %ERRORLEVEL% gtr 1 (
    echo ERROR: Compilation failed!
    exit /b %ERRORLEVEL%
)

rem Move .obj/.lst to OUTPUT
move /Y "%SRC%\main.obj" "%OUTPUT%\" >nul 2>&1
move /Y "%SRC%\protocol.obj" "%OUTPUT%\" >nul 2>&1
move /Y "%SRC%\main.lst" "%OUTPUT%\" >nul 2>&1
move /Y "%SRC%\protocol.lst" "%OUTPUT%\" >nul 2>&1

echo.
echo === Assembling STARTUP.A51 ===
"%BIN%\A51.EXE" "%PROJ%\STARTUP.A51"

if %ERRORLEVEL% gtr 1 (
    echo ERROR: Assembly failed!
    exit /b %ERRORLEVEL%
)

move /Y "%PROJ%\STARTUP.OBJ" "%OUTPUT%\" >nul 2>&1

echo.
echo === Linking ===
"%BIN%\BL51.EXE" ^
    "%OUTPUT%\main.obj", "%OUTPUT%\protocol.obj", "%OUTPUT%\startup.obj" ^
    TO "%OUTPUT%\stc8h1k17.omf" ^
    RAMSIZE(256) ^
    XDATA(0x400)

if %ERRORLEVEL% gtr 1 (
    echo ERROR: Linking failed!
    exit /b %ERRORLEVEL%
)

echo.
echo === Generating HEX ===
"%BIN%\OH51.EXE" "%OUTPUT%\stc8h1k17.omf"

if %ERRORLEVEL% neq 0 (
    echo ERROR: HEX generation failed!
    exit /b %ERRORLEVEL%
)

echo.
echo === Build Succeeded! ===
echo Output: %OUTPUT%\stc8h1k17.hex
echo.

endlocal
