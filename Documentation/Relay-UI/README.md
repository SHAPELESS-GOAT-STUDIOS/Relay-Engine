# Relay UI

[Back to the main README](../../README.md)

> **Status: Planned.** The in-game UI framework and designer have not been implemented.

## Overview

Relay UI is the planned framework for the interfaces displayed by games made with Relay Engine. The default game interface is intended to be inspired by the visual style and interaction patterns of the Source 2004 era, particularly the general menu experience associated with Half-Life 2 and Portal.

This is a design inspiration only. Relay will use its own implementation and original or properly licensed assets.

## Default interface

The engine is intended to provide a ready-to-use default interface, potentially including:

- Main menu.
- Pause menu.
- Options and settings.
- Keyboard and controller configuration.
- Save/load screens where applicable.
- Confirmation dialogs.
- Loading screens.
- In-game HUD components.
- Multiplayer menus where supported.

Developers should be able to keep the default interface and focus on their game content, audio, materials, maps, models, and gameplay.

## Full customization

The default interface must not be mandatory. Developers should be able to replace or customize menus, HUD elements, backgrounds, fonts, sounds, animations, layout, and navigation behavior.

The goal is to allow anything from small visual changes to a completely custom interface unrelated to the default Relay theme.

## UI Designer

A future UI Designer in Relay Studio should allow developers to visually arrange panels, text, images, buttons, lists, controls, and animations. It should include preview modes and support the same UI framework used by the runtime.

## Themes and resources

The default theme should be treated as a resource package, not hardcoded into the engine. A game should be able to override it with its own theme and assets.

## Accessibility and input

The UI framework should consider keyboard, mouse, controller, focus navigation, readable scaling, localization, and accessibility settings from the beginning.

## Separation from editor UI

Relay UI is the framework for interfaces inside games. Relay Studio's own desktop interface is a separate product and should have its own layout and customization architecture.

## Design principle

**Use the default interface when it helps; replace it when the game needs something different.**
