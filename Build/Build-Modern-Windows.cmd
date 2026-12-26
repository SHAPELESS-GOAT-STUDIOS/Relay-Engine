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
  echo ERROR: MSBuild was not found in the Visual Studio installation.
  exit /b 1
)
if not defined RELAY_QT_ROOT set "RELAY_QT_ROOT=C:\Qt\6.10.2\msvc2022_64"
if not exist "%RELAY_QT_ROOT%\include\QtWidgets\QApplication" (
  echo ERROR: Qt 6 Widgets headers were not found at:
  echo %RELAY_QT_ROOT%
  echo Set RELAY_QT_ROOT to your Qt 6.10.2 MSVC 2022 x64 folder.
  exit /b 1
)
echo Building Relay Modern UI Preview with Visual Studio 2026 v145...
"%MSBUILD%" "%ROOT%\RelayEngine.sln" /m /t:RelayModern /p:Configuration=Modern-Release /p:Platform=x64 /p:RelayQtRoot="%RELAY_QT_ROOT%" /p:SolutionDir="%ROOT%\"
if errorlevel 1 exit /b %errorlevel%
echo.
echo Modern UI preview built under:
echo %ROOT%\bin\Windows10-11\x64\Modern-Release
exit /b 0
