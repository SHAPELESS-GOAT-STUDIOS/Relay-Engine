# Relay Animation System

[Back to the main README](../../README.md)

> **Status: Planned.** The animation runtime and authoring tools have not been implemented.

## Goal

Relay should provide a flexible animation system for characters, props, and interactive objects. It should combine authored animation clips with procedural adjustments and physics-driven reactions.

## Planned features

- Skeletal animation and skinning.
- Animation state machines.
- Blend trees and layered animation.
- Crossfades and transition rules.
- Inverse kinematics.
- Procedural look-at and body tracking.
- Facial animation and lip synchronization.
- Ragdoll physics.
- Animation/physics blending.
- Attachments and animated props.
- Retargeting where supported by compatible skeletons.

## Animation and physics interaction

A character should be able to transition between authored animation and physics-driven movement. For example, an NPC may walk normally, react to an impact, enter a ragdoll state, and recover if the game allows it.

This requires explicit control over which body parts are animated or simulated, how control is blended, and which recovery animations are valid.

## Authoring tools

A future animation tool should provide clip inspection, timeline editing, skeleton display, animation events, blend/state configuration, and preview controls.

The Model Viewer should provide basic animation inspection even when the full animation editor is not open.

## Performance

The engine should support animation LOD, reduced update rates for distant characters, efficient skeletal evaluation, and configurable limits. Facial and procedural features should be optional.

## Format compatibility

Selected Source model and animation formats may be imported under the Source Compatibility plan. Imported content must be validated and translated to Relay's own runtime representation.
