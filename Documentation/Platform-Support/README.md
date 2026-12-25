# Relay Platform Support

[Back to the main README](../../README.md)

> **Status: Planned platform strategy.** Relay Engine has not been ported to any platform. Each operating system, device family, CPU architecture, graphics API, and toolchain requires individual implementation and validation.

## Goal

Relay is intended to support more than Windows desktop PCs. The long-term ambition is to let developers build one game project for a wide range of desktop, mobile, and console platforms while keeping as much gameplay code and content shared as possible.

"Cross-platform" does not mean every platform has identical APIs, capabilities, input, file systems, or publishing rules. Relay should hide common differences behind engine services and expose platform-specific extension points when necessary.

## Planned platform families

| Platform family | Intended targets and considerations |
|---|---|
| Windows PC | Legacy and modern Windows versions; Direct3D, Vulkan, and OpenGL where supported. |
| Linux PC | Multiple distributions, architecture variants, OpenGL/Vulkan, windowing and packaging differences. |
| macOS | Multiple Mac generations and CPU architectures; Metal as the modern native renderer, with legacy paths researched separately. |
| iOS | iPhone and iPad; Metal, touch input, mobile lifecycle, signing, and App Store requirements. |
| Android | Phones, tablets, and selected handheld devices; Vulkan/OpenGL ES, touch, device-specific GPU/driver differences, and Android packaging. |
| Consoles | Support considered only through each platform holder's authorized developer program, SDK, hardware, agreements, and certification process. |

The initial implementation may support only a subset. The exact minimum OS versions and hardware matrix must be published after testing.

## Windows legacy target

Windows XP SP3 is an ambitious target for a minimal 32-bit runtime profile. It should not be assumed that the full Relay Studio editor, modern SDK tools, or every renderer backend can run on XP.

Microsoft documents that the Visual Studio 2019 and later default toolsets do not include Windows XP targeting; the Visual Studio 2017 v141_xp toolset is available for XP-targeted C++ development. This is an important build-toolchain constraint and must be accounted for in the project's compiler strategy:
- [Microsoft: Configuring Programs for Windows XP](https://learn.microsoft.com/en-us/cpp/build/configuring-programs-for-windows-xp)

## Apple platforms

Modern Apple graphics development centers on Metal. Apple deprecated OpenGL in macOS 10.14 and directs developers toward Metal for new high-performance GPU work:
- [Apple: macOS Mojave release notes](https://developer.apple.com/documentation/macos-release-notes/macos-mojave-10_14-release-notes/)

Older macOS releases may need separate compatibility renderers and older SDK/toolchain combinations. "Older macOS" must be defined by an explicit tested version matrix rather than assumed to mean every historical OS X release.

iOS applications require Apple's platform build, signing, testing, and distribution workflow. Xcode is Apple's integrated toolchain for building, testing, and submitting apps for Apple platforms:
- [Apple: Xcode documentation](https://developer.apple.com/documentation/xcode)

## Linux

Linux support should account for distribution differences, available system libraries, graphics drivers, desktop environments, packaging formats, and CPU architectures. Relay should document supported distributions and test environments rather than claim universal Linux compatibility.

## Mobile platforms

Mobile devices require their own platform layer for application lifecycle, suspend/resume, storage permissions, touch input, virtual keyboards, sensors, audio focus, power and thermal budgets, and device-specific graphics capabilities.

Mobile targets should not simply receive desktop settings scaled down. The engine and templates should expose appropriate mobile controls and quality budgets.

## Console platforms

Console support is a long-term possibility, not an unrestricted export option. Console development generally requires registration with the platform holder, approval, agreements, access to a platform SDK, and often development hardware and certification.

Examples of official developer onboarding:
- [Nintendo Developer Portal](https://developer.nintendo.com/register)
- [Xbox Developer onboarding](https://docs.xbox.com/home/onboarding)
- [PlayStation Partners](https://register.playstation.net/)

Relay cannot provide proprietary console SDKs or bypass platform-holder requirements. Console export modules would be available only where SHAPELESS GOAT STUDIOS and the game developer have the necessary access and rights.

## Shared code and platform adapters

Relay should keep common game logic, entity behavior, scripting, and most project data platform-independent. Platform-specific code should be isolated behind interfaces for graphics, input, audio, storage, networking, threads, and application lifecycle.

A project should not need a separate copy of its gameplay code for every platform. However, some platform-specific changes may still be needed for performance, UX, permissions, hardware features, and platform certification.

## Architecture requirements

- Platform abstraction for windowing, input, files, threads, timing, audio, and lifecycle.
- Renderer backend abstraction.
- Platform-specific input and UI adaptation.
- Configurable feature and quality profiles.
- Architecture-specific builds (for example, x86, x64, and ARM64 where supported).
- Cross-platform asset and project formats.
- Platform build/export modules.
- Versioned platform SDK integrations.
- Automated builds and tests for each supported target.

## Related documents

- [Cross-Platform Export](../Cross-Platform-Export/README.md)
- [Renderer Backends](../Rendering-Backends/README.md)
- [2D Development](../2D-Development/README.md)
- [Performance and Legacy Compatibility](../Performance-Compatibility/README.md)
