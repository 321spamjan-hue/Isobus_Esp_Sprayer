@echo off
setlocal
cd /d "%~dp0"
echo ==============================================
echo  Folyadekkijuttato ISOBUS - forditas es BIN
echo  Waveshare ESP32-S3-ETH-8DI-8RO-C
echo ==============================================
where pio >nul 2>nul || (echo PlatformIO nem talalhato. Telepites: py -3 -m pip install platformio & goto fail)
py -3 build_release.py
if errorlevel 1 goto fail
echo KESZ. A BIN fajlok a firmware mappaban vannak.
pause
exit /b 0
:fail
echo HIBA. Masold ki az elso hibauzenetet.
pause
exit /b 1
