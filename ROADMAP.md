# Relay Engine — Roadmap

[Back to the main README](README.md)

> **Status: Planning roadmap.** No engine implementation or release dates are currently committed. Stages may change as research and prototyping reveal technical requirements.

## Stage 0 — Project documentation and direction

- [x] Establish the Relay Engine project identity.
- [x] Create the GitHub repository under SHAPELESS GOAT STUDIOS.
- [x] Document the initial project vision and systems.
- [x] Add design documents for the expanded engine systems and compatibility goals.
- [x] Document planned 2D, cross-platform, and renderer-backend directions.
- [x] Commit the initial Visual Studio 2026 GUI-only solution and legacy/modern UI host source.
- [ ] Build both UI variants on Windows and resolve compiler/linker issues.
- [ ] Test the legacy Win32 preview on Windows XP SP3 and later Windows versions.
- [ ] Test the Qt preview on Windows 10 1809 and Windows 11.
- [ ] Review and refine the repository documentation.
- [ ] Select the initial source-distribution and proprietary licensing model.
- [ ] Define the first supported platform and exact OS/hardware matrix.
- [ ] Decide whether Windows XP SP3 is a supported baseline for the runtime, editor, tools, or a defined subset.
- [ ] Decide the initial Direct3D, OpenGL, Vulkan, and native Apple renderer targets.
- [ ] Record technical decision documents for core architecture.

## Stage 1 — Technical foundations

- [ ] Select compiler, language standard, build system, and dependency policy.
- [ ] Research legacy compiler/runtime support required by the Windows XP SP3 target.
- [ ] Prototype application and platform services behind a platform abstraction.
- [ ] Define resource ownership, logging, errors, and diagnostics.
- [ ] Define engine module boundaries and versioning.
- [ ] Design a capability-detection and fallback system.
- [ ] Define CPU job scheduling, worker budgets, and task priorities.
- [ ] Define renderer backend abstraction and legacy/modern feature separation.
- [ ] Define platform abstraction for windowing, files, input, audio, and application lifecycle.
- [ ] Establish automated tests and continuous integration.
- [ ] Create a minimal runtime prototype.

## Stage 2 — Runtime, rendering, and performance foundations

- [ ] Windowing and input.
- [ ] Basic renderer and world display.
- [ ] Prototype Relay's own renderer architecture.
- [ ] Prototype a legacy Direct3D path for compatible Windows hardware.
- [ ] Research historical Direct3D 6/7/8 support and its practical value.
- [ ] Prototype Direct3D 9 for compatible legacy Windows targets.
- [ ] Prototype a modern Direct3D backend for supported Windows systems.
- [ ] Prototype Vulkan and/or OpenGL on selected Windows/Linux targets.
- [ ] Research a native Metal backend for supported Apple targets.
- [ ] Define optional software-rendering capabilities and limits.
- [ ] Resource and asset management with memory budgets.
- [ ] Entity and object lifecycle.
- [ ] Basic physics and collision integration.
- [ ] Basic audio playback.
- [ ] CPU worker pool and frame/task budgets.
- [ ] Runtime configuration and packaging.
- [ ] Build and test low-end hardware profiles.
- [ ] Implement structured error handling and graceful fallback paths.

## Stage 3 — Relay Studio and cross-platform build foundations

- [ ] Select the editor UI technology.
- [ ] Build project creation and management.
- [ ] Implement document handling and workspace layouts.
- [ ] Prototype docking and standalone tool hosting.
- [ ] Create a basic viewport and object inspector.
- [ ] Connect the editor to the runtime through documented interfaces.
- [ ] Define which editor features can run on legacy operating systems.
- [ ] Design platform export presets and target profiles.
- [ ] Define architecture-specific builds such as x86, x64, and ARM64 where supported.
- [ ] Integrate official platform toolchains without attempting to bypass vendor requirements.

## Stage 4 — World editing, 2D, and gameplay

