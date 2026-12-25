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
| Mobile | Supported iOS and Android devices | Touch input, mobile lifecycle, memory/thermal budgets, and mobile renderer paths. |
| Headless | Supported server or test environment without a graphics device | Dedicated server, automated tests, asset validation, or command-line tools where supported. |

The actual operating-system, device, architecture, and hardware matrix will be published only after tests confirm it.

## Rendering backends

Relay should support multiple graphics backends behind a shared renderer interface. This may include legacy and modern Direct3D, Vulkan, OpenGL/OpenGL ES, Metal, Relay's own renderer, and limited software rendering where practical.

DirectX 6.1 is a DirectX SDK/runtime release label, not a current-style Direct3D API version. Relay's historical compatibility research should identify individual Direct3D interfaces accurately. See [Renderer Backends](../Rendering-Backends/README.md) for the planned API families and platform constraints.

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

The renderer should detect the GPU and supported features, use capability-based rendering paths, keep work within configurable budgets, avoid unnecessary CPU/GPU synchronization, use lower-cost paths on integrated GPUs, and report unavailable features instead of crashing.

## Integrated graphics and shared memory

An integrated GPU may share system memory and CPU package power/thermal limits. Relay should detect available graphics capabilities and adapt quality, texture sizes, render targets, shadow quality, effects, and workload budgets.

A system with integrated graphics should not be treated as if it had the same dedicated memory bandwidth as a discrete GPU. At the same time, Relay should not disable all GPU acceleration merely because the GPU is integrated.

## Scalability controls

Games should be able to provide quality presets and granular controls such as resolution, render scale, texture and streaming budgets, shadows, lighting, reflections, particles, model detail, draw distance, physics update rates, NPC/AI budgets, audio voice limits, and background streaming budgets.

The engine should also provide automatic recommendations based on detected capabilities, while allowing the developer and player to override them.

## Memory and resource budgets

Memory must be budgeted explicitly. Relay should track allocations, avoid unbounded caches, stream large resources where appropriate, and provide predictable behavior when memory is limited.

If the system approaches a configured budget, Relay should reduce optional work, evict eligible caches, delay nonessential loading, or present a clear error. It should not silently corrupt data or continue allocating without limits.

## Reliability and graceful degradation

The goal is to minimize stalls, lag, and crashes, but no engine can guarantee zero lag or zero crashes on every possible hardware, driver, operating system, and device combination.

Relay should validate capabilities at startup, use fallback paths where practical, detect device loss, validate assets, use bounded queues, isolate optional modules where practical, and capture useful diagnostics.

## Legacy operating-system support

Windows XP SP3 is a planned minimum target for a minimal runtime profile, not a claim of current compatibility. XP reached end of support on April 8, 2014:
- [Microsoft Windows XP lifecycle](https://learn.microsoft.com/lifecycle/products/windows-xp)

The project must separately validate runtime, renderer, driver, audio, input, compiler/runtime, installer, and security compatibility.

Microsoft's current documentation notes that Visual Studio 2019 and later default toolsets do not include Windows XP targeting; the Visual Studio 2017 v141_xp toolset is available for XP-targeted C++ development:
- [Microsoft: Configuring Programs for Windows XP](https://learn.microsoft.com/en-us/cpp/build/configuring-programs-for-windows-xp)

The minimal game runtime is the first priority for legacy compatibility. Relay Studio and optional advanced tools may have additional requirements. A modern editor should still be able to build for a supported legacy runtime target when the project configuration permits it.

## Cross-platform performance

Mobile and console-class hardware require additional platform-specific budgets. Mobile profiles should account for shared memory, thermal throttling, battery use, suspend/resume, and touch interaction. Console profiles must be based on authorized platform SDKs and actual target hardware.

See [Platform Support](../Platform-Support/README.md) and [Cross-Platform Export](../Cross-Platform-Export/README.md).

## Testing matrix

A future test lab should include single-core/dual-core configurations where available, older multi-core CPUs, integrated/discrete GPUs, low-memory configurations, different drivers, XP SP3 and later Windows versions, supported Linux/macOS/mobile targets, headless tests, and long-running stability tests.

## Related documentation

- [Platform Support](../Platform-Support/README.md)
- [Cross-Platform Export](../Cross-Platform-Export/README.md)
- [Renderer Backends](../Rendering-Backends/README.md)
- [Profiling and Debugging](../Profiling-Debugging/README.md)
- [Testing Framework](../Testing/README.md)
- [Development Roadmap](../../ROADMAP.md)
