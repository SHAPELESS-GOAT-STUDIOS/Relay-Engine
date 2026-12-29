# Relay Engine File Format Catalog

[Back to the main README](../../README.md)

> **Status: Design proposal.** Relay's native file-format ecosystem is not finalized or implemented. Extensions marked as proposed are candidates for discussion, not published specifications.

## Purpose

Relay is expected to need more than a map format and a model format. Its editor, standalone tools, asset pipeline, and runtime will all work with different kinds of data.

This document is the central catalogue for those formats. It separates:

1. **Project and editor files** used to organize games and configure development workspaces.
2. **Editable authoring files** created by Relay tools.
3. **Compiled/runtime files** optimized for loading and execution by a game.
4. **Packages and generated data** used to distribute resources or improve editor/build performance.

The intention is not to invent a custom extension for every file. Existing industry-standard source formats should remain usable wherever practical. Relay-specific formats should be introduced when they provide a clear advantage, a stable engine interface, or a useful editable-to-runtime pipeline.

## Format status

### Already selected or existing

These names have already been established in the Relay design or belong to an existing independent project:

| Extension | Name | Role |
|---|---|---|
| `.RGP` | Relay Generic Project | Main project file for a Relay game. |
| `.RLF` | Relay Level Format | Editable Relay map/level document. |
| `.DLE` | Dynamic Level Environment | Compiled Relay map format. |
| `.VLG` | Visual Layered Graphics | Editable source format for Relay in-game UI layouts. |
| `.RSAP` | Relay Structured Application Package | Package/container for game files and additional data. |
| `.RLEI` | Relay Lighting Emitting Information | Lighting-emission information. |
| `.RPI` | Relay Physics Information | Physics-related information for assets and environments. |
| `.RDM` | Relay Deterministic Model | Main model definition/entry point, with supporting model data stored separately. |
| `.RBGI` | Render Background Image | Existing external image format with its own Viewer, Editor, and public SDK. |

### Proposed additions

The formats below are recommendations to fill gaps in the editor and runtime ecosystem. Their names and exact responsibilities can be changed before implementation.

## 1. Main project, editor, and workspace files

These files support Relay Studio and the developer's project. Most are not game assets and should not automatically be shipped to players.

| Proposed extension | Suggested name | Intended use |
|---|---|---|
| `.RWS` | Relay Workspace | Shareable editor workspace layout: dock positions, panels, tool arrangement, viewport layout, and workspace preferences. |
| `.RCONF` | Relay Configuration | Project/game configuration that belongs with the project, such as enabled systems, project-wide options, and default startup settings. |
| `.RSET` | Relay Settings | Per-user or per-installation editor preferences. Machine-specific settings should remain separate from shared project settings. |
| `.RDEP` | Relay Dependency Manifest | Declares required packages, SDK modules, plugins, tools, and external resources, including acceptable version ranges. |
| `.RLOCK` | Relay Dependency Lock | Records exact resolved dependency versions and content hashes for reproducible builds. |
| `.RPROF` | Relay Build Profile | Named build/export settings such as target platform, renderer profile, optimization level, and packaging options. |
| `.RMETA` | Relay Asset Metadata | Optional sidecar metadata for imported assets, such as source path, import options, origin, and tool-specific settings. |
| `.RREC` | Relay Recovery Snapshot | Editor autosave/recovery data used to restore work after a crash or unexpected shutdown. |
| `.RIDX` | Relay Resource Index | Generated index of project assets and their references, intended to be rebuildable from source files. |
| `.RCACHE` | Relay Derived Cache | Generated thumbnails, converted previews, and intermediate data. It should be safe to delete and regenerate. |

The main `.RGP` project file should reference the project's configuration, dependencies, build profiles, maps, assets, and packages rather than embedding every part of the project inside one file.

## 2. Maps, worlds, prefabs, and entity definitions

