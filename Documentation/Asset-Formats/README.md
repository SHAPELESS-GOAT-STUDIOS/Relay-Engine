# Asset Formats and External Tools

[Back to the main README](../../README.md)

> **Status: Planned.** The Relay-native formats listed here are design goals, not released specifications. RBGI is an existing separate format project; Relay integration remains a future goal.

## Overview

Relay is intended to have its own asset formats while remaining able to work with selected external tools and independently maintained format projects. The formats should have clearly separated responsibilities for authoring, project organization, runtime assets, and packaged game data.

For the wider catalogue—including main-editor workspace files, tool-specific authoring documents, runtime counterparts, save data, and generated files—see the [Relay Engine File Format Catalog](../File-Formats/README.md). This page focuses on the established RBGI integration and the high-level Relay asset-format plan.

## Existing external format: RBGI

**.RBGI — Render Background Image** is an independently maintained image format with its own official viewer/editor applications and a public format SDK.

- [MozAluz RBGI Tools website](https://sonicfantech.org/Site/MozAluz-RBGITools/) — official RBGI Viewer and RBGI Editor.
- [RBGI Format SDK on GitHub](https://github.com/sonicFanTech/RBGIFormat-SDK) — public SDK / shared format library for loading, saving, and validating RBGI files.

The RBGI SDK documents a versioned file containing a header, metadata, and embedded PNG data, and identifies image modes for flat images, render backgrounds, single-texture skyboxes, and cube-texture skyboxes. The official Viewer and Editor are separate applications; their source code is not part of the SDK repository.

### Planned Relay use

Relay plans to use RBGI for skybox and render-background imagery. The primary skybox workflow should allow one image to represent the complete skybox. A traditional six-face/cube workflow should also be supported for developers who prefer individual faces.

The precise projection, image orientation, cubemap face ordering, and runtime conversion rules should be specified as part of Relay's renderer integration. Relay should use the published RBGI format/SDK rather than silently redefining the existing file format.

RBGI has its own editor and viewer programs. Relay does not need to recreate them; they can continue to be updated alongside the format and SDK.

## Planned Relay-native formats

| Extension | Name | Intended responsibility |
|---|---|---|
| `.VLG` | Visual Layered Graphics | Editable source files for Relay's custom in-game UI, including menus and layered visual elements. VLG is an editor format, not the compiled runtime format; compilation should produce a separate runtime representation. |
| `.RSAP` | Relay Structured Application Package | Package/container for additional game files and data, serving a role similar to Source VPK packages while remaining a Relay-defined format. |
| `.RGP` | Relay Generic Project | Main project file for a Relay game, describing the project and its organization/references. |
| `.RLEI` | Relay Lighting Emitting Information | Lighting-emission information used by Relay's lighting and rendering workflows. |
| `.RPI` | Relay Physics Information | Physics-related information for a Relay game, its assets, and/or its environments. Exact scope and data ownership remain to be defined. |
| `.RDM` | Relay Deterministic Model | Main model definition/entry point. Supporting geometry and other model components are intended to be stored in separate resources. |

The format responsibilities are preliminary. Each format will need its own versioning, validation, documentation, and SDK/API decisions before implementation.

## 3D model authoring: Blender

Relay is not planned to include a complete custom 3D modelling application. Developers should create models in established external applications, with [Blender](https://www.blender.org/) as the primary planned authoring tool.

A future **Relay Blender Exporter** should read scene and model data through Blender's supported Python API and export it into Relay-native resources. This could be delivered as a Blender add-on, with a standalone Relay Asset Compiler handling validation, conversion, and batch processing where useful.

The intended export workflow may include:

- Mesh geometry and object hierarchy.
- Armatures and skeleton data.
- Animation clips and related metadata.
- Material assignments and resource references.
- Level-of-detail meshes.
- Collision meshes and physics-related data.

The `.RDM` file should act as the model's main definition and connect the separate supporting resources. The exact companion file extensions and binary layouts have not yet been selected.

A planned Relay Model Viewer should inspect exported models, materials, skeletons, animations, LODs, and collision representations without requiring developers to reopen Blender for every inspection task.

## Packaging and project relationships

The intended high-level relationship is:

- `.RGP` identifies and organizes a Relay game project.
- `.RLF` documents describe editable Relay levels; `.DLE` files are their compiled runtime maps.
- Asset formats such as `.RDM`, `.RBGI`, `.RLEI`, and `.RPI` provide data used by maps and the runtime.
- `.VLG` files are editable UI sources and are compiled into a separate runtime UI representation.
- `.RSAP` packages game resources and additional data for distribution or loading.

This is a conceptual relationship, not a finalized dependency graph or directory layout. The project and package systems should define explicit references, version requirements, and validation rules.

## Format design principles

Relay formats should consider:

- Explicit magic/signatures and version fields where applicable.
- Bounds and size checks for untrusted or malformed files.
- Clear metadata and dependency references.
- Deterministic, reproducible compilation where practical.
- Useful validation and conversion diagnostics.
- Backward-compatibility and migration policies.
- Separation of editable authoring data from optimized runtime data when appropriate.
- Clear documentation of which tools and SDKs can read and write each format.

## External project references

| Project | Purpose | Reference |
|---|---|---|
| MozAluz RBGI Tools | Official RBGI Viewer and Editor applications. | [Website](https://sonicfantech.org/Site/MozAluz-RBGITools/) |
| RBGI Format SDK | Public RBGI format SDK and shared library source. | [GitHub](https://github.com/sonicFanTech/RBGIFormat-SDK) |
| Blender | External 3D modelling and asset-authoring application. | [Official website](https://www.blender.org/) |

External tools and SDKs remain independently licensed and maintained. Their inclusion in this list does not imply that they are bundled with Relay or that their licenses permit redistribution.

## Related documents

- [Development Tools](../Development-Tools/README.md)
- [Map Editing and Map Formats](../Map-Formats/README.md)
- [Relay SDK](../SDK/README.md)
- [Modding](../Modding/README.md)
