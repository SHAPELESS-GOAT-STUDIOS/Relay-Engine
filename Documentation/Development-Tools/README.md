# Relay Development Tools

[Back to the main README](../../README.md)

> **Status: Planned.** The tools listed here are design goals and are not currently available.

## Overview

Relay Engine is intended to ship with a collection of specialized development tools. Each major tool should be usable independently and, where supported, docked inside Relay Studio.

## Planned tools

| Tool | Intended purpose |
|---|---|
| Relay Studio | Main development environment and workspace host. |
| Brashlex 2013 ++ | Shared map editor for Source 1 and Relay Engine, using separate map document and compilation pipelines without changing the editor UI. |
| Relay Model Viewer | Inspect models, skeletons, animations, attachments, and collision data. |
| Relay Asset Exporter | Planned Blender add-on/export workflow for converting Blender scenes and model components into Relay-native asset files. |
| Relay Material Editor | Create and inspect materials and shader parameters. |
| Relay Texture Tools | Preview, convert, validate, and inspect texture assets. |
| Relay Sound Editor | Preview audio, inspect metadata, and configure sound behavior. |
| Relay UI Designer | Create menus, HUDs, settings pages, and other game interfaces. |
| Relay Compiler | Build maps and process game assets into runtime-ready data. |
| Relay Package Manager | Assemble and validate game and mod packages. |
| Relay Source Migration Tool | Assist with importing eligible Source games and modifications. |
| Relay Decompiler | Inspect or reconstruct Relay project data only when permitted by the applicable project protection policy. |

## Map Editor

**Brashlex 2013 ++ is intended to serve as the map editor for both Source 1 games and Relay Engine.** The goal is to reuse the same editor application and familiar UI rather than create a second, separate Relay-only world editor.

Brashlex should select the map system based on the document type. Source 1 documents use `.VMF` and the Source 1 compilation workflow to produce `.BSP` maps. Relay documents use `.RLF` (Relay Level Format) and the Relay compilation workflow to produce `.DLE` (Dynamic Level Environment) maps.

The shared editor can provide the same 2D orthographic views, 3D viewport, brush and object tools, entity placement, material assignment, properties, selection, and workspace layout. Format-specific readers/writers, entity definitions, material handling, validation, and compilers remain separate behind the editor interface. Source and Relay documents should be able to coexist in separate document tabs.

See [Map Editing and Map Formats](../Map-Formats/README.md) for the planned format boundaries and compilation pipelines.

## Model authoring and export

Relay is not planned to include a complete custom 3D modelling application. Developers should be able to create and edit models in established external software, with Blender as the primary planned authoring workflow.

A future Relay Blender add-on should export Blender scene/model data into Relay's native model asset set. The exporter may be paired with a standalone Relay Asset Compiler for validation, conversion, and batch processing. The exact split between the add-on and compiler remains to be designed.

The export workflow should account for mesh geometry, object hierarchy, armatures/skeletons, animations, materials, level-of-detail meshes, and collision/physics data where supported. The main `.RDM` model definition is intended to reference the separate supporting resources rather than requiring every model component to be embedded in one file.

The Relay Model Viewer should provide a way to inspect exported Relay models and their associated resources without reopening the original modelling application.

## External format tools

The `.RBGI` format has its own separately maintained tooling: **MozAluz RBGI Viewer** and **MozAluz RBGI Editor**, plus the public [RBGI Format SDK](https://github.com/sonicFanTech/RBGIFormat-SDK). Relay plans to integrate with the format/SDK where appropriate rather than recreate those applications. See the [MozAluz RBGI Tools website](https://sonicfantech.org/Site/MozAluz-RBGITools/).

See [Asset Formats and External Tools](../Asset-Formats/README.md) for the planned asset formats and external dependencies.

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
