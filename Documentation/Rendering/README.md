# Relay Rendering System

[Back to the main README](../../README.md)

> **Status: Planned.** No renderer or graphics backend has been implemented.

## Goal

Relay should provide a modern, modular renderer while retaining a deliberately designed legacy path for older hardware and operating systems.

The renderer must scale with detected hardware capabilities. Advanced effects should be optional and should not be required to launch a basic game.

## Renderer architecture

The engine should separate renderer-independent scene and resource systems from graphics API backends. A game should select a compatible backend and feature profile at startup.

Potential backends:

- Legacy Direct3D 9 path for compatible Windows XP-era hardware.
- Newer Direct3D backend(s) for supported Windows versions.
- Vulkan backend for supported platforms and drivers.
- Limited software or headless paths for diagnostics and testing where practical.

The actual API list is subject to technical research and support testing. Windows XP cannot use modern graphics APIs that require newer operating systems; the legacy backend is therefore a separate implementation path, not merely a lower quality setting.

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

These are capability-dependent features, not a promise that all systems support them.

## GPU-first, not GPU-only

The GPU should handle graphics workloads when it is supported and efficient to do so. The CPU should prepare and orchestrate rendering, run gameplay and simulation, and handle tasks unsuitable for the GPU.

The engine should avoid offloading work when synchronization and data-transfer overhead outweigh the benefit. Integrated GPUs need memory-aware budgets and reduced-cost paths.

## CPU fallback

A lack of GPU support for a particular feature should disable or simplify that feature, not automatically crash the game. Some workloads can run on the CPU, but software rendering is not guaranteed to provide real-time performance.

## Graphics scalability

Developers should be able to configure resolution, render scale, textures, shadows, effects, lighting, LOD, draw distance, and other quality settings.

Relay should provide safe defaults based on capability detection while retaining developer and player control.

## Legacy support references

Microsoft documents DirectX 9.0c as available for Windows XP and explains that DirectX 10 is unavailable on XP. The Vulkan platform guide lists Windows 7 and later for Windows support. These constraints are why a separate legacy renderer is part of the plan:

- [Microsoft DirectX installation and OS versions](https://support.microsoft.com/en-us/windows/hardware/display-graphics/how-to-install-the-latest-version-of-directx)
- [Microsoft DirectX 9 FAQ](https://learn.microsoft.com/en-us/windows/win32/dxtecharts/directx-9-frequently-asked-questions)
- [Khronos Vulkan platforms](https://docs.vulkan.org/guide/latest/platforms.html)

## Related documentation

- [Performance and Legacy Compatibility](../Performance-Compatibility/README.md)
- [Surface System](../Surface-System/README.md)
- [Profiling and Debugging](../Profiling-Debugging/README.md)
