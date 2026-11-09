@echo off
setlocal
rem CoopAndreas - actualizador. Ponelo en la carpeta de tu GTA San Andreas (donde esta gta_sa.exe) y hacele doble clic.
rem No hace falta instalar nada.

set "GTA=%~dp0"
set "TOKEN="
if not exist "%GTA%token.txt" (echo Falta token.txt junto a este .bat. Pedile el archivo a quien te paso el mod. & goto error)
set /p TOKEN=<"%GTA%token.txt"
set "API=https://api.github.com/repos/fv54367-dev/GTASAHISTORIAONLINE/contents/dist"

if not exist "%GTA%gta_sa.exe" (echo Este .bat tiene que estar en la carpeta del GTA ^(donde esta gta_sa.exe^). & goto error)
if not exist "%GTA%CoopAndreas" mkdir "%GTA%CoopAndreas"
if not exist "%GTA%SERVIDOR" mkdir "%GTA%SERVIDOR"

echo Descargando ultima version...
call :bajar CoopAndreasSA.dll "%GTA%CoopAndreasSA.dll" || goto error
call :bajar LaunchCoopAndreas.exe "%GTA%LaunchCoopAndreas.exe" || goto error
call :bajar LaunchCoopAndreas.exe.manifest "%GTA%LaunchCoopAndreas.exe.manifest" || goto error
call :bajar main.scm "%GTA%CoopAndreas\main.scm" || goto error
call :bajar script.img "%GTA%CoopAndreas\script.img" || goto error
call :bajar server.exe "%GTA%SERVIDOR\server.exe" || goto error
call :bajar MODO_SCRIPTS_ORIGINALES.bat "%GTA%MODO_SCRIPTS_ORIGINALES.bat" || goto error
rem modo scripts coop archivado (2026-11-08): ya no se baja
del "%GTA%MODO_SCRIPTS_COOP.bat" 2>nul
curl.exe -fsSL -H "Authorization: Bearer %TOKEN%" -H "Accept: application/vnd.github.raw" -o "%GTA%ACTUALIZAR.bat.new" "%API%/ACTUALIZAR.bat"

echo.
echo Listo: CoopAndreas actualizado a la ultima version.
pause
rem replace this updater last, on one line: cmd keeps reading the file after it changes
if exist "%GTA%ACTUALIZAR.bat.new" (move /Y "%GTA%ACTUALIZAR.bat.new" "%~f0" >nul & exit /b 0)
exit /b 0

:bajar
curl.exe -fsSL -H "Authorization: Bearer %TOKEN%" -H "Accept: application/vnd.github.raw" -o "%~2.tmp" "%API%/%~1"
if errorlevel 1 (echo Fallo la descarga de %~1. Si dice 401 o 404, el token.txt esta vencido: pedi uno nuevo. & del "%~2.tmp" 2>nul & exit /b 1)
move /Y "%~2.tmp" "%~2" >nul
exit /b 0

:error
echo.
echo ERROR actualizando. Cerra el GTA si esta abierto y reintenta.
pause
exit /b 1