| Extension | Status | Intended use |
|---|---|---|
| `.VMF` | Existing Source format | Editable Source 1 map document used by Brashlex. |
| `.BSP` | Existing Source format | Compiled Source 1 map. |
| `.RLF` | Selected Relay format | Editable Relay level/map document. |
| `.DLE` | Selected Relay format | Compiled Relay map/runtime world data. |
| `.RPF` | Proposed | Relay Prefab source: reusable collections of objects, entities, components, and their relationships. |
| `.RPFC` | Proposed | Compiled prefab representation for runtime instantiation. |
| `.REDF` | Proposed | Relay Entity Definition source: entity classes, properties, inputs, outputs, exposed components, and editor-facing descriptions. |
| `.REDFC` | Proposed | Compiled entity-definition data used by the editor/runtime. |
| `.RNAV` | Proposed | Navigation authoring data, including authored regions, traversal links, modifiers, and bake settings. |
| `.RNVC` | Proposed | Compiled navigation data used by runtime pathfinding. |

Brashlex is intended to use the same editor UI for Source 1 and Relay maps, while keeping the `.VMF`/`.BSP` and `.RLF`/`.DLE` systems separate. See [Map Editing and Map Formats](../Map-Formats/README.md).

The Relay entity-definition formats should be independent of Source FGD files. Brashlex may import FGD definitions for Source games, while Relay projects use their own entity schema.

## 3. In-game UI and interface assets

| Extension | Status | Intended use |
|---|---|---|
| `.VLG` | Selected Relay format | Editable Visual Layered Graphics source used by the Relay UI Designer for menus, HUDs, panels, and other in-game interfaces. |
| `.VLC` | Proposed | Compiled Visual Layer data consumed by the game runtime. |

VLG should preserve editable layers, hierarchy, names, constraints, animation tracks, and design-time information. VLC should contain the runtime-ready representation. The desktop UI of Relay Studio is separate from the in-game Relay UI system.

## 4. Materials, textures, and shaders

| Extension | Status | Intended use |
|---|---|---|
| `.RMAT` | Proposed | Editable Relay Material source: shader selection, parameters, texture references, surface settings, and material graph data where supported. |
| `.RMC` | Proposed | Compiled/runtime material data. |
| `.RTEX` | Proposed | Relay texture source/import description, including image references, color space, channel usage, filtering, and mipmap settings. |
| `.RTXC` | Proposed | Cooked runtime texture data in a backend/platform-appropriate representation. |
| `.RSHD` | Proposed | Relay shader source/definition wrapper, including shader-stage references and declared parameters. |
| `.RSHC` | Proposed | Compiled shader or shader-program data for a supported renderer/backend. |

Original image and shader inputs should still be accepted where appropriate, including common image files and supported shader languages. Relay should not require artists to convert every source image into a proprietary editable format before importing it.

### RBGI integration

`.RBGI` is an existing independent format, not a new Relay format proposal. Relay plans to use it for render backgrounds and skyboxes. The intended workflow prioritizes a single image representing the full skybox, while retaining support for cube/six-face skyboxes.

The RBGI format already defines image modes for single-texture and cube-texture skybox use. Relay should follow the actual RBGI specification and SDK rather than inventing an incompatible variant. Its existing Viewer and Editor can remain the authoring applications; Relay does not need to recreate them.

