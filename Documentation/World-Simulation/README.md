# Relay World Simulation

[Back to the main README](../../README.md)

> **Status: Planned.** Dynamic world simulation and persistence have not been implemented.

## Goal

Relay should support worlds that can change during play. Objects, mechanisms, lights, hazards, and selected environmental features should be able to react to players, NPCs, physics, and game events.

The system should be flexible without requiring every object to be simulated at full detail all the time.

## Planned capabilities

- Moveable and physics-driven objects.
- Constraints and mechanical interactions.
- Breakable props and selected destructible structures.
- Switchable, damaged, or movable lights.
- Fire, smoke, electricity, water, and other environmental effects.
- Doors, elevators, platforms, machinery, and interactive devices.
- Objects that respond to forces, projectiles, and explosions.
- Game-authored environmental state changes.
- Optional persistence of selected world changes.

## Simulation levels

Developers should be able to choose how much simulation an object needs:

- Static: no runtime movement.
- Kinematic: moves under game control.
- Dynamic: simulated by the physics system.
- Sleeping: inactive until relevantly disturbed.
- Simplified distant simulation: reduced update frequency or approximation.
- Cosmetic: visual-only behavior without expensive physical simulation.

## Persistence

The engine should provide a save-state framework for developers to mark selected objects and world variables as persistent. Persistence should be explicit and versioned, not an automatic serialization of every runtime object.

## World streaming

Large worlds should be able to load and unload regions as needed. Streaming should have configurable memory budgets, prefetch policies, and safe transitions. The runtime should avoid blocking the main thread on large asset reads where practical.

## Destruction boundaries

Fully destructible arbitrary geometry is expensive and difficult to make deterministic. Relay should support authored breakable pieces, damage states, debris budgets, and optional specialized destruction modules rather than promise unlimited real-time destruction on all hardware.

## Performance and legacy hardware

Dynamic simulation must have strict budgets. Developers should be able to cap active rigid bodies, debris, particle effects, light updates, and persistent objects. Older hardware should receive simplified simulation profiles.

## Related documents

- [Dynamic Navigation](../Navigation/README.md)
- [Relay AI](../Relay-AI/README.md)
- [Surface System](../Surface-System/README.md)
- [Performance and Compatibility](../Performance-Compatibility/README.md)
