@echo off
setlocal
set "ROOT=%~dp0.."
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWHERE%" (
  echo ERROR: vswhere.exe was not found. Install Visual Studio 2026.
  exit /b 1
)
for /f "usebackq tokens=*" %%i in (\`"%VSWHERE%" -latest -products * -requires Microsoft.Component.MSBuild -find MSBuild\**\Bin\MSBuild.exe\`) do set "MSBUILD=%%i"
if not defined MSBUILD (
  echo ERROR: MSBuild was not found.
  exit /b 1
)
echo Building Relay Legacy UI Preview with the v141_xp toolset...
echo Ensure "C++ Windows XP Support for VS 2017 (v141) tools" is installed.
"%MSBUILD%" "%ROOT%\RelayEngine.sln" /m /t:RelayLegacyXP /p:Configuration=LegacyXP-Release /p:Platform=Win32 /p:SolutionDir="%ROOT%\"
if errorlevel 1 (
  echo.
  echo Legacy build failed. Confirm that v141_xp and its Windows XP SDK components are installed.
  exit /b %errorlevel%
)
echo.
echo Legacy UI preview built under:
echo %ROOT%\bin\WindowsXP\x86\LegacyXP-Release
exit /b 0
