@echo off
setlocal
cd /d "%~dp0"
set "ALLEGRO_DLLS=allegro-5.2.dll allegro_font-5.2.dll allegro_primitives-5.2.dll libgcc_s_seh-1.dll libstdc++-6.dll libwinpthread-1.dll"
if /i "%~1"=="--compilar" goto preparar
if not exist memoria_allegro.exe goto preparar
for %%D in (%ALLEGRO_DLLS%) do if not exist "%%D" goto preparar
goto jogar

:preparar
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
if exist memoria_allegro.exe goto copiar_dlls

:compilar
"%ALLEGRO_BIN%\gcc.exe" -std=c99 -Wall -Wextra -Wpedantic -DMEMORIA_ALLEGRO -mwindows memoria_cod.c memoria_allegro.c -o memoria_allegro.exe -lallegro_font -lallegro_primitives -lallegro
if errorlevel 1 (
    echo Falha ao compilar o jogo.
    pause
    exit /b 1
)

:copiar_dlls
rem O Windows procura estas bibliotecas ao lado do executavel.
for %%D in (%ALLEGRO_DLLS%) do (
    copy /Y "%ALLEGRO_BIN%\%%D" "%%D" >nul
    if errorlevel 1 (
        echo Falha ao copiar %%D. Feche o jogo e tente de novo.
        pause
        exit /b 1
    )
)

:jogar
if /i "%~1"=="--compilar" exit /b 0
start "" "%~dp0memoria_allegro.exe"
