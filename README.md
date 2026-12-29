# Relay Engine

**An independent game engine and development platform by SHAPELESS GOAT STUDIOS.**

> **Project status: Pre-development.** Relay Engine is currently a planned project. The engine, editor, SDK, tools, and runtime described here are design goals—not released or implemented software.

Relay Engine is envisioned as a fully modular C++ game engine inspired by the workflows and strengths of Valve's Source Engine and the accessibility of Clickteam Fusion. It aims to provide developers with a familiar, extensible environment for creating games while remaining an independently written engine with its own architecture, tools, runtime, and identity.

Planned capabilities include Source-inspired map and asset workflows, support for selected Source file formats, C++ and C# scripting, a Clickteam Fusion-inspired Event Editor, traditional entity input/output connections, a customizable game UI framework, a comprehensive SDK, a first-class 2D workflow, pluggable rendering backends, and cross-platform deployment.

Relay also places a strong emphasis on hardware scalability: the goal is to support a minimal legacy runtime profile while allowing newer hardware to use optional advanced features.

The project is intended for use by **SHAPELESS GOAT STUDIOS** and, subject to the eventual licensing and distribution model, other game developers.

## Documentation

Each area has its own README. These documents describe intended designs and may change as the project develops.

### Engine and platform

| Document | Description |
|---|---|
| [Engine Overview](Documentation/Engine/README.md) | The engine's purpose, runtime, major systems, and technical direction. |
| [Modular Architecture](Documentation/Modularity/README.md) | The plan for making engine systems and tools modular and replaceable. |
| [Performance and Legacy Compatibility](Documentation/Performance-Compatibility/README.md) | Low-end hardware, CPU/GPU budgets, capability tiers, and the Windows XP SP3 target. |
| [Platform Support](Documentation/Platform-Support/README.md) | Windows, Linux, macOS, iOS, Android, and the long-term console support strategy. |
| [Renderer Backends](Documentation/Rendering-Backends/README.md) | Pluggable graphics APIs, Direct3D history, Relay's own renderer, and software rendering. |
| [Rendering System](Documentation/Rendering/README.md) | Renderer architecture, graphics backends, scalable quality, and legacy rendering. |
| [2D Development](Documentation/2D-Development/README.md) | A first-class 2D workflow inspired by Clickteam Fusion. |
| [World Simulation](Documentation/World-Simulation/README.md) | Physics-driven objects, environmental changes, persistence, and world streaming. |
| [Map Editing and Map Formats](Documentation/Map-Formats/README.md) | Brashlex's planned dual-engine workflow and the VMF/BSP and RLF/DLE map pipelines. |
| [Surface System](Documentation/Surface-System/README.md) | Shared material and surface properties for physics, audio, projectiles, and effects. |
| [Animation System](Documentation/Animation/README.md) | Skeletal animation, IK, facial animation, ragdolls, and physics blending. |
| [Audio System](Documentation/Audio/README.md) | Spatial audio, soundscapes, acoustic effects, and sound authoring. |
| [Networking](Documentation/Networking/README.md) | Multiplayer, replication, dedicated servers, and network diagnostics. |

### Relay Studio and developer workflows

| Document | Description |
|---|---|
| [Relay Studio](Documentation/Relay-Studio/README.md) | The main development environment and its dockable/standalone tools. |
| [Development Tools](Documentation/Development-Tools/README.md) | Planned map, model, material, audio, compiling, and inspection tools. |
| [Asset Formats and External Tools](Documentation/Asset-Formats/README.md) | Relay's planned native asset formats, Blender export workflow, and independently maintained format projects. |
| [Relay File Format Catalog](Documentation/File-Formats/README.md) | Master catalogue of project/editor files, tool authoring formats, compiled runtime formats, packages, saves, and generated data. |
| [Scripting and Event Editor](Documentation/Scripting/README.md) | C++, C#, Fusion-inspired event programming, and entity I/O. |
| [Cross-Platform Export](Documentation/Cross-Platform-Export/README.md) | Build presets, shared gameplay code, platform adapters, and mobile input/UI adaptation. |
| [Live Development](Documentation/Live-Development/README.md) | Planned hot reload and runtime editing workflows. |
| [Profiling and Debugging](Documentation/Profiling-Debugging/README.md) | Performance diagnostics, crash reporting, replay, and inspection. |
| [Testing Framework](Documentation/Testing/README.md) | Automated engine, asset, map, AI, and gameplay tests. |
| [Relay Sandbox Template](Documentation/Relay-Sandbox/README.md) | Planned playable demonstration game and learning project. |
| [Startup Sequence](Documentation/Startup-Sequence/README.md) | Default Relay intro animation and per-game customization. |

### Compatibility and game development

