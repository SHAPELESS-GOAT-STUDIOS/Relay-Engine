# Relay Audio System

[Back to the main README](../../README.md)

> **Status: Planned.** The audio engine and sound tools have not been implemented.

## Goal

Relay should provide a scalable audio system for games, from basic 2D and 3D playback to environmental acoustics and interactive soundscapes.

## Planned capabilities

- 2D and positional 3D audio.
- Distance attenuation and spatialization.
- Sound events, channels, priorities, and voice limits.
- Soundscapes and ambient environments.
- Room and zone-based acoustic properties.
- Occlusion and obstruction.
- Reverb and environmental effects.
- DSP and audio effects where supported.
- Surface-dependent footsteps and impact sounds.
- Audio streaming and memory budgets.
- Mixer groups, buses, and snapshots.
- Audio preview and debugging tools.

## Environmental audio

Developers should be able to define rooms, zones, portals, or other acoustic regions. The engine may use these definitions to select reverb, attenuation, filtering, and transitions.

The exact acoustics implementation will depend on platform capabilities and performance budgets.

## Sound events

Gameplay systems should trigger named sound events rather than hard-code file paths everywhere. A sound event can select variations, priorities, volume/pitch ranges, and other properties.

## Audio authoring

Relay Studio should include a Sound Editor for previewing assets, organizing sound events, configuring soundscapes, and inspecting mixer behavior. Standalone and docked operation should use the same tool implementation.

## Performance and legacy audio

The audio system should support configurable voice counts, streaming limits, DSP quality, and update rates. Advanced effects must be optional. The engine should provide a basic playback path on supported legacy systems and gracefully disable unsupported effects.
