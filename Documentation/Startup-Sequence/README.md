# Relay Startup Sequence

[Back to the main README](../../README.md)

> **Status: Planned design.** No intro animation or startup system has been created.

## Purpose

Relay Engine is intended to provide a recognizable default startup sequence for games created with the engine. The default concept is an original, short cinematic animation that introduces Relay Engine and then transitions into the game's main menu.

The startup sequence should create a consistent identity without forcing every game to use the same branding.

## Default concept

A possible default sequence is approximately 7–9 seconds:

1. Begin in darkness with a subtle mechanical or electronic ambience.
2. Fine blue-white light traces begin moving across a dark, abstract technical surface.
3. The traces connect to a central mechanical or geometric structure.
4. The central structure activates with a controlled energy pulse.
5. The camera reveals an original Relay emblem.
6. The words "RELAY ENGINE" appear.
7. "SHAPELESS GOAT STUDIOS" appears as the studio credit.
8. Fade into the game's main menu.

This is a creative direction, not a finalized storyboard. The actual logo and visual identity will be designed separately.

## Developer customization

Every game template should use the default sequence unless the developer chooses otherwise. Planned options:

- Use the default Relay startup.
- Replace the game title and studio credit.
- Replace the entire startup with a game-specific sequence.
- Use a static logo or still image.
- Disable the sequence.
- Skip after the first launch or allow players to skip it.
- Control startup audio and volume.

## Technical requirements

The startup system should:

- Use a supported video or real-time animation path.
- Avoid delaying startup unnecessarily.
- Handle missing or unsupported video codecs gracefully.
- Offer a low-resource fallback.
- Support accessibility settings such as reduced motion and muted startup audio.
- Not show a long startup sequence on every launch unless the developer chooses that behavior.

## Branding

The default sequence should use original Relay and SHAPELESS GOAT STUDIOS branding. It should not imitate or reuse Valve's logos, animations, or proprietary audio.

## Editor integration

Relay Studio should include a Startup Sequence setting in the game UI/branding settings. A developer should be able to preview the intro, select an alternative, or disable it.
