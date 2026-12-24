# Relay Development Tools

[Back to the main README](../../README.md)

> **Status: Planned.** The tools listed here are design goals and are not currently available.

## Overview

Relay Engine is intended to ship with a collection of specialized development tools. Each major tool should be usable independently and, where supported, docked inside Relay Studio.

## Planned tools

| Tool | Intended purpose |
|---|---|
| Relay Studio | Main development environment and workspace host. |
| Relay Map Editor | Create and edit maps, geometry, entities, and world layout. |
| Relay Model Viewer | Inspect models, skeletons, animations, attachments, and collision data. |
| Relay Material Editor | Create and inspect materials and shader parameters. |
| Relay Texture Tools | Preview, convert, validate, and inspect texture assets. |
| Relay Sound Editor | Preview audio, inspect metadata, and configure sound behavior. |
| Relay UI Designer | Create menus, HUDs, settings pages, and other game interfaces. |
| Relay Compiler | Build maps and process game assets into runtime-ready data. |
| Relay Package Manager | Assemble and validate game and mod packages. |
| Relay Source Migration Tool | Assist with importing eligible Source games and modifications. |
| Relay Decompiler | Inspect or reconstruct Relay project data only when permitted by the applicable project protection policy. |

## Map Editor

The map editor should provide 2D orthographic views, a 3D viewport, brush and object tools, entity placement, material assignment, object properties, and map validation.

## Model Viewer

The model viewer should inspect geometry, skeletons, animations, attachments, hitboxes, materials, and collision representations. It should support Relay-native assets and selected imported formats.

## Material and texture tools

The material workflow should expose shader choices and material parameters visually. Texture tools should help inspect source assets, dimensions, mipmaps, compression, and conversion status.

## Sound Editor

The sound workflow should support audio preview, spatialization settings, sound definitions, soundscapes, and mixer/DSP configuration where supported by the engine.

## Compiler and packaging tools

Compilation should be reproducible, report errors clearly, and identify source assets that are missing or incompatible. Packaging should validate references and include only files permitted for redistribution.

## Standalone and docked modes

A tool should not need a separate codebase to support both modes. Relay Studio should be able to host tools through a common tool interface, while each tool can also provide a standalone entry point.

## Naming

Names such as Relay Hammer and Relay Faceposer are working concepts only. Final names should be chosen after the tool scopes and visual identities are established.
