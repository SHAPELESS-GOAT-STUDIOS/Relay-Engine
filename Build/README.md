# Building the Relay UI Demonstration

[Back to the main README](../README.md)

The current deliverable is a set of GUI/UI previews. It does not contain a game runtime, renderer, map compiler, asset importer, scripting engine, or SDK implementation.

## Required components

- Visual Studio 2026.
- Desktop development with C++ workload.
- MSVC v145 x64 tools for the modern build.
- Windows 10 SDK for the modern build.
- C++ Windows XP Support for VS 2017 (v141_xp) toolset for the legacy build.
- Qt 6.10.2 for MSVC 2022, x64, for the modern GUI.

## GUI frameworks

- Legacy Windows UI: native Win32 controls and GDI. Intended for Windows XP SP3 x86 and later Windows releases.
- Modern Windows UI: Qt 6 Widgets. The included Qt 6.10.2 prebuilt Windows package targets Windows 10 1809 or later and Windows 11. It is not an XP framework.

The two applications demonstrate the same tool catalog and workspace concepts, but their widgets and layout implementations are separate.

## Visual Studio version and toolsets

Open RelayEngine.sln in Visual Studio 2026.

Configurations:
- LegacyXP-Debug | Win32
- LegacyXP-Release | Win32
- Modern-Debug | x64
- Modern-Release | x64

The modern target uses the Visual Studio 2026 v145 platform toolset.

Windows XP cannot be targeted with the current v145 toolset. Microsoft documents the v141_xp toolset (from Visual Studio 2017) as the supported compiler toolset for XP-targeted projects. Visual Studio 2026 is the IDE, but the legacy configuration invokes the installed v141_xp compiler toolset. See:
- https://learn.microsoft.com/en-us/cpp/build/configuring-programs-for-windows-xp
- https://learn.microsoft.com/en-us/cpp/overview/supported-platforms-visual-cpp

## Qt path

The project uses this default Qt path:

`C:\Qt\6.10.2\msvc2022_64`

You can override it by defining the MSBuild property or environment variable `RELAY_QT_ROOT` to point to your Qt MSVC 2022 x64 directory.

Qt 6.10 prebuilt Windows packages target Windows 10 (1809 or later) and Windows 11. The modern UI will not run on Windows XP, Vista, 7, or 8.1 with this Qt package.

## Build scripts

Run from a Developer Command Prompt or ordinary Command Prompt. The optional first argument selects the configuration; Release is the default:

- `Build\Build-Modern-Windows.cmd Debug`
- `Build\Build-Modern-Windows.cmd Release`
- `Build\Build-Legacy-XP.cmd Debug`
- `Build\Build-Legacy-XP.cmd Release`
- `Build\Build-All.cmd Release`
- `Build\Clean.cmd`

The scripts locate the Visual Studio installation and MSBuild using Visual Studio's `vswhere.exe`.

**Important:** The scripts do not pass `SolutionDir` manually. MSBuild derives it from the solution file path. Passing a quoted path that ends in a backslash through `cmd.exe` can cause the final quote to be parsed incorrectly.

## Output layout

Compiled output is kept out of the source tree:

    bin/
      WindowsXP/
        x86/
          LegacyXP-Debug/
            RelayStudio.exe
            Tools/
          LegacyXP-Release/
            RelayStudio.exe
            Tools/
            Resources/
      Windows10-11/
        x64/
          Modern-Debug/
            RelayStudio.exe
            Tools/
            platforms/
            Resources/
          Modern-Release/
            RelayStudio.exe
            Tools/
            platforms/
            Resources/
    Intermediate/
      RelayLegacyXP/
      RelayModern/
    Resources/
      Branding/
      Icons/
      Layouts/
      Localization/
      Themes/

## Standalone tools and docking

Each tool executable in the Tools directory is currently a renamed copy of the corresponding UI host. The executable name selects its standalone tool interface. The same tool pages are available as dockable panels inside Relay Studio. This avoids maintaining separate UI implementations during the mockup stage.

## DirectX and renderer settings

The current UI includes planned renderer/backend labels for Direct3D 9, 10, 11, 12, Vulkan, OpenGL, software rendering, and Relay's own renderer. These are demonstration settings only. No DirectX or other graphics API is linked into the UI preview and no game rendering is performed.

## Important limitation

No build has been executed in this repository environment. The project files and source are committed for opening and building in Visual Studio 2026 on Windows. The legacy XP build requires the v141_xp component to be installed, and the modern build requires the stated Qt package.
