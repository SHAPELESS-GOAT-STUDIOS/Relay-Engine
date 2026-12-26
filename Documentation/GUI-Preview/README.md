# Relay GUI Demonstration — Application and Build Design

[Back to the main README](../../README.md) · [Build instructions](../../Build/README.md)

> **Status: Initial UI-only prototype.** The project files and source have been added, but the applications have not yet been built or tested on Windows. All project, engine, and tool operations are visual demonstrations only.

## Main application

Relay Studio is the primary desktop development environment. The modern Windows preview includes a central Welcome and Map Workspace, menu bar, toolbar, World Explorer, Asset Browser, Inspector, Output, Console, and a set of dockable tool panels.

The planned tools are also available as separate standalone windows. The first preview uses one shared host implementation and creates standalone executable aliases with different names. The host detects its executable filename and opens the appropriate tool page. This avoids duplicating all tool UI code during the mockup stage.

## Tool catalog

- Relay Map Editor
- Relay Model Viewer
- Relay Material Editor
- Relay Texture Tools
- Relay Sound Editor
- Relay UI Designer
- Relay Compiler
- Relay SDK Manager
- Relay Source Migration
- Relay Decompiler UI
- Relay Module Manager
- Relay Asset Browser
- Relay Game Preview
- Relay Project Manager
- Relay Profiler
- Relay AI Debugger
- Relay Navigation Debugger
- Relay Animation Editor
- Relay Surface Editor

In the modern Qt preview, the same tool pages can be opened as QDockWidget panels inside Relay Studio or as standalone executable aliases. Selecting Open in Relay Studio from a standalone tool launches the main editor with that tool opened as a dock.

The legacy Win32 preview provides the same tool catalog through the legacy host. Its first-stage Open in Studio action launches the legacy Relay Studio host with the selected tool displayed in the workspace. Full cross-process native docking is not implemented in this UI pass.

## Windows UI framework selection

The design uses different frontends because no single current GUI framework can cover the entire requested Windows range.

| Windows target | UI framework | Build toolset | Notes |
|---|---|---|---|
| Windows XP SP3 x86 through later Windows | Native Win32 controls and GDI | v141_xp | Minimal dependency surface; no Qt or .NET runtime. |
| Windows 10 1809 and Windows 11 x64 | Qt 6 Widgets | v145 | Modern dockable interface and standalone tool windows. |

The legacy Win32 executable is intended to run on later Windows versions too, including Windows 10 and 11, subject to testing. This provides a fallback UI on systems where the Qt 6 frontend is unavailable.

The Qt 6.10 prebuilt Windows package supports Windows 10 1809 or later and Windows 11. It is not an XP/Windows 7/Windows 8.1 framework.

## Visual Studio 2026

RelayEngine.sln is an MSBuild Visual Studio solution; no CMake is used.

Solution configurations:

- LegacyXP-Debug | Win32
- LegacyXP-Release | Win32
- Modern-Debug | x64
- Modern-Release | x64

The modern build uses the Visual Studio 2026 v145 platform toolset. The installed Qt 6.10.2 MSVC 2022 x64 libraries were built with an earlier v14x toolset; Microsoft documents binary compatibility for the v14x family when linking with a sufficiently recent toolset.

Windows XP cannot be targeted by the modern v145 compiler. The legacy project uses Microsoft's v141_xp platform toolset from Visual Studio 2017. Visual Studio 2026 is still the IDE and solution host, but the old XP toolset must be separately installed.

Official references:

- Microsoft Windows XP C++ targeting: https://learn.microsoft.com/en-us/cpp/build/configuring-programs-for-windows-xp
- Microsoft MSVC binary compatibility: https://learn.microsoft.com/en-us/cpp/porting/binary-compat-2015-2017
- Visual Studio C++ supported targets: https://learn.microsoft.com/en-us/cpp/overview/supported-platforms-visual-cpp
- Qt 6.10 supported platforms: https://doc.qt.io/qt-6.10/supported-platforms.html

## Renderer selector

The UI preview contains renderer preference choices for Direct3D 9, 10, 11, 12, Vulkan, OpenGL, Software, and Relay Renderer.

These choices are labels and project settings mockups only. No graphics API is linked and the UI does not render a game scene. Actual renderer modules will be designed and implemented separately.

## Output layout

All build outputs are placed outside the source directories:

    bin/
      WindowsXP/
        x86/
          LegacyXP-Debug/
          LegacyXP-Release/
            Tools/
            Resources/
      Windows10-11/
        x64/
          Modern-Debug/
          Modern-Release/
            Tools/
            Resources/
            platforms/
    Intermediate/
      RelayLegacyXP/
      RelayModern/
    Resources/
      Branding/
      Icons/
      Layouts/
      Localization/
      Themes/

The build output root contains the main Relay Studio executable, Qt runtime DLLs and plugins where applicable, and copied resources. The Tools subdirectory contains the standalone aliases. Visual Studio intermediate files are isolated under Intermediate.

## Current limitations

- No game runtime is included.
- No DirectX, Vulkan, OpenGL, or software renderer is linked.
- No actual map, model, texture, material, audio, or Source game data is loaded.
- Compiler, SDK Manager, migration, and decompiler controls do not perform operations.
- The decompiler UI is a permission-aware mockup only; no decompilation code exists.
- Docking and tool launching are UI demonstrations, not a finished plugin architecture.
- The projects have not yet been compiled in this environment. First Windows builds and smoke tests remain necessary.
