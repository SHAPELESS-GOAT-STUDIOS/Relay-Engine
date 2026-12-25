# Relay AI and NPC Systems

[Back to the main README](../../README.md)

> **Status: Planned.** Relay AI and NPC behavior systems have not been implemented.

## Goal

Relay AI is intended to provide flexible, debuggable, and scalable gameplay intelligence. NPCs should be able to perceive their environment, choose tasks, navigate, coordinate, and react to changes without requiring every action to be individually scripted.

AI behavior should be deterministic and inspectable by default. Generative AI is not required for ordinary NPC behavior.

## Behavior architecture

Potential building blocks include:

- Finite state machines.
- Behavior trees.
- Utility-based decision making.
- Goal and task systems.
- Schedules and scripted sequences.
- Perception systems for sight, hearing, and other game-specific senses.
- Memory and blackboard data.
- Squad and group coordination.
- Event-driven reactions.

Developers should be able to combine these approaches through APIs and Relay's visual tools.

## NPC behavior

NPCs may be configured to:

- Patrol and follow schedules.
- Investigate sounds and disturbances.
- Remember last-known player or object locations.
- Seek cover and avoid hazards.
- Coordinate with squad members.
- Change tasks when doors, routes, or objectives change.
- Interact with supported world objects.
- Resume interrupted tasks when appropriate.

The actual capabilities depend on the game and the AI behavior authored by its developer.

## NPC memory

A game may give NPCs limited, explicit memory for events such as last-seen targets, known hazards, previously visited locations, team information, or interrupted tasks.

Memory should have clear lifetime and capacity rules. It should not imply that every NPC stores a complete permanent record of the world.

## Navigation integration

Relay AI should use the navigation services described in [Dynamic Navigation](../Navigation/README.md). AI decision-making and pathfinding should be separate systems so developers can replace or extend either one.

## AI debugger

Relay Studio should eventually provide an AI debugger with:

- Current behavior state and active task.
- Current goal and destination.
- Navigation path and path status.
- Perception targets and recent sensory events.
- Selected memory and blackboard values.
- Decision history or explanation traces.
- Squad relationships and coordination state.
- Performance and update-budget information.

Developers should be able to pause, inspect, and step through supported AI behavior in a test session.

## Performance

AI must be budgeted. Not every NPC needs to run full perception and decision logic every frame. Relay should support relevance-based updates, staggered thinking intervals, distance/visibility tiers, simplified distant behavior, and predictable maximum work budgets.

## Visual scripting

NPC actions and events should be exposed to the Event Editor and entity I/O where practical. Complex behavior should remain scriptable in C++ or C#.

## Design principle

NPC intelligence should be useful, believable, configurable, reproducible, and debuggable—not a black box that unpredictably consumes CPU time.
