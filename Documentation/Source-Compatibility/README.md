# Source Engine Compatibility

[Back to the main README](../../README.md)

> **Status: Planned.** Relay Engine does not currently import or run Source content. Compatibility will be developed and tested format by format and game branch by game branch.

## Goal

Relay aims to understand and import selected Source Engine assets and map formats through independently written parsers, validators, and conversion tools. This is a compatibility effort; it does not require using Valve's proprietary engine code.

Reading a file format is only one part of compatibility. Relay must also interpret the file's data and translate it into Relay's own runtime systems.

## Planned format families

| Format | General role | Planned treatment |
|---|---|---|
| VMF | Editable Hammer map source | Parse map structure, brushes, entities, materials, and map metadata where supported. |
| BSP | Compiled Source map | Parse supported BSP versions and lumps; convert supported world data. |
| VTF | Valve texture data | Decode supported image formats, mipmaps, and texture metadata. |
| VMT | Material definition | Parse material parameters and translate supported shader behavior. |
| MDL | Studio model descriptor | Read supported model metadata and referenced companion data. |
| VVD | Vertex data | Import supported model vertex data. |
| VTX | Optimized model mesh data | Import supported mesh/index and LOD information. |
| PHY | Physics/collision data | Import supported collision representations. |
| ANI | External animation data | Read when used by the targeted model format/version. |
| VPK | Valve Package archive | Browse and extract files that the user is authorized to access. |
| NAV | Navigation mesh | Convert supported navigation data where practical. |
| SMD / QC | Model source and compile descriptions | Consider source-side model import workflows. |
| FGD | Entity definitions for map editing | Import definitions where useful; Relay will also have its own entity-definition system. |

The exact list and version coverage will be expanded after format research and test fixtures are established.

## Format support is version-specific

Source games do not all use identical file layouts or runtime behavior. Different branches, game updates, and mods may introduce variations.

Relay should record which versions are supported, reject unknown or malformed inputs safely, and report unsupported sections instead of silently producing incorrect results.

## Maps: VMF and BSP

VMF and BSP serve different purposes:

- VMF is an editable map source format used by Hammer and compatible editors.
- BSP is a compiled map format used by Source games.

Brashlex 2013 ++ is intended to support this Source 1 workflow while also serving as Relay Engine's map editor. Its Source 1 document and build pipeline remain separate from Relay's native `.RLF` and `.DLE` pipeline; see [Map Editing and Map Formats](../Map-Formats/README.md).

Importing a BSP does not recreate the original editable VMF in every case. Some source editing information may not exist in a compiled map.

## Materials: VTF and VMT

VTF contains texture data; VMT describes material behavior and references textures and shader parameters. Relay's renderer will need to translate supported material behavior into its own material system. Unsupported shader features should be reported and may require manual adjustment.

## Models: MDL and companion files

A model import workflow generally needs to resolve associated data files and version-specific structures. An MDL file should not be assumed to contain everything needed for a complete model.

## Compatibility profiles

The long-term plan is to build compatibility profiles for specific Source branches and games. Each profile should declare:

- Known file format versions.
- Supported map and asset features.
- Game-specific entity behavior.
- Required companion files.
- Unsupported or partially supported features.
- Known conversion limitations.

## Legal and ownership considerations

Format support does not grant permission to redistribute copyrighted games, assets, trademarks, or other protected content. Users must have the necessary rights to access, convert, use, or distribute imported material. Relay should preserve source attribution and license notices where applicable.

## Related documents

- [Source Migration Tool](../Source-Migration/README.md)
- [Map Editing and Map Formats](../Map-Formats/README.md)
- [Asset Formats and External Tools](../Asset-Formats/README.md)
- [Development Tools](../Development-Tools/README.md)
- [Base SDK and Game SDKs](../SDK/README.md)
