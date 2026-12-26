@echo off
setlocal
set "ROOT=%~dp0.."
if exist "%ROOT%\bin" rmdir /S /Q "%ROOT%\bin"
if exist "%ROOT%\Intermediate" rmdir /S /Q "%ROOT%\Intermediate"
if exist "%ROOT%\.vs" rmdir /S /Q "%ROOT%\.vs"
echo Relay UI preview build output cleaned.
