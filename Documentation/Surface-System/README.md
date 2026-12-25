# Relay Surface System

[Back to the main README](../../README.md)

> **Status: Planned.** The surface definition and interaction system have not been implemented.

## Goal

Relay should provide one shared surface/material property system that can inform multiple gameplay and presentation systems.

A surface definition should be reusable by physics, footsteps, projectiles, particles, audio, vehicles, and environmental interactions.

## Example surface definition

A developer might define a "Concrete" surface with:

- Physical density and mass-related properties where applicable.
- Friction and restitution parameters.
- Footstep and impact sound sets.
- Bullet impact effects.
- Particle and decal choices.
- Breakability or damage behavior.
- Gameplay tags such as slippery, conductive, or climbable.

The example properties above are illustrative. The final schema and ownership of physical properties must be designed carefully to avoid duplicating material and physics data.

## Example interactions

| Surface | Possible behavior |
|---|---|
| Concrete | Hard footsteps, dust impacts, typical rigid collision. |
| Metal | Metallic impacts, sparks for suitable effects, conductive tag if authored. |
| Wood | Wooden footsteps and authored breakable variants. |
| Glass | Fragile material with glass impact effects and break behavior. |
| Dirt | Softer footsteps and dust effects. |
| Water | Splash audio and water interaction behavior. |

These are examples only; developers should be able to define entirely custom surfaces.

## Shared use

- Player and NPC footsteps.
- Projectile and bullet impacts.
- Physics collision sounds.
- Vehicle traction and tire effects.
- Particle and decal selection.
- Environmental interaction rules.
- Material and gameplay diagnostics.

## Authoring

Relay Studio should provide a Surface Editor with preview controls and validation. Game-specific surface libraries should be reusable across projects when licensing permits.

## Compatibility

The import pipeline may translate supported Source surface properties and material metadata into Relay surface definitions. Not all Source shader or surface behavior will have a direct equivalent.
