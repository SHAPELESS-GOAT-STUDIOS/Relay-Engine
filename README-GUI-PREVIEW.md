# Relay Engine — GUI Demonstration Build

[Back to the main README](README.md) · [Build instructions](Build/README.md)

This repository includes an initial Visual Studio solution for demonstrating the planned Relay Engine development applications.

> Important: This is a GUI-only preview. It does not implement the engine runtime, rendering, maps, physics, scripting, compilers, SDK downloads, source migration, decompilation, or actual game building.

## Applications

The main Relay Studio UI is intended to contain dockable panels for these tools. The build scripts also create standalone executable aliases:

- Relay Studio
- Map Editor
- Model Viewer
- Material Editor
- Texture Tools
- Sound Editor
- UI Designer
- Compiler
- SDK Manager
- Source Migration
- Relay Decompiler UI
- Module Manager
- Asset Browser
- Game Preview
- Project Manager
- Profiler
- AI Debugger
- Navigation Debugger
- Animation Editor
- Surface Editor

The standalone executables share one host implementation in this UI demonstration. Their executable filename selects the tool page. They are not yet independent functional products.

## Windows UI variants

- Legacy: native Win32 API controls, intended for Windows XP SP3 x86 through newer Windows releases.
- Modern: Qt 6 Widgets, intended for Windows 10 1809 and later, including Windows 11.

The modern UI uses the Qt installation under C:\Qt\6.10.2\msvc2022_64 by default, or RELAY_QT_ROOT if configured.

## Visual Studio solution

Open RelayEngine.sln in Visual Studio 2026.

Configurations:
- LegacyXP-Debug | Win32
- LegacyXP-Release | Win32
- Modern-Debug | x64
- Modern-Release | x64

The modern build uses v145. The XP build uses Microsoft's legacy v141_xp toolset, which must be installed separately. This is necessary because the current VS2026 toolset does not itself target Windows XP.

No CMake is used.

## Build output

All compiled applications, DLLs, Qt plugins, and copied runtime resources go under bin/. Visual Studio intermediate files go under Intermediate/. The source tree is not used as an output directory.

See Build/README.md for requirements and instructions.

## Renderer options in the UI

The current settings mockup displays Direct3D 9–12, Vulkan, OpenGL, software rendering, and Relay Renderer as planned options. They are not implemented or linked in this GUI-only phase.
