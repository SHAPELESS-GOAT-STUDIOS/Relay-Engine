@echo off
setlocal
set "ROOT=%~dp0.."
set "CONFIG=LegacyXP-Release"
if /I "%~1"=="Debug" set "CONFIG=LegacyXP-Debug"
if /I "%~1"=="Release" set "CONFIG=LegacyXP-Release"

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
echo Building Relay Legacy UI Preview with the v141_xp toolset (%CONFIG%)...
echo Ensure "C++ Windows XP Support for VS 2017 (v141) tools" is installed.
rem Do not override SolutionDir. MSBuild sets it from the solution path.
rem A quoted value ending in a backslash can escape the closing quote in cmd.exe.
"%MSBUILD%" "%ROOT%\RelayEngine.sln" /m /t:RelayLegacyXP /p:Configuration=%CONFIG% /p:Platform=Win32
if errorlevel 1 goto :build_failed
echo.
echo Legacy UI preview built under:
echo %ROOT%\bin\WindowsXP\x86\%CONFIG%
exit /b 0

:build_failed
echo.
echo Legacy build failed. Confirm that v141_xp and its Windows XP SDK components are installed.
exit /b 1
