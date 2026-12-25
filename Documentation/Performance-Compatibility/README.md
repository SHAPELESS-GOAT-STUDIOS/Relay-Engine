# Relay Adaptive Performance and Legacy Compatibility

[Back to the main README](../../README.md)

> **Status: Planned design goal.** No performance scheduler, legacy renderer, or operating-system compatibility layer has been implemented or validated yet.

## Design principle

Relay Engine should scale down gracefully. A developer or player using an older PC should not be forced to use a modern GPU or a recent version of Windows just to run a basic Relay game.

The long-term compatibility target is **Windows XP Service Pack 3 (32-bit)** for a minimal runtime profile, subject to hardware, driver, compiler, and dependency validation. Newer operating systems and hardware should unlock additional rendering features and tools without making those features mandatory for every game.

Windows XP SP3 is an ambitious legacy target. This repository does not currently claim that Relay runs on XP or on every machine. Each supported combination must be tested and listed explicitly.

## Compatibility tiers

Relay should use capability detection rather than relying only on operating-system version checks.

| Tier | Intended environment | Expected behavior |
|---|---|---|
| Legacy | Windows XP SP3, compatible 32-bit hardware and drivers | Minimal runtime, legacy renderer, reduced memory and graphics feature set. |
| Classic | Later Windows versions and older discrete/integrated GPUs | Broader graphics and audio features with scalable quality. |
| Modern | Current Windows versions and modern GPUs | Optional modern rendering, compute features, larger worlds, and higher quality. |
| Headless | Supported server or test environment without a graphics device | Dedicated server, automated tests, asset validation, or command-line tools where supported. |

The actual operating-system and hardware matrix will be published only after tests confirm it.

## Rendering backends

The renderer should be an abstraction with multiple backends. The engine must not assume that a modern graphics API exists.

Potential backends include:

- **Legacy Direct3D 9 path:** A possible baseline for compatible Windows XP hardware.
- **Modern Direct3D path:** Optional newer Windows renderer backends for supported operating systems and drivers.
- **Vulkan path:** Optional backend for supported operating systems and drivers.
- **Software or headless fallback:** Limited fallback for tools, tests, or diagnostic rendering where practical. Software rendering should not be assumed to provide acceptable real-time 3D performance.

