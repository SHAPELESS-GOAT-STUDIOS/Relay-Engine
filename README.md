# Relay Engine

**An independent game engine and development platform by SHAPELESS GOAT STUDIOS.**

> **Project status: Pre-development.** Relay Engine is currently a planned project. The engine, editor, SDK, tools, and runtime described here are goals and design plans—not released or implemented software.

Relay Engine is envisioned as a fully modular C++ game engine inspired by the workflows and strengths of Valve's Source Engine. It aims to provide developers with a familiar, extensible environment for creating games while remaining an independently written engine with its own architecture, tools, runtime, and identity.

Planned capabilities include Source-inspired map and asset workflows, support for selected Source file formats, C++ and C# scripting, a Clickteam Fusion-inspired Event Editor, traditional entity input/output connections, a customizable game UI framework, and a comprehensive SDK.

The project is intended for use by **SHAPELESS GOAT STUDIOS** and, subject to the eventual licensing and distribution model, other game developers.

## Documentation

Each area has its own README. These documents describe intended designs and may change as the project develops.

| Document | Description |
|---|---|
| [Engine Overview](Documentation/Engine/README.md) | The engine's purpose, runtime, major systems, and technical direction. |
| [Modular Architecture](Documentation/Modularity/README.md) | The plan for making engine systems and tools modular and replaceable. |
| [Relay Studio](Documentation/Relay-Studio/README.md) | The main development environment and its dockable/standalone tools. |
| [Development Tools](Documentation/Development-Tools/README.md) | Planned map, model, material, audio, compiling, and inspection tools. |
| [Scripting and Event Editor](Documentation/Scripting/README.md) | C++, C#, Fusion-inspired event programming, and entity I/O. |
| [Source Compatibility](Documentation/Source-Compatibility/README.md) | Planned support for Source formats, assets, and workflows. |
| [Source Migration Tool](Documentation/Source-Migration/README.md) | The long-term plan for migrating Source games and mods into Relay. |
| [Base SDK and Game SDKs](Documentation/SDK/README.md) | Engine source distribution, APIs, tools, game SDKs, and modding SDKs. |
| [Relay UI](Documentation/Relay-UI/README.md) | The default Source 2004-inspired game interface and full customization system. |
| [Modding](Documentation/Modding/README.md) | Planned game modification, extension, packaging, and distribution workflows. |
| [Project Protection](Documentation/Protection/README.md) | Developer-controlled project protection, Allow Decomp, and AI policy goals. |
| [Legal Documents](Legal/README.md) | Licensing notes and the preliminary EULA draft. |

## Project planning

- [Development Roadmap](ROADMAP.md) — proposed stages and milestones.
- [Contributing](CONTRIBUTING.md) — current expectations for discussion and future contributions.
- [Preliminary EULA](Legal/RELAY-EULA-DRAFT.md) — a non-final draft for planning purposes only.

## Important project principles

- **Independent implementation:** Relay Engine is intended to be written independently. It will not use Valve's proprietary Source Engine code.
- **Modularity:** Major engine systems and development tools should be replaceable, extensible modules wherever practical.
- **Developer access:** The planned Base SDK is intended to ship source code for the distributable engine components alongside development tools and APIs. Some separately identified protection components may remain proprietary.
- **Multiple workflows:** Developers should be able to use C++, C#, a row-and-event-based visual Event Editor, and Source-style entity I/O.
- **Customization:** Games should be able to keep Relay's default interface or replace their menus, HUD, and other UI elements.
- **Compatibility as a feature:** Source format support and migration are goals, not a claim that every Source game will run or convert perfectly.
- **Respect for creators:** Tools and policies should respect game developers' intellectual property and published permissions.

## Disclaimer

Relay Engine is an independent project concept from SHAPELESS GOAT STUDIOS. It is not affiliated with, endorsed by, or sponsored by Valve Corporation. References to Source Engine formats, products, and technologies identify compatibility goals only. No Valve code or proprietary Valve assets are included or authorized by this repository.

**Nothing in this repository should be taken as evidence that a planned feature is already implemented or that a software release is available.**
