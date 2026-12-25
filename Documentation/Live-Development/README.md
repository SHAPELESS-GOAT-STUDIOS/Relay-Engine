# Relay Live Development

[Back to the main README](../../README.md)

> **Status: Planned.** Hot reload and live editing have not been implemented.

## Goal

Relay should allow developers to iterate quickly by changing supported project data while a game is running. The aim is to reduce unnecessary restarts without promising that every change can be applied safely at runtime.

## Planned live-editable areas

Depending on the system and resource type:

- Selected entity properties.
- Event Editor logic and variables.
- C# scripts where the runtime supports safe reload.
- Materials and shader parameters.
- Textures and other visual assets.
- Audio events and soundscape settings.
- UI layouts, themes, and menu assets.
- Selected NPC behavior parameters.
- Selected map objects in an editor-connected test session.

## Safe reload boundaries

Some changes cannot safely be applied to a running process. Native C++ module changes, core engine ABI changes, certain resource layout changes, and some physics or world-structure changes may require a restart or a controlled reload.

Relay should tell the developer which changes are live, which require a reload, and which require a restart.

## Transactional updates

Where practical, updates should be validated before becoming active. If a new script or asset fails to load, the engine should retain the previous working version and report the error rather than leave the game in a partially updated state.

## Editor integration

Relay Studio should provide a clear connection indicator, play/pause controls, reload status, error output, and a way to revert supported live changes.

## Performance and legacy compatibility

Live development is primarily an editor workflow. The game runtime must not require hot reload support to run. On low-end hardware, live-editing services should be optional and should not consume significant resources when disabled.
