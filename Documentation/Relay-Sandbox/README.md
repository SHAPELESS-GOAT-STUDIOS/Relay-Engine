# Relay Sandbox Template

[Back to the main README](../../README.md)

> **Status: Planned project template.** No Relay Sandbox game exists yet.

## Purpose

Relay Sandbox is intended to be a simple, playable demonstration game shipped as an official project template. Its purpose is to show what Relay Engine can do and provide developers with a working project to inspect, modify, and learn from.

It should be a small, focused example rather than a full commercial game or a replacement for a complete game SDK.

## Planned features

- First-person or third-person player controller.
- Physics props that can be picked up, dropped, thrown, stacked, and constrained.
- Object spawning and deletion tools.
- NPC spawning and behavior demonstrations.
- Dynamic navigation and pathfinding demonstrations.
- Doors, buttons, switches, elevators, and machinery.
- Breakable objects and selected environmental interactions.
- Basic vehicles where supported.
- Audio, soundscapes, and surface-dependent footsteps.
- Example C++ and C# gameplay code.
- Example Clickteam Fusion-inspired Event Editor logic.
- Source-style entity input/output examples.
- Default Relay menus and HUD.
- In-game developer console and diagnostics.

## Developer Sandbox mode

A dedicated developer mode should allow authorized users to:

- Spawn and remove test entities.
- Inspect selected objects.
- Change exposed entity properties.
- Observe entity inputs, outputs, and variables.
- Inspect NPC state and navigation.
- View physics and collision debugging.
- Trigger example events.
- Test scripts and selected live-editing features.

Developer tools must be clearly separated from normal player-facing gameplay.

## Demonstration maps

The project may include compact test areas for:

- Physics and object interaction.
- NPC navigation and squad behavior.
- Dynamic obstacles and doors.
- Surface behavior.
- Animation and ragdoll transitions.
- Audio and environmental effects.
- Lighting and rendering scalability.
- Multiplayer behavior when the networking layer is ready.

## Hardware profiles

Relay Sandbox should include low, medium, and high-quality profiles. It should also demonstrate how a project can run using the legacy renderer and reduced resource budgets where supported.

The Sandbox must not require every advanced Relay feature to be enabled.

## Learning value

The template should contain clearly named example entities, scripts, events, and maps. Developers should be able to open the project in Relay Studio and understand how its gameplay works.

## Distribution

The template should use original or properly licensed assets. It must not include third-party game assets merely because Relay supports their file formats.
