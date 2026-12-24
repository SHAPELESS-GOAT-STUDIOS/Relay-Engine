# Relay Engine — Modular Architecture

[Back to the main README](../../README.md)

> **Status: Planned architecture.** No module system has been implemented yet.

## Design goal

Modularity is a foundational requirement for Relay Engine. The goal is to make as much of the engine and development environment as practical replaceable, extensible, configurable, or independently maintainable.

"Everything is modular" is the design ambition; in practice, some low-level foundations will necessarily be shared. Dependencies and boundaries must be explicit rather than pretending every component can be removed without consequences.

## Planned module areas

Potential module boundaries include:

- **Platform services:** windows, input, filesystem, threading, and operating-system integration.
- **Rendering:** renderer backends, shaders, materials, lighting, and post-processing.
- **Physics:** collision queries, rigid bodies, constraints, and simulation.
- **Audio:** playback, spatial audio, mixers, DSP, and soundscapes.
- **World and entities:** scenes, entity lifecycle, properties, and entity communication.
- **Scripting:** C++ integration, C# hosting, and visual event graphs.
- **Networking:** transport, replication, sessions, and dedicated servers.
- **Assets:** importers, resource formats, dependency tracking, and packaging.
- **UI:** in-game interface rendering, menus, HUDs, and UI authoring.
- **Editor tools:** map editing, model viewing, material editing, sound tools, and inspectors.

## Module contract

A future module system should define:

1. A stable, documented interface.
2. A module manifest containing its name, version, engine compatibility, and dependencies.
3. Explicit startup, shutdown, and resource-lifetime rules.
4. Error reporting when a required module is missing or incompatible.
5. Versioned APIs and a compatibility policy.
6. Clear distinction between official, third-party, and proprietary modules.

## Replaceability

A developer should be able to replace a subsystem when its dependencies and public interfaces permit it. For example, a project might select a different physics implementation without rewriting its map editor or gameplay scripts.

Modules should not access one another's private internals as a shortcut. Shared functionality should go through documented interfaces.

## Tools as modules

Development tools should be usable in two ways:

- As standalone applications.
- As dockable panels hosted inside Relay Studio.

Where practical, both modes should host the same tool implementation and share the same project, asset, and engine services. Docking a tool should not require maintaining a second, unrelated implementation.

## Versioning and stability

The project will need separate versioning for the engine, SDK, modules, and game projects. API changes should be documented, and incompatible module combinations should be rejected with useful diagnostics.

## Open questions

- Static modules, dynamic libraries, or a combination?
- How will the module ABI remain stable across compiler and engine versions?
- Which modules are required by every game?
- How will modules be sandboxed or permissioned?
- How will proprietary modules interact with source-distributed components?

These questions remain open until technical prototyping begins.
