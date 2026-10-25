@echo off
setlocal
rem CoopAndreas - vuelve a los scripts del COOP (los de siempre), con tus partidas de siempre (Documentos).
rem Ponelo en la carpeta de tu GTA (donde esta gta_sa.exe) y hacele doble clic con el GTA cerrado.

set "GTA=%~dp0"
if not exist "%GTA%gta_sa.exe" (echo Este .bat tiene que estar en la carpeta del GTA ^(donde esta gta_sa.exe^). & goto error)
if not exist "%GTA%CoopAndreas" mkdir "%GTA%CoopAndreas"

set "INI=%GTA%CoopAndreas\coopandreas.ini"
if exist "%INI%" (findstr /v /i /b /c:"vanilla-scripts=" /c:"user-dir=" /c:"[config]" "%INI%" > "%INI%.tmp") else (type nul > "%INI%.tmp")
(
    echo [config]
    echo vanilla-scripts=false
    type "%INI%.tmp"
) > "%INI%"
del "%INI%.tmp"

echo.
echo Listo: scripts del COOP, con tus partidas de siempre.
echo Los dos jugadores tienen que estar en el mismo modo.
pause
exit /b 0

:error
echo.
echo ERROR. Cerra el GTA y reintenta.
pause
exit /b 1