Microsoft documents DirectX 9.0c for Windows XP and notes that DirectX 10 is not available on XP. Current Vulkan Windows platform guidance lists Windows 7 and later, not Windows XP. Relay therefore needs a separate legacy path if XP support is retained:
- [Microsoft: DirectX versions by Windows version](https://support.microsoft.com/en-us/windows/hardware/display-graphics/how-to-install-the-latest-version-of-directx)
- [Microsoft: DirectX 9 FAQ](https://learn.microsoft.com/en-us/windows/win32/dxtecharts/directx-9-frequently-asked-questions)
- [Khronos Vulkan platform support](https://docs.vulkan.org/guide/latest/platforms.html)

Modern rendering features must be optional. A game should be able to select a compatible renderer and feature profile rather than fail at startup because a newer API is missing.

## CPU and GPU workload policy

Relay should use the GPU for work that is well suited to graphics hardware and supported by the selected backend. The CPU remains responsible for gameplay, orchestration, simulation, resource management, and tasks that are not suitable for GPU execution.

GPU offload is not automatically faster. Transfers, synchronization, driver overhead, and integrated-GPU memory sharing can make some workloads more expensive. Relay should measure and select appropriate paths rather than sending every task to the GPU.

### CPU scheduling

The engine should avoid pinning critical work to one core. A future task scheduler should support:

- A worker pool with work distribution and work stealing.
- Parallel execution for jobs that can safely run independently.
- Frame-time and task budgets.
- Priorities for input, simulation, rendering preparation, audio, background streaming, and editor tasks.
- Configurable worker counts and optional CPU affinity.
- Avoiding unnecessary thread creation and destruction.
- Avoiding busy-wait loops and uncontrolled background work.
- Leaving CPU time for the operating system, drivers, and other applications.
- Graceful degradation when only one or two usable cores are available.

"Use all cores" should mean making safe use of available parallelism, not saturating every core continuously. The default policy should preserve responsiveness and avoid taking the whole CPU.

### GPU scheduling

The renderer should:

- Detect the actual GPU and supported features.
- Use capability-based rendering paths.
- Keep GPU work within a configurable frame budget.
- Avoid unnecessary CPU/GPU synchronization.
- Avoid transferring large amounts of data for workloads that are cheaper on the CPU.
- Use lower-cost paths on integrated GPUs.
- Offer a CPU fallback for selected non-graphics tasks when practical.
- Report when a feature is unavailable rather than crashing.

## Integrated graphics and shared memory

An integrated GPU may share system memory and CPU package power/thermal limits. Relay should detect the available graphics capabilities and adapt quality, texture sizes, render targets, shadow quality, effects, and workload budgets.

A system with integrated graphics should not be treated as if it had the same dedicated memory bandwidth as a discrete GPU. At the same time, Relay should not disable all GPU acceleration merely because the GPU is integrated.

## Scalability controls

Games should be able to provide quality presets and granular controls such as:

- Resolution and render scale.
- Texture quality and streaming budgets.
- Shadow quality and distance.
- Lighting and reflection quality.
- Particle and effect density.
- Model and world detail.
- Draw distance and level of detail.
- Physics update rate and object limits.
- NPC count and AI update budgets.
- Audio voice limits and DSP quality.
- Background streaming and prefetching budgets.

The engine should also provide automatic recommendations based on detected capabilities, while allowing the player or developer to override them.

## Memory and resource budgets

Memory must be budgeted explicitly. Relay should track allocations, avoid unbounded caches, stream large resources where appropriate, and provide predictable behavior when memory is limited.

If the system approaches a configured budget, Relay should reduce optional work, evict eligible caches, delay nonessential loading, or present a clear error. It should not silently corrupt data or continue allocating without limits.

## Reliability and graceful degradation

The goal is to minimize stalls, lag, and crashes, but no engine can guarantee zero lag or zero crashes on every possible hardware and driver combination.

Relay should be designed to fail safely:

- Validate hardware and driver capabilities at startup.
- Use fallback paths when optional features fail.
- Detect device loss and recover where supported.
- Validate assets and configuration before loading.
- Use bounded queues and memory budgets.
- Isolate optional modules where practical.
- Capture useful crash and diagnostic information.
- Never treat a missing modern feature as a fatal error when a supported fallback exists.

## Legacy operating-system support

Windows XP SP3 is a planned minimum target, not a claim of current compatibility. XP reached end of support on April 8, 2014:
- [Microsoft Windows XP lifecycle](https://learn.microsoft.com/lifecycle/products/windows-xp)

The project must separately validate:

- Runtime compatibility.
- Renderer and graphics driver compatibility.
- Audio and input compatibility.
- C/C++ runtime and compiler compatibility.
- Installer and packaging compatibility.
- Editor and SDK compatibility.
- Security implications of running on unsupported operating systems.

The minimal game runtime is the first priority for legacy compatibility. Relay Studio and optional advanced tools may have additional requirements if their UI frameworks or dependencies cannot support XP. Such requirements must be clearly documented, and a modern editor should still be able to build a game for the legacy runtime when the target profile supports it.

## Testing matrix

A future test lab should include:

- Single-core and dual-core CPU configurations where available.
- Older multi-core CPUs.
- Integrated and discrete GPUs.
- Low-memory configurations.
- Different graphics driver versions.
- XP SP3 and later Windows versions.
- CPU-only or headless test modes for non-rendering components.
- Long-running stability and resource-leak tests.

## Related documentation

- [Rendering System](../Rendering/README.md)
- [Profiling and Debugging](../Profiling-Debugging/README.md)
- [Testing Framework](../Testing/README.md)
- [Development Roadmap](../../ROADMAP.md)
