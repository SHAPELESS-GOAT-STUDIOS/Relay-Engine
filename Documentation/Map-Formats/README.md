# Map Editing and Map Formats

[Back to the main README](../../README.md)

> **Status: Planned.** The Brashlex integration, Relay map formats, and Relay map compiler/decompiler have not been implemented.

## Overview

Relay Engine is intended to use **Brashlex 2013 ++** as its level and world editor while Brashlex continues to support Source 1 map editing. The goal is one editor application and one consistent editor UI, not separate Source and Relay world editors.

The editor should choose the appropriate map system from the document type. The shared interface can host common editing workflows, while each engine keeps its own file formats, entity definitions, validation rules, assets, and compilation pipeline.

## Supported map document and build types

| Target | Editable document | Compiled map | Purpose |
|---|---|---|---|
| Source 1 | `.VMF` | `.BSP` | Existing Source 1 map authoring and game-compatible compilation workflow. |
| Relay Engine | `.RLF` | `.DLE` | Relay-native level authoring and compilation workflow. |

### Source 1: VMF to BSP

- `.VMF` is the editable Source 1 map document.
- `.BSP` is the compiled Source 1 map format.
- Brashlex should retain its Source 1-specific entity, material, configuration, and build behavior.
- Compilation should use the selected game's compatible Source 1 toolchain and configuration.

Relay's support for Source maps is a compatibility workflow. It does not mean Relay's own compiler will produce Source-compatible BSP files.

### Relay: RLF to DLE

- `.RLF` means **Relay Level Format** and is the editable native map document.
- `.DLE` means **Dynamic Level Environment** and is the compiled Relay map format.
- Brashlex should be able to create, edit, validate, save, and compile RLF documents through Relay-specific format and tool integrations.
- The Relay compiler and DLE runtime loader are independent of the Source 1 BSP pipeline.

## Shared editor interface

The intended shared editing experience includes:

- 2D orthographic viewports and a navigable 3D viewport.
- Brush and object creation/editing.
- Selection, transforms, grouping, grid, and snapping.
- Entity/object placement and property editing.
- Material and asset browsing.
- Document tabs, workspace layouts, undo/redo, and map validation.

The visible UI should remain consistent between Source 1 and Relay documents wherever the operations are genuinely shared. Engine-specific properties and tools may appear where needed, but choosing a different map format should not require a redesigned editor.

Source 1 and Relay documents should be able to remain open in separate tabs in the same Brashlex session.

## Separate map backends

The common editor should not force both engines into one internal map representation. Each target needs its own format adapter and engine-specific services.

| Shared editor layer | Engine-specific layer |
|---|---|
| Viewports and navigation | VMF / RLF readers and writers |
| Selection and transforms | Source 1 / Relay entity definitions |
| Common geometry tools | Source / Relay material and asset rules |
| Document tabs and workspace | BSP / DLE compilation |
| Undo/redo framework | Format-specific validation and diagnostics |

This separation allows shared editor improvements without making Relay's native format inherit Source 1 constraints.

## Designing DLE for decompilation

A fully custom Relay compiled format gives the project control over what information is retained. That creates an opportunity to make DLE easier to inspect and reconstruct than a format that discards most authoring information.

The DLE design should consider retaining or referencing information such as:

- Stable IDs for map objects and entities.
- Original brush/geometry descriptions where practical.
- Entity properties and connections.
- Material and asset references.
- Relevant map metadata and format-version information.
- Optional editor-oriented data needed for reconstruction.

The planned Relay decompiler could use this information to reconstruct an RLF document with higher fidelity. Decompilation quality will depend on what the compiler preserves; data discarded during compilation cannot be recovered reliably.

Decompilation and project-protection permissions are separate design concerns. Any decompiler behavior must respect the game's published permissions and Relay's [Project Protection](../Protection/README.md) policy.

## Format evolution

RLF and DLE should include explicit format-version information. The compiler and editor should detect unsupported versions, validate malformed data, and provide useful diagnostics rather than silently loading or writing incompatible maps.

The exact serialization, geometry representation, runtime layout, and version policy remain open design decisions.

## Related documents

- [Development Tools](../Development-Tools/README.md)
- [Source Compatibility](../Source-Compatibility/README.md)
- [Project Protection](../Protection/README.md)
- [Relay Studio](../Relay-Studio/README.md)
