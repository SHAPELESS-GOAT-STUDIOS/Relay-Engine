# Portal 2 — Relay Compatibility Research

[Back to the main README](../../README.md)

> **Status: Long-term research concept only.** No Portal 2 port exists, and this document does not claim that Relay can currently run Portal 2.

## Purpose

Portal 2 is a possible long-term compatibility and technology study for Relay Engine. Its mechanics and systems would provide demanding test cases for maps, materials, models, animation, physics, rendering, audio, entity behavior, and gameplay scripting.

This is a separate research project and should not be confused with the general Source compatibility roadmap.

## Why Portal 2 is a useful test case

A Portal 2-style experience can exercise:

- Large and complex compiled maps.
- Material and texture translation.
- Model and animation import.
- First-person movement.
- Portal placement and traversal.
- Portal-aware rendering and physics.
- Physics props and constraints.
- Puzzle interactions and entity logic.
- Character animation and scripted sequences.
- Soundscapes and positional audio.
- Save/load and progression systems.

## Suggested technical milestones

1. Establish a legally authorized and documented test-data set.
2. Import a small, representative map and its permitted assets.
3. Validate material and model conversion.
4. Implement portal-compatible rendering and traversal as independent Relay systems.
5. Validate physics interactions across portal transitions.
6. Recreate game-specific entity behavior using Relay APIs.
7. Implement a small, self-contained test chamber.
8. Expand compatibility only after each previous milestone is reliable.

## Source code and asset rights

Possessing a copy of a game's source code or assets does not by itself establish permission to copy, modify, port, or redistribute them in an independent engine.

Before using Portal 2 code, assets, or other protected material in Relay, the project must establish the relevant permissions and license terms. Valve's public Source SDK license should not be assumed to grant general permission to transplant Portal 2 code into an unrelated engine.

Relay's general Source-format readers and independently written gameplay systems should remain separate from any Portal 2-specific material.

## Distribution boundary

Unless the necessary rights are obtained, this research must not distribute Portal 2 source code, game assets, converted proprietary assets, or an unauthorized derivative port. Public examples should use original or properly licensed test assets.

## Success criteria

A compatibility milestone should be called successful only when its specific test cases work and are repeatable. Importing a map or displaying a model is not proof that the complete game or its gameplay is compatible.
