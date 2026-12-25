# Relay 2D Development

[Back to the main README](../../README.md)

> **Status: Planned.** The 2D runtime, editor, and visual event workflow have not been implemented.

## Goal

Relay should support both 3D and 2D game development as first-class workflows. Developers should not have to create a 3D project and fight the engine just to make a 2D game.

The 2D workflow is intended to take inspiration from the accessibility and event-based design of Clickteam Fusion, while using Relay's own implementation.

## 2D project mode

A developer should be able to create a dedicated 2D project template. The editor should emphasize sprites, layers, frames, tilemaps, collision shapes, animation timelines, events, and scene layout rather than 3D world tools.

A 2D game may still use shared Relay systems such as audio, input, scripting, asset management, UI, packaging, and networking.

## Planned 2D capabilities

- Sprite rendering and sprite sheets.
- Frame-based and timeline animation.
- Sprite atlas and texture packing.
- Tilemaps and tile sets.
- Parallax layers.
- 2D camera and view controls.
- 2D physics and collision shapes.
- Joints and constraints.
- 2D particle effects.
- Scene and frame management.
- Animation events.
- Pixel-art scaling and filtering options.
- UI and responsive layout.
- 2D lighting and optional normal-map effects.

## Fusion-inspired Event Editor

The 2D workflow should make strong use of Relay's row-and-event-based Event Editor. Developers should be able to define conditions and actions for objects, frames/scenes, global values, timers, collisions, input, and game state.

The visual event workflow should be accessible to beginners while still supporting groups, reusable behaviors, functions, loops, and advanced logic.

## Objects and behaviors

2D objects should be able to expose reusable behaviors such as movement, platform control, bouncing, health, animation, collision, and interaction. Developers should be able to configure behaviors visually and extend them with C++ or C# when needed.

## 2D and 3D together

Although dedicated 2D projects should remain simple, Relay should not prevent mixed 2D/3D scenes where technically supported. Examples include 2D gameplay in a 3D environment, 3D backgrounds, and 2D interface layers.

## Mobile and desktop deployment

2D games should use the same cross-platform export system. Input actions should map to keyboard, mouse, controller, and touch controls. Developers should be able to preview generated mobile controls and customize their layout.

## Performance

2D games should not be forced to initialize expensive 3D systems when they are not needed. The runtime should load only the modules required by the project, with lightweight rendering and physics paths where appropriate.

## Related documents

- [Scripting and Event Editor](../Scripting/README.md)
- [Cross-Platform Export](../Cross-Platform-Export/README.md)
- [Relay UI](../Relay-UI/README.md)
