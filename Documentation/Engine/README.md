# Relay Engine — Engine Overview

[Back to the main README](../../README.md)

> **Status: Planned.** The engine described here does not exist yet. This document records the current design direction, not implemented functionality.

## What Relay Engine is intended to be

Relay Engine is an independent, modular game engine and development platform created by **SHAPELESS GOAT STUDIOS**. It takes inspiration from the workflows, systems, and development culture surrounding Source Engine while using its own independently written implementation.

Relay is not intended to be a Source Engine fork, a rebranded Source SDK, or a compatibility layer that requires Valve's engine code.

## Intended capabilities

The long-term design includes:

- A native C++ engine core.
- A replaceable, modular system architecture.
- A game runtime and a separate development environment.
- C++ and C# gameplay scripting.
- A row-and-event-based visual Event Editor inspired by Clickteam Fusion.
- A traditional entity input/output connection system.
- Map, model, material, audio, and asset development tools.
- Import support for selected Source Engine file formats.
- A migration tool to help convert eligible Source games and mods.
- A customizable game interface framework.
- A Base SDK, game-specific SDKs, and modding tools.
- Multiplayer and dedicated-server capabilities as long-term goals.

## Core concepts

### Engine and editor are separate

The runtime should be usable without requiring the full editor. Relay Studio will be a development application that communicates with the engine through documented interfaces.

### Modular systems

Major systems—such as rendering, physics, audio, scripting, networking, asset handling, and UI—should be independently replaceable or extendable where the architecture allows it.

### Multiple ways to build gameplay

Developers should be able to combine native C++, C#, the Relay Event Editor, and entity input/output connections. These systems should use shared engine APIs rather than becoming isolated scripting environments.

### A complete developer platform

Relay is intended to be more than a runtime. The project includes a Base SDK, tools, documentation, game-specific SDKs, and modding workflows.

## Technical choices still to be decided

The following are not finalized:

- Supported operating systems and minimum hardware.
- Graphics API and renderer architecture.
- Physics and audio dependencies.
- C# hosting/runtime strategy.
- Module ABI and versioning rules.
- Networking architecture.
- Build system and supported compilers.
- Exact Source format versions and compatibility targets.

These decisions should be documented before implementation depends on them.

## Non-goals

Relay is not intended to:

- Use Valve's proprietary Source Engine implementation.
- Claim universal Source game compatibility before it is demonstrated.
- Require developers to use only one scripting language.
- Force developers to use Relay's default game menus or HUD.
- Restrict games to first-person shooters or puzzle games.

## Related documentation

- [Modular Architecture](../Modularity/README.md)
- [Relay Studio](../Relay-Studio/README.md)
- [Scripting and Event Editor](../Scripting/README.md)
- [Base SDK and Game SDKs](../SDK/README.md)
- [Source Compatibility](../Source-Compatibility/README.md)
- [Development Roadmap](../../ROADMAP.md)
