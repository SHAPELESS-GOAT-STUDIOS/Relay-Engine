# Relay Modding

[Back to the main README](../../README.md)

> **Status: Planned.** Relay's mod loading, packaging, and distribution systems have not been implemented.

## Goal

Relay is intended to support games that welcome community-made content and modifications. The engine should provide reusable tools and APIs while allowing each game developer to decide which forms of modification are supported.

## Potential mod types

- Custom maps and levels.
- Models and animations.
- Textures and materials.
- Sounds and music.
- Entity definitions and behaviors.
- C++ or C# extensions where explicitly supported.
- Event Editor logic.
- UI themes, menus, and HUD elements.
- Game-specific packages.

## Modding SDK

A future Modding SDK should provide the tools and documentation required for the permissions a game developer chooses to grant. It may include map editing tools, asset importers, entity definitions, sample projects, packaging utilities, and validation tools.

## Game developer permissions

Mod support should be declared per game. Possible controls include whether the game accepts custom maps, assets, scripts, UI packages, or native extensions.

A game may allow some kinds of mods while prohibiting others. These settings need to be documented in the game's SDK and distribution terms.

## Packaging and loading

Relay should eventually support versioned mod packages with dependency declarations, integrity checks, conflict reporting, and clear load order. The exact file format and runtime behavior remain to be designed.

## Security

Native code and scripts from untrusted mods can be dangerous. The eventual system should distinguish data-only mods from code extensions, identify required permissions, and warn users about untrusted content. Sandboxing and signing policies require technical design and testing.

## Ownership and distribution

Mod creators retain whatever rights they have in their original work. Mod creators must also respect the rights and licenses of the game and any third-party material they include. Relay tools do not grant redistribution rights to copyrighted assets.

## Project protection

Modding permissions and decompilation permissions are separate concepts. A game can permit supported mod packages without allowing reconstruction of its original project files. See [Project Protection](../Protection/README.md).
