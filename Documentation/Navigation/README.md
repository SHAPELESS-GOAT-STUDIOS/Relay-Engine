# Relay Dynamic Navigation

[Back to the main README](../../README.md)

> **Status: Planned.** No navigation or pathfinding system has been implemented.

## Goal

Relay navigation is intended to build on familiar navigation-mesh and pathfinding workflows while handling changing environments, moving obstacles, crowds, and traversal actions more robustly.

Dynamic navigation should not mean rebuilding an entire world navigation structure whenever a small object moves.

## Planned architecture

A possible layered design includes:

1. **Static navigation data:** Precomputed walkable areas and connections for stable geometry.
2. **Localized updates:** Rebuild or modify only affected regions when relevant geometry changes.
3. **Dynamic obstacle avoidance:** Adjust movement around moving objects and characters without rebuilding static navigation.
4. **Traversal links:** Explicit actions for jumps, ladders, climbing, elevators, drops, and other supported movement.
5. **Crowd coordination:** Reduce blocking, oscillation, doorway congestion, and repeated collisions.
6. **Tactical queries:** Allow AI to evaluate cover, visibility, danger, and reachable positions.

## Dynamic world changes

The system should respond to supported events such as:

- Doors opening, closing, locking, or being destroyed.
- Moving platforms and elevators changing position.
- Temporary obstacles appearing.
- Destructible geometry changing walkable space.
- Objects being moved into or out of a path.
- Traversal links becoming unavailable or available.

Not every moving prop should become a navigation obstacle. Developers should be able to define which objects affect navigation and at what cost.

## Pathfinding and movement

Path selection and physical movement should be separate. A pathfinder provides a route; the locomotion system is responsible for following it, avoiding local obstacles, and handling movement constraints.

The system should support path costs, preferred routes, forbidden areas, navigation modifiers, and custom traversal actions.

## Crowd behavior

NPCs should be able to pass one another and negotiate narrow spaces without excessive CPU usage. The system should expose tunable agent sizes, avoidance quality, update budgets, and congestion diagnostics.

## Editor visualization

Relay Studio should be able to display:

- Walkable and non-walkable areas.
- Navigation regions and connections.
- Pathfinding routes.
- Dynamic obstacles.
- Traversal links.
- Path failures and unreachable goals.
- Per-agent avoidance and navigation state.

## Performance and reliability

Navigation updates should be asynchronous where safe, localized, cancellable, and budgeted. A failed update should not corrupt the last valid navigation data. NPCs should receive an explicit path-failure result and be able to wait, retry, choose another goal, or use a game-authored fallback.

## Related documents

- [Relay AI](../Relay-AI/README.md)
- [World Simulation](../World-Simulation/README.md)
- [Profiling and Debugging](../Profiling-Debugging/README.md)
