# Relay Source Migration Tool

[Back to the main README](../../README.md)

> **Status: Long-term planned tool.** No migration utility exists yet. Universal or perfect conversion of every Source game cannot be promised.

## Purpose

The Relay Source Migration Tool is intended to help developers migrate Source Engine games and modifications into Relay Engine projects.

The aim is to automate as much of the process as possible while making unsupported behavior visible and allowing developers to complete or replace converted systems manually.

## Proposed migration stages

1. **Game detection:** Identify the selected game's files, likely engine branch, and available metadata.
2. **Input validation:** Check the file set, versions, dependencies, and access rights.
3. **Asset discovery:** Index archives and loose files.
4. **Map conversion:** Import supported VMF or BSP data.
5. **Texture conversion:** Decode supported VTF textures and parse VMT material definitions.
6. **Model conversion:** Import MDL data and required companion files where supported.
7. **Audio conversion:** Import supported audio files and translate sound definitions.
8. **Entity analysis:** Map known Source entities to Relay equivalents or identify custom behavior requiring work.
9. **Gameplay analysis:** Identify scripts, game code, and systems that cannot be converted automatically.
10. **Validation:** Produce a migration report with warnings and unresolved features.
11. **Project creation:** Package converted content into a Relay project only when the user has appropriate rights.

## Compatibility profiles

The tool should use versioned profiles rather than assume every Source game is identical. Profiles may target specific branches, games, and mod frameworks.

A profile should declare known formats, supported entities, supported material features, conversion rules, and known limitations.

## Asset conversion versus gameplay conversion

Importing a map, model, material, or sound does not automatically recreate the original game's logic.

For example, importing a Portal-style BSP and portal gun model would not itself implement portal placement, portal traversal, puzzle logic, or game-specific entities.

Gameplay conversion may require:

- Reimplementing game-specific entity behavior.
- Rewriting scripts in C++ or C#.
- Recreating physics interactions.
- Replacing unsupported shaders or effects.
- Reauthoring AI and navigation behavior.
- Rebuilding menus, UI, and multiplayer behavior.

## Migration report

Every migration should produce a report that separates:

- Converted successfully.
- Converted with changes.
- Imported as raw assets only.
- Requires manual implementation.
- Unsupported.
- Skipped because of missing files, version mismatch, or permission concerns.

The tool must not label a migration "fully working" unless the converted project has passed defined validation and testing.

## User control and safety

The tool should never bypass operating-system permissions, DRM, access controls, or third-party license restrictions. It should work with files the user is authorized to access and clearly explain redistribution responsibilities.

## Long-term ambition

The ambition is broad support for Source games and mods, but this is a long-term research and compatibility task. Support will be added incrementally and documented honestly.