| Document | Description |
|---|---|
| [Source Compatibility](Documentation/Source-Compatibility/README.md) | Planned support for Source formats, assets, and workflows. |
| [Source Migration Tool](Documentation/Source-Migration/README.md) | The long-term plan for migrating eligible Source games and mods into Relay. |
| [Portal 2 Compatibility Research](Documentation/Portal2-Compatibility/README.md) | A separate long-term technical research concept and possible compatibility test project. |
| [Base SDK and Game SDKs](Documentation/SDK/README.md) | Engine source distribution, APIs, tools, game SDKs, and modding SDKs. |
| [Relay UI](Documentation/Relay-UI/README.md) | The default Source 2004-inspired game interface and full customization system. |
| [Relay AI](Documentation/Relay-AI/README.md) | NPC intelligence, decision systems, perception, memory, and debugging. |
| [Dynamic Navigation](Documentation/Navigation/README.md) | Static navigation, localized updates, dynamic obstacles, and crowd behavior. |
| [Modding](Documentation/Modding/README.md) | Planned game modification, extension, packaging, and distribution workflows. |
| [Project Protection](Documentation/Protection/README.md) | Developer-controlled project protection, Allow Decomp, and AI policy goals. |

### GUI demonstration and repository files

| Document | Description |
|---|---|
| [GUI Preview Design](Documentation/GUI-Preview/README.md) | Application catalog, frontend variants, docking behavior, and UI demo scope. |
| [GUI Preview Overview](README-GUI-PREVIEW.md) | Quick overview of the initial Visual Studio solution and applications. |
| [Build Instructions](Build/README.md) | Visual Studio 2026 configurations, dependencies, and output layout. |
| [Source Tree](src/README.md) | Overview of modern and legacy application source directories. |
| [Modern UI Host](src/Modern/README.md) | Qt 6 Windows 10/11 frontend. |
| [Legacy UI Host](src/Legacy/README.md) | Native Win32 Windows XP-compatible frontend. |
| [Resource Files](Resources/README.md) | Branding, themes, icons, layouts, and localization. |
| [Branding Resources](Resources/Branding/README.md) | Relay and studio branding placeholders. |
| [Icon Resources](Resources/Icons/README.md) | Planned original application icon resources. |

### Legal and project planning

| Document | Description |
|---|---|
| [Legal Documents](Legal/README.md) | Licensing notes and the preliminary EULA draft. |
| [Development Roadmap](ROADMAP.md) | Proposed development stages and milestones. |
| [Contributing](CONTRIBUTING.md) | Current expectations for discussion and future contributions. |
| [Code of Conduct](CODE_OF_CONDUCT.md) | Community participation guidelines. |
| [Security Policy](SECURITY.md) | How to report potential security issues. |
| [Preliminary EULA](Legal/RELAY-EULA-DRAFT.md) | A non-final draft for planning purposes only. |


## External tools and format projects

Relay is intended to work with selected external creation tools and independently maintained file-format projects. These projects have their own releases, SDKs, licenses, and support policies; linking to them does not mean they are included in Relay or maintained by the Relay repository.

| Project | Role in the Relay workflow | Link |
|---|---|---|
| [Blender](https://www.blender.org/) | External 3D authoring application. Relay plans to provide an exporter rather than build a separate modelling application. | [Official website](https://www.blender.org/) |
| MozAluz RBGI Tools | Official applications for viewing and editing `.RBGI` files. | [Tools website](https://sonicfantech.org/Site/MozAluz-RBGITools/) |
| RBGI Format SDK | Public SDK / shared format library for reading, writing, and validating `.RBGI` files. | [GitHub repository](https://github.com/sonicFanTech/RBGIFormat-SDK) |

See [Asset Formats and External Tools](Documentation/Asset-Formats/README.md) for the planned Relay format ecosystem, and [Map Editing and Map Formats](Documentation/Map-Formats/README.md) for Brashlex's planned Source 1 and Relay map workflows.

## Important project principles

- **Independent implementation:** Relay Engine is intended to be written independently. It will not use Valve's proprietary Source Engine code.
- **Modularity:** Major engine systems and development tools should be replaceable, extensible modules wherever practical.
- **Developer access:** The planned Base SDK is intended to ship source code for the distributable engine components alongside development tools and APIs. Some separately identified protection components may remain proprietary.
- **Multiple workflows:** Developers should be able to use C++, C#, a row-and-event-based visual Event Editor, and Source-style entity I/O.
- **2D and 3D:** Both 2D and 3D games should be first-class project types, with the 2D workflow emphasizing Fusion-inspired visual development.
- **Customization:** Games should be able to keep Relay's default interface or replace their menus, HUD, startup sequence, and other UI elements.
- **Scalability:** Relay should scale down to legacy hardware and supported older operating systems while offering optional advanced features on newer systems.
- **Backend choice:** Developers should be able to select among supported rendering backends, including Relay's own planned renderer.
- **Cross-platform projects:** Shared game code should be reusable across supported platforms, with platform-specific details handled by adapters, export modules, and explicit overrides where needed.
- **Graceful degradation:** Missing hardware features should use a documented fallback where practical, not cause an automatic crash.
- **Compatibility as a feature:** Source format support and migration are goals, not a claim that every Source game will run or convert perfectly.
- **Respect for creators:** Tools and policies should respect game developers' intellectual property and published permissions.

## Disclaimer

Relay Engine is an independent project concept from SHAPELESS GOAT STUDIOS. It is not affiliated with, endorsed by, or sponsored by Valve Corporation. References to Source Engine formats, products, and technologies identify compatibility goals only. No Valve code or proprietary Valve assets are included or authorized by this repository.

Portal 2 compatibility is a separate long-term research concept. Possession of third-party source code or assets does not by itself grant permission to port or redistribute them.

**Nothing in this repository should be taken as evidence that a planned feature is already implemented or that a software release is available.**
