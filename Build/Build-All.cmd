@echo off
setlocal
set "RESULT=0"
call "%~dp0Build-Legacy-XP.cmd" %1
if errorlevel 1 set "RESULT=1"
call "%~dp0Build-Modern-Windows.cmd" %1
if errorlevel 1 set "RESULT=1"
if "%RESULT%"=="0" (
  echo.
  echo Both requested UI builds completed.
) else (
  echo.
  echo One or more UI builds failed. Review the output above.
)
exit /b %RESULT%