- [MozAluz RBGI Tools](https://sonicfantech.org/Site/MozAluz-RBGITools/)
- [RBGI Format SDK](https://github.com/sonicFanTech/RBGIFormat-SDK)

## 5. 3D models, animation, and physics

| Extension | Status | Intended use |
|---|---|---|
| `.RDM` | Selected Relay format | Main Relay model definition that references the model's supporting resources. |
| `.RGM` | Proposed | Relay Geometry/Mesh data: vertex streams, indices, submeshes, and mesh metadata. |
| `.RSK` | Proposed | Skeleton and rig hierarchy data. |
| `.RAN` | Proposed | Editable/imported animation clip data and clip metadata. |
| `.RAG` | Proposed | Editable animation graph/state-machine source, including transitions and blend configuration. |
| `.RAGC` | Proposed | Compiled animation graph for runtime evaluation. |
| `.RCOL` | Proposed | Collision geometry and collision-shape resources. |
| `.RPHY` | Proposed | Cooked/runtime physics data derived from `.RPI` settings and collision resources. |

Relay is not planned to include a complete custom 3D modelling application. Blender is the primary planned authoring tool. A Relay Blender Exporter should extract supported scene data and convert it into Relay's model/resource set. A standalone Asset Compiler may provide validation and batch processing.

The exporter should account for meshes, object hierarchy, skeletons, animations, materials, LODs, and collision data. `.RDM` should connect the supporting files instead of forcing every component into one large model file.

Existing authoring formats such as `.blend`, `.fbx`, and other supported interchange formats should remain import inputs; developers should not need a custom Relay modelling application.

## 6. Lighting and environment data

| Extension | Status | Intended use |
|---|---|---|
| `.RLEI` | Selected Relay format | Lighting-emission information. |
| `.RLIT` | Proposed | Compiled/runtime lighting data, such as baked lighting results and references to lightmaps or probes. |

RLEI and RLIT should have distinct responsibilities: authoring/emission information versus prepared runtime lighting data. Dynamic lights and fully dynamic lighting may remain represented by map/entity data and runtime components rather than a separate file per light.

## 7. 2D sprites, tilemaps, and animation

| Extension | Status | Intended use |
|---|---|---|
| `.RSPR` | Proposed | Editable sprite source, frame definitions, pivots, slicing, and sprite animation metadata. |
| `.RSPC` | Proposed | Compiled/runtime sprite and frame data. |
| `.RTSET` | Proposed | Editable tile-set source, including tile definitions, collision settings, and terrain rules. |
| `.RTSC` | Proposed | Compiled/runtime tile-set data. |
| `.RTMAP` | Proposed | Editable tilemap document containing tile placement, layers, and map-specific tile data. |
| `.RTMC` | Proposed | Compiled/runtime tilemap data. |

These formats should support Relay's first-class 2D workflow, including sprite sheets, frame animation, tilemaps, parallax layers, and 2D collision. Common image files remain valid source artwork.

## 8. Audio and soundscapes

| Extension | Status | Intended use |
|---|---|---|
| `.RSND` | Proposed | Editable sound-event definition: source clips, variations, volume/pitch ranges, priorities, and playback behavior. |
| `.RSBC` | Proposed | Compiled Relay sound bank containing runtime-ready audio resources and indexes. |
| `.RSCAPE` | Proposed | Editable soundscape/environment definition, including room/zone behavior and transitions. |
| `.RSCC` | Proposed | Compiled/runtime soundscape data. |

The original audio files should remain external source inputs. The Relay Sound Editor should manage events and soundscapes without requiring developers to edit binary audio data manually.

## 9. Particles and visual effects

| Extension | Status | Intended use |
|---|---|---|
| `.RPFX` | Proposed | Editable particle/visual-effect source, including emitters, modules, curves, spawn rules, and effect events. |
| `.RPTC` | Proposed | Compiled/runtime particle and visual-effect data. |

The editor format should remain readable and editable, while the runtime representation can use optimized structures suitable for the selected renderer and hardware profile.

## 10. Scripting, visual events, and AI

| Extension | Status | Intended use |
|---|---|---|
| `.REV` | Proposed | Editable Relay Event Editor document containing event rows, conditions, actions, groups, and references. |
| `.REVC` | Proposed | Compiled event program or intermediate representation used by the Event Editor runtime. |
| `.RBT` | Proposed | Editable behavior-tree/AI behavior source. |
| `.RBTC` | Proposed | Compiled AI behavior data for runtime execution. |

C++ and C# source should continue to use their normal source-file formats and toolchains. Relay does not need to invent replacements for `.cpp` or `.cs`. The custom event formats are for Relay's own visual Event Editor.

## 11. Fonts, localization, dialogue, and sequences

| Extension | Status | Intended use |
|---|---|---|
| `.RFNT` | Proposed | Font resource description, including font sources, glyph ranges, fallback rules, and runtime atlas settings. |
| `.RFNC` | Proposed | Compiled/runtime font and glyph-atlas data. |
| `.RLOC` | Proposed | Editable localization tables and string resources. |
| `.RLCC` | Proposed | Compiled/runtime localization lookup data. |
| `.RDIA` | Proposed | Editable dialogue definitions, lines, speaker references, and branching choices. |
| `.RDIC` | Proposed | Compiled/runtime dialogue data. |
| `.RSEQ` | Proposed | Editable timeline/sequence document for scripted scenes, timed events, and cinematic sequencing. |
| `.RSQC` | Proposed | Compiled/runtime sequence data. |

Localization and dialogue should support stable string IDs so that game content can refer to text without hardcoding a particular language.

## 12. Runtime saves, replay, and diagnostics

| Extension | Status | Intended use |
|---|---|---|
| `.RSAV` | Proposed | Versioned game save-state data. The actual saved fields remain controlled by each game. |
| `.RDEM` | Proposed | Recorded gameplay/demo data for playback, debugging, or reproducible tests where deterministic recording is supported. |

Save files must be versioned and validated. A replay file should not be assumed to reproduce every game perfectly unless the game and engine systems involved support deterministic capture.

## 13. Packages and distribution

| Extension | Status | Intended use |
|---|---|---|
| `.RSAP` | Selected Relay format | Relay Structured Application Package: a package/container for game content, resources, and additional data. |

RSAP is the distribution/container layer. It may contain DLE maps, compiled assets, localization, runtime UI, scripts or modules where permitted, and dependency metadata. It should support a documented index, version information, integrity checks, and compression where appropriate.

Not every runtime resource needs a separate loose file in a shipped game. Compiled formats may be stored inside RSAP packages and loaded through the engine's resource system.

## 14. Editor, runtime, and generated-file boundaries

The format system should keep three categories distinct:

- **Authoring/source:** files developers create and edit in Relay tools or supported external applications.
- **Compiled/runtime:** files produced by importers and compilers for efficient loading and execution.
- **Generated/editor-only:** caches, indexes, recovery snapshots, and local settings used by the development environment.

Generated caches should be rebuildable. Local editor preferences and recovery files should not be silently included in a game build. A build profile should decide which source files are converted, which runtime files are included, and which development-only data is stripped.

The exact runtime extensions do not all need to be separate physical files. The compiler may combine small resources, embed metadata, or place outputs inside RSAP packages when that improves loading and distribution.

## 15. Versioning, validation, and compatibility

Every Relay-defined format should document, as applicable:

- File signature/magic and format version.
- Endianness and numeric representation for binary formats.
- Required and optional fields.
- Dependency/reference handling.
- Maximum sizes and safe bounds checks.
- Validation rules and useful error reporting.
- Backward compatibility and migration behavior.
- Whether the file is editable source, compiled runtime data, or generated cache.

Format version, SDK version, engine version, and tool version should be tracked independently. A newer editor should detect old formats and offer a migration path instead of silently rewriting data.

The file-format SDKs should provide shared readers, writers, validators, and conversion helpers so Brashlex, Relay Studio, standalone tools, and the runtime do not implement incompatible copies of the same specification.

## 16. Formats that should remain external where possible

Relay should import standard source formats instead of replacing them without a clear reason. Examples include:

| Type | Possible external source formats |
|---|---|
| 3D scenes/models | `.blend`, `.fbx`, `.obj`, and supported interchange formats |
| Images | `.png`, `.jpg`, `.tga`, `.exr`, `.hdr` |
| Audio | `.wav`, `.flac`, `.ogg`, and supported audio sources |
| Fonts | `.ttf`, `.otf` |
| Code | `.cpp`, `.h`, `.cs` |
| Video/cinematics | Common supported media formats where playback is required |

Relay's import pipeline can convert supported source files into optimized runtime resources without forcing the developer to abandon their existing creation tools.

## Related documentation

- [Map Editing and Map Formats](../Map-Formats/README.md)
- [Asset Formats and External Tools](../Asset-Formats/README.md)
- [Development Tools](../Development-Tools/README.md)
- [Relay Studio](../Relay-Studio/README.md)
- [2D Development](../2D-Development/README.md)
- [Scripting and Event Editor](../Scripting/README.md)
- [Relay UI](../Relay-UI/README.md)
- [Animation System](../Animation/README.md)
- [Audio System](../Audio/README.md)
- [Dynamic Navigation](../Navigation/README.md)
- [Relay AI](../Relay-AI/README.md)
- [Relay SDK](../SDK/README.md)
