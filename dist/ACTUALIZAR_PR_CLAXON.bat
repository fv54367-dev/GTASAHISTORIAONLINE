@echo off
setlocal DisableDelayedExpansion
set "GTA=%~dp0"
set "TOKEN="
set "REF=b2f582843c10f0e80754de3d2d7664e5e3315235"
set "API=https://api.github.com/repos/fv54367-dev/GTASAHISTORIAONLINE/contents/dist"
if not exist "%GTA%gta_sa.exe" (echo Pone este .bat junto a gta_sa.exe. & goto error)
if not exist "%GTA%token.txt" (echo Falta token.txt junto a este .bat. & goto error)
powershell.exe -NoProfile -Command "if (Get-Process gta_sa,server -ErrorAction SilentlyContinue) { exit 1 }"
if errorlevel 1 (echo Cerra GTA y el servidor antes de actualizar. & goto error)
set /p TOKEN=<"%GTA%token.txt"
set "BACKUP=%GTA%_backup_mod\claxon-2026-11-09.1-%RANDOM%-%RANDOM%"
if exist "%BACKUP%" (echo La carpeta de respaldo ya existe. Reintenta. & goto error)
mkdir "%BACKUP%\SERVIDOR" || goto error
set "STAGE=%BACKUP%\descarga"
mkdir "%STAGE%" || goto error
echo Descargando candidato de claxon 2026-11-09.1, PR 1...
curl.exe -fsSL -H "Authorization: Bearer %TOKEN%" -H "Accept: application/vnd.github.raw" -o "%STAGE%\CoopAndreasSA.dll" "%API%/CoopAndreasSA.dll?ref=%REF%" || goto error
curl.exe -fsSL -H "Authorization: Bearer %TOKEN%" -H "Accept: application/vnd.github.raw" -o "%STAGE%\server.exe" "%API%/server.exe?ref=%REF%" || goto error
powershell.exe -NoProfile -Command "if (([BitConverter]::ToString([Security.Cryptography.SHA256]::Create().ComputeHash([IO.File]::ReadAllBytes((Join-Path $env:STAGE 'CoopAndreasSA.dll'))))).Replace('-','') -ne '2D793FDDCEA7457F03338AE6EEF856D9E2453CBA5CB777A828C0AE25E9A0002E' -or ([BitConverter]::ToString([Security.Cryptography.SHA256]::Create().ComputeHash([IO.File]::ReadAllBytes((Join-Path $env:STAGE 'server.exe'))))).Replace('-','') -ne 'A589B74A6EEF9B3A3C2B0349B33736ED4D6D860F5A24CF091FE16DBE728E6F8C') { exit 1 }"
if errorlevel 1 (echo Verificacion SHA256 fallida. No se instalo nada. & goto error)
powershell.exe -NoProfile -Command "if (Get-Process gta_sa,server -ErrorAction SilentlyContinue) { exit 1 }"
if errorlevel 1 (echo Se abrio GTA o el servidor. Cerralo y reintenta. & goto error)
if exist "%GTA%CoopAndreasSA.dll" (copy /Y "%GTA%CoopAndreasSA.dll" "%BACKUP%\CoopAndreasSA.dll" >nul || goto error)
if exist "%GTA%SERVIDOR\server.exe" (copy /Y "%GTA%SERVIDOR\server.exe" "%BACKUP%\SERVIDOR\server.exe" >nul || goto error)
if not exist "%GTA%SERVIDOR" (mkdir "%GTA%SERVIDOR" || goto error)
copy /Y "%STAGE%\CoopAndreasSA.dll" "%GTA%CoopAndreasSA.dll" >nul || goto error
copy /Y "%STAGE%\server.exe" "%GTA%SERVIDOR\server.exe" >nul || goto error
echo Listo: candidato 2026-11-09.1 instalado. Falta probar en juego.
echo Respaldo: "%BACKUP%"
echo ACTUALIZAR.bat normal vuelve a la version de main.
pause
exit /b 0
:error
echo ERROR. Si hubo una copia parcial, restaura los archivos desde el respaldo indicado.
echo Respaldo: "%BACKUP%"
echo Los errores 401/404 pueden indicar falta de acceso o token vencido.
pause
exit /b 1
