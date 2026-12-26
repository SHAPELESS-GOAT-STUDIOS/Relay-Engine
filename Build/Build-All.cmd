@echo off
setlocal
call "%~dp0Build-Legacy-XP.cmd"
if errorlevel 1 echo Legacy XP build failed. Modern build will still be attempted.
call "%~dp0Build-Modern-Windows.cmd"
if errorlevel 1 exit /b %errorlevel%
echo.
echo Build pass finished. Check the Legacy XP output separately if that step failed.
exit /b 0
