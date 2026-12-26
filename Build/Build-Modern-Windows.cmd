@echo off
setlocal
set "ROOT=%~dp0.."
set "CONFIG=Modern-Release"
if /I "%~1"=="Debug" set "CONFIG=Modern-Debug"
if /I "%~1"=="Release" set "CONFIG=Modern-Release"

set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWHERE%" (
  echo ERROR: vswhere.exe was not found. Install Visual Studio 2026.
  exit /b 1
)
for /f "usebackq tokens=*" %%i in (\`"%VSWHERE%" -latest -products * -requires Microsoft.Component.MSBuild -property installationPath\`) do set "VSINSTALL=%%i"
if not defined VSINSTALL (
  echo ERROR: Visual Studio installation path was not found.
  exit /b 1
)
set "MSBUILD=%VSINSTALL%\MSBuild\Current\Bin\MSBuild.exe"
if not exist "%MSBUILD%" (
  echo ERROR: MSBuild was not found at %MSBUILD%.
  exit /b 1
)
if not defined RELAY_QT_ROOT set "RELAY_QT_ROOT=C:\Qt\6.10.2\msvc2022_64"
if not exist "%RELAY_QT_ROOT%\include\QtWidgets\QApplication" (
  echo ERROR: Qt 6 Widgets headers were not found at:
  echo %RELAY_QT_ROOT%
  echo Set RELAY_QT_ROOT to your Qt 6.10.2 MSVC 2022 x64 folder.
  exit /b 1
)
if not exist "%RELAY_QT_ROOT%\lib\Qt6EntryPoint.lib" (
  echo ERROR: Qt6EntryPoint.lib was not found under the selected Qt installation.
  exit /b 1
)
if not exist "%RELAY_QT_ROOT%\plugins\platforms\qwindows.dll" (
  echo ERROR: Qt Windows platform plugin was not found.
  exit /b 1
)
echo Building Relay Modern UI Preview with Visual Studio 2026 v145 (%CONFIG%)...
rem Do not override SolutionDir. MSBuild sets it from the solution path.
rem A quoted value ending in a backslash can escape the closing quote in cmd.exe.
"%MSBUILD%" "%ROOT%\RelayEngine.sln" /m /t:RelayModern /p:Configuration=%CONFIG% /p:Platform=x64 /p:RelayQtRoot="%RELAY_QT_ROOT%"
if errorlevel 1 exit /b 1
echo.
echo Modern UI preview built under:
echo %ROOT%\bin\Windows10-11\x64\%CONFIG%
exit /b 0
