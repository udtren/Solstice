@echo off
setlocal
rem SPDX-License-Identifier: GPL-3.0-or-later
rem Enable tracing only for this launch of the development installation.
set "devRoot=%~dp0..\..\..\krita-dev"
if not "%~1"=="" set "devRoot=%~1"
if not exist "%devRoot%\env.bat" goto failed
if not exist "%devRoot%\_install\bin\solstice.exe" goto failed
call "%devRoot%\env.bat" >nul 2>&1
if errorlevel 1 goto failed
call "%devRoot%\PythonEnv\Scripts\activate.bat" >nul 2>&1
if errorlevel 1 goto failed
set "SOLSTICE_TRACE_IMAGE_REFS=1"
if /i "%~2"=="--check" (
    echo Document close trace environment OK. Application was not started.
    exit /b 0
)
powershell.exe -NoProfile -Command "if (Get-Process solstice,krita -ErrorAction SilentlyContinue) { exit 1 }"
if errorlevel 1 (
    echo Close Solstice before starting an image reference trace.
    pause
    exit /b 1
)
pushd "%devRoot%\_install\bin"
if errorlevel 1 goto failed
echo Image reference tracing is enabled for this session. Drawing may be slower.
start "" /wait solstice.exe
set "traceExit=%errorlevel%"
popd
exit /b %traceExit%
:failed
echo Cannot prepare the development install. Usage: run.cmd [krita-dev-root] [--check]
if /i not "%~2"=="--check" pause
exit /b 1
