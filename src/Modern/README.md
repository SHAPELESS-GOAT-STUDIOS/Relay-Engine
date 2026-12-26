# Modern Relay UI Host

Qt 6 Widgets interface host for Windows 10 1809 and newer, including Windows 11.

The application provides the main Relay Studio workspace, dockable tool panels, and standalone tool windows when launched through executable aliases.

Default Qt path: C:\Qt\6.10.2\msvc2022_64. Override with RELAY_QT_ROOT.

The project is intended to build in Visual Studio 2026 using v145. Qt's prebuilt MSVC 2022 libraries are older v14x binaries; Microsoft's C++ binary compatibility guidance allows a newer v145 linker to consume compatible earlier v14x binaries.

The source intentionally avoids Q_OBJECT and Qt moc generation in this first UI prototype.
