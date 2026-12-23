@echo off
setlocal
cd /d "%~dp0"
echo Pixel Hopper: сборка PixelHopper.exe
set PY=py
where py >nul 2>nul || set PY=python
%PY% -m pip install --quiet --upgrade ziglang
if errorlevel 1 (echo Не удалось установить компилятор. Нужен Python 3 и интернет для первой сборки. & pause & exit /b 1)
%PY% -m ziglang cc -target x86_64-windows-gnu -O2 -w -Wl,--subsystem,windows game.c -o PixelHopper.exe -lgdi32 -luser32 -lwinmm -lmsimg32 -lshell32
if errorlevel 1 (echo Сборка не удалась. & pause & exit /b 1)
echo Готово: PixelHopper.exe лежит рядом с этим файлом.
pause
