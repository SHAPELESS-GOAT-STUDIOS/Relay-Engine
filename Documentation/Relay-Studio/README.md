# Relay Studio

[Back to the main README](../../README.md)

> **Status: Planned.** Relay Studio has not been implemented.

## Overview

Relay Studio is the planned primary development environment for Relay Engine. It will provide an integrated workspace for creating games, editing maps, managing assets, writing scripts, configuring game interfaces, and launching game previews.

The editor is intended to be independent of the game runtime. It should communicate with the engine through documented APIs and services.

## Workspace philosophy

Relay Studio should support both a focused, tool-by-tool workflow and a unified workspace similar to modern all-in-one game editors.

Developers should be able to:

- Open tools as separate applications.
- Dock supported tools inside Relay Studio.
- Float panels into separate windows.
- Arrange tools into tabs and split views.
- Save and restore named workspace layouts.
- Use multiple monitors.
- Choose a traditional map-editing workspace or a broader scene/game workspace.

Docking should host the same tool implementation used by the standalone application wherever practical.

## Planned editor areas

- Project and game configuration management.
- 2D map views and a 3D viewport.
- Entity/object explorer.
- Entity properties and input/output connections.
- Asset browser.
- Map editor.
- Model viewer.
- Material and texture editors.
- Sound editor.
- C++ and C# script editing integrations.
- Clickteam Fusion-inspired Event Editor.
- Relay UI Designer.
- Build and packaging controls.
- Game preview and debugging tools.

## Map editing

The map editing workflow should be familiar to developers who have used Hammer: orthographic views, 3D navigation, brush editing, entity placement, properties, materials, and map compilation concepts.

This is a workflow reference, not a plan to copy Hammer's proprietary code or assets.

## Layout customization

Workspace layouts should be configurable and shareable. A developer could choose a compact map-centric layout, a multi-tool integrated layout, or a custom arrangement.

## Tool hosting

A tool may run independently or as a dockable Relay Studio panel. Shared project services, document handling, and asset access should keep behavior consistent between these modes.

## Current design status

No UI framework, docking library, editor language, or plugin interface has been selected. These choices should be made based on a small working prototype before committing the full editor architecture.