- [ ] Implement map and scene editing foundations.
- [ ] Define entity properties and definitions.
- [ ] Implement entity input/output.
- [ ] Prototype the Clickteam Fusion-inspired Event Editor.
- [ ] Establish C++ gameplay extension interfaces.
- [ ] Establish C# scripting integration.
- [ ] Define interoperability between scripting systems.
- [ ] Prototype the dedicated 2D project workflow.
- [ ] Implement sprite, animation, tilemap, and 2D physics foundations.
- [ ] Implement the initial Relay Sandbox project template.
- [ ] Add the configurable Relay startup sequence.
- [ ] Prototype action-based input mapping for keyboard, mouse, controller, and touch.

## Stage 5 — Asset pipeline and SDK

- [ ] Define Relay-native asset formats and project structure.
- [ ] Build asset import and compilation tools.
- [ ] Implement model, material, texture, and sound workflows.
- [ ] Build the Base SDK packaging.
- [ ] Publish API documentation and sample projects.
- [ ] Establish SDK and module versioning.
- [ ] Add platform-aware asset conversion and validation.

## Stage 6 — Source compatibility

- [ ] Research and document target Source format versions.
- [ ] Build test fixtures and independent format readers.
- [ ] Add VMF import.
- [ ] Add supported BSP import.
- [ ] Add VTF and VMT import.
- [ ] Add supported MDL and companion-file import.
- [ ] Add VPK browsing and extraction.
- [ ] Implement compatibility profiles and diagnostics.

## Stage 7 — Advanced development systems

- [ ] Expand the map editor.
- [ ] Add standalone and dockable model viewer.
- [ ] Add material and texture tools.
- [ ] Add sound editor and soundscape tools.
- [ ] Add Relay UI Designer.
- [ ] Add compiler, validation, and package manager.
- [ ] Add game-specific SDK and modding workflows.
- [ ] Implement the unified Surface System.
- [ ] Implement animation, IK, and ragdoll integration.
- [ ] Expand dynamic world simulation and persistence.
- [ ] Build AI and dynamic navigation debugging tools.
- [ ] Add performance profiler and runtime replay diagnostics.
- [ ] Add automated testing framework.
- [ ] Add live development and safe hot-reload workflows.
- [ ] Add networking and dedicated-server capabilities.

## Stage 8 — AI and world behavior

- [ ] Implement AI behavior and perception foundations.
- [ ] Add NPC memory, goals, and task systems.
- [ ] Add dynamic obstacles and localized navigation updates.
- [ ] Add crowd navigation and tactical path queries.
- [ ] Add world interaction and simulation budgets.
- [ ] Validate NPC and world behavior on low-end hardware.

## Stage 9 — Platform export and compatibility

- [ ] Validate Windows target matrix and renderer/API pairings.
- [ ] Validate selected Linux distributions and packaging.
- [ ] Validate selected macOS versions and CPU architectures.
- [ ] Add Android build/export support with mobile lifecycle and input handling.
- [ ] Add iOS build/export support with Apple's toolchain, signing, and deployment requirements.
- [ ] Research console platform support through authorized developer programs.
- [ ] Add platform-specific UI/input review and validation tools.
- [ ] Test shared gameplay code across multiple platform builds.

## Stage 10 — Migration and protection

- [ ] Prototype Source-to-Relay migration reporting.
- [ ] Add asset and map conversion profiles.
- [ ] Add game-specific entity migration support.
- [ ] Define project protection metadata and Allow Decomp.
- [ ] Implement official-tool enforcement with documented limitations.
- [ ] Define opt-in AI integration and project-data privacy requirements.
- [ ] Begin separate Portal 2 compatibility research only with appropriate rights to the materials used.

## Stage 11 — Preview release

- [ ] Complete license and legal review.
- [ ] Publish SDK, runtime, and component distribution terms.
- [ ] Prepare sample projects and tutorials.
- [ ] Validate installation, updates, and project migration.
- [ ] Test the published operating-system, platform, and hardware matrix.
- [ ] Run developer testing and document known limitations.
- [ ] Publish a preview only when the project is usable and supportable.

## Roadmap policy

A checked item means the documented task is complete and verifiable. Planned items are not promises of a release date or guarantees of final implementation.
