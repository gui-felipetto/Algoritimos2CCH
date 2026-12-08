@echo off
setlocal
cd /d "%~dp0"
if not defined MSYS2_ROOT set "MSYS2_ROOT=C:\msys64"
set "ALLEGRO_BIN=%MSYS2_ROOT%\ucrt64\bin"
if not exist "%ALLEGRO_BIN%\allegro-5.2.dll" (
    echo Allegro 5 nao encontrado no ambiente UCRT64 do MSYS2.
    echo Consulte docs\visual-allegro.md.
    pause
    exit /b 1
)
set "PATH=%ALLEGRO_BIN%;%PATH%"
if /i "%~1"=="--compilar" goto compilar
if exist memoria_allegro.exe goto jogar

:compilar
"%ALLEGRO_BIN%\gcc.exe" -std=c99 -Wall -Wextra -Wpedantic -DMEMORIA_ALLEGRO -mwindows memoria_cod.c memoria_allegro.c -o memoria_allegro.exe -lallegro_font -lallegro_primitives -lallegro
if errorlevel 1 (
    echo Falha ao compilar o jogo.
    pause
    exit /b 1
)

:jogar
if /i "%~1"=="--compilar" exit /b 0
start "" "%~dp0memoria_allegro.exe"
