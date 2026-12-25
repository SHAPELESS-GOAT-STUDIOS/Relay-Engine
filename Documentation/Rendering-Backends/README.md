# Relay Renderer Backends

[Back to the main README](../../README.md)

> **Status: Planned architecture.** No renderer backend has been implemented. API support depends on operating system, driver, hardware, compiler, and runtime availability.

## Goal

Relay should not force every game to use one graphics API. Developers should be able to select a renderer backend, define a minimum graphics capability profile, and let Relay choose the best supported path on the target device.

The renderer should use a common high-level interface while retaining backend-specific code where the APIs require it.

## DirectX and Direct3D terminology

DirectX is a family of multimedia and graphics technologies. The version label "DirectX 6.1" refers to a DirectX SDK/runtime release, not a modern-style "Direct3D 6.1" graphics API version. Microsoft described the DirectX 6.1 SDK as including multiple APIs such as DirectMusic. Relay documentation should therefore list individual graphics APIs precisely rather than calling every DirectX release a Direct3D version.

Relevant historical and modern Windows graphics paths to research include:

- Direct3D 6-era and 7-era interfaces.
- Direct3D 8.
- Direct3D 9 and 9Ex.
- Direct3D 10 and 10.1.
- Direct3D 11 and 11.x.
- Direct3D 12.

The goal is broad compatibility experimentation, not a promise that every API can be supported on every Windows version or GPU.

Microsoft's platform documentation explains that Direct3D 9Ex and Direct3D 10 rely on WDDM and are available starting with Windows Vista; Direct3D 11 is also unavailable on Windows XP. Direct3D 9 is the practical baseline to investigate for an XP runtime:
- [Microsoft: DirectX Installation for Game Developers](https://learn.microsoft.com/en-us/windows/win32/dxtecharts/directx-setup-for-game-developers)
- [Microsoft: Graphics APIs in earlier versions of Windows](https://learn.microsoft.com/en-us/windows/win32/direct3darticles/graphics-apis-in-windows-vista)
- [Microsoft: DirectX FAQ](https://learn.microsoft.com/en-us/windows/win32/dxtecharts/directx-9-frequently-asked-questions)

## Planned renderer backends

Potential backends include:

| Backend | Intended role |
|---|---|
| Relay Renderer | Relay's own independently developed renderer and rendering architecture. |
| Direct3D 6/7/8-era compatibility paths | Experimental historical Windows support where drivers and system interfaces permit. |
| Direct3D 9 | Legacy Windows path and candidate baseline for Windows XP SP3. |
| Direct3D 10/11 | Optional Windows paths for compatible Vista/7-era and newer systems, subject to exact runtime requirements. |
| Direct3D 12 | Optional modern Windows backend for supported Windows versions and GPUs. |
| Vulkan | Cross-platform backend for supported Windows/Linux and other compatible environments. |
| OpenGL | Compatibility path for supported desktop environments and hardware. |
| OpenGL ES | Potential mobile/embedded compatibility path. |
| Metal | Native Apple graphics backend for supported macOS and iOS targets. |
| Software renderer | Optional CPU-only rendering path for simple scenes, diagnostics, fallback, and selected 2D use cases. |

This is a research list, not a commitment that all APIs will ship. Backend selection must consider maintenance cost, available drivers, shader translation, platform rules, and test coverage.

## Relay's own renderer

Relay should have its own first-party rendering backend rather than being only a wrapper around external APIs. This renderer should use the engine's scene, material, resource, and visibility systems while providing a clean abstraction over GPU-specific work.

The Relay renderer may itself have different capability profiles and platform implementations.

## Backend selection

A game developer should be able to choose:

- Required minimum backend/capability profile.
- Preferred backend.
- Allowed fallback backends.
- Whether automatic backend selection is enabled.
- Whether software rendering is allowed.
- Backend-specific quality and compatibility settings.

At startup, Relay should enumerate available devices and capabilities, validate the project's requirements, and select a compatible path. The engine should explain why a backend or feature is unavailable.

## Feature levels and capabilities

API version alone does not describe GPU performance or every optional capability. Relay should query actual device capabilities and use a feature-profile model.

A Direct3D 12 device, for example, has a hardware feature level and optional feature support; that does not automatically imply high performance. See [Microsoft Hardware Feature Levels](https://learn.microsoft.com/en-us/windows/win32/direct3d12/hardware-feature-levels).

## Software rendering

A software renderer may be useful for basic 2D, headless previews, diagnostics, and systems without a usable hardware driver. It should be optional and clearly identified as potentially much slower than GPU rendering. It must not be treated as a universal way to make demanding 3D games run smoothly on any CPU.

## Platform-specific backends

Direct3D is Windows-specific. Apple platforms use Metal as the modern native graphics API; Apple deprecated OpenGL in macOS 10.14. Vulkan support on Apple platforms depends on portability layers and changes in the ecosystem. The backend policy must be reviewed periodically:
- [Apple: macOS Mojave release notes — OpenGL deprecation](https://developer.apple.com/documentation/macos-release-notes/macos-mojave-10_14-release-notes/)
- [Khronos: Vulkan platforms](https://docs.vulkan.org/guide/latest/platforms.html)
- [Khronos: Vulkan on Apple platforms](https://www.khronos.org/blog/from-portability-to-conformance-a-new-chapter-for-layered-vulkan-on-apple)

## Related documents

- [Rendering System](../Rendering/README.md)
- [Performance and Legacy Compatibility](../Performance-Compatibility/README.md)
- [Platform Support](../Platform-Support/README.md)
