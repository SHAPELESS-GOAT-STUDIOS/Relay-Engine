# Relay Rendering System

[Back to the main README](../../README.md)

> **Status: Planned.** No renderer or graphics backend has been implemented.

## Goal

Relay should provide a modular renderer that can scale from legacy hardware to modern GPUs. Developers should be able to choose a supported rendering backend and feature profile, rather than being locked to one graphics API.

## Renderer architecture

The engine should separate renderer-independent scene, material, and resource systems from graphics API backends. Relay should also have its own independently developed renderer rather than depending solely on external APIs.

Potential backends and API families are documented in [Renderer Backends](../Rendering-Backends/README.md). These may include Direct3D 6/7/8-era compatibility research, Direct3D 9, 10, 11, and 12, Vulkan, OpenGL, OpenGL ES, Metal, and limited software rendering. Actual support will depend on the operating system, driver, hardware, and maintenance feasibility.

## Planned rendering features

Depending on backend and hardware:

- Static and dynamic lighting.
- Shadows and shadow quality tiers.
- Material and shader system.
- Mesh LOD and visibility culling.
- Instancing and batching.
- Reflection and environment probes.
- Particles and volumetric effects.
- Post-processing.
- Animation and GPU skinning where supported.
- World and asset streaming.
- 2D sprite and tilemap rendering.

These are capability-dependent features, not a promise that all systems support them.

## GPU-first, not GPU-only

The GPU should handle graphics workloads when it is supported and efficient to do so. The CPU should prepare and orchestrate rendering, run gameplay and simulation, and handle tasks unsuitable for the GPU.

The engine should avoid offloading work when synchronization and data-transfer overhead outweigh the benefit. Integrated GPUs need memory-aware budgets and reduced-cost paths.

## CPU and software fallbacks

A lack of GPU support for a particular feature should disable or simplify that feature, not automatically crash the game. Selected workloads may run on the CPU. Software rendering can be useful for simple scenes, 2D, diagnostics, or fallback, but it is not guaranteed to provide acceptable real-time 3D performance.

## Graphics scalability

Developers should be able to configure resolution, render scale, textures, shadows, effects, lighting, LOD, draw distance, and other quality settings. Relay should provide safe defaults based on capability detection while retaining developer and player control.

## Platform-specific APIs

Direct3D is Windows-specific. Apple platforms use Metal as the modern native graphics API; Apple deprecated OpenGL in macOS 10.14. Vulkan support on Apple platforms depends on portability layers and their current state.

References:
- [Microsoft: DirectX Installation for Game Developers](https://learn.microsoft.com/en-us/windows/win32/dxtecharts/directx-setup-for-game-developers)
- [Apple: macOS Mojave release notes — OpenGL deprecation](https://developer.apple.com/documentation/macos-release-notes/macos-mojave-10_14-release-notes/)
- [Khronos: Vulkan platforms](https://docs.vulkan.org/guide/latest/platforms.html)

## Related documentation

- [Renderer Backends](../Rendering-Backends/README.md)
- [Performance and Legacy Compatibility](../Performance-Compatibility/README.md)
- [Platform Support](../Platform-Support/README.md)
- [2D Development](../2D-Development/README.md)
- [Surface System](../Surface-System/README.md)
- [Profiling and Debugging](../Profiling-Debugging/README.md)
