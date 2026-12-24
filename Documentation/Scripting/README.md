# Relay Scripting and Event Editor

[Back to the main README](../../README.md)

> **Status: Planned.** No scripting runtime or visual editor has been implemented.

## Overview

Relay Engine is intended to support multiple ways of implementing gameplay. Developers should not be forced to choose between native code and visual logic.

The planned systems are:

1. C++ for native engine extensions and performance-sensitive gameplay systems.
2. C# for managed gameplay scripts and general-purpose game logic.
3. Relay Event Editor for row-and-event-based visual programming.
4. Relay Entity I/O for explicit connections between entities.

These systems should share engine APIs and be able to communicate with one another.

## C++ scripting

C++ should provide access to native engine APIs, custom modules, and advanced gameplay systems. The final build, reflection, hot-reload, and ABI models are not yet selected.

## C# scripting

C# should provide an approachable managed scripting workflow for gameplay features such as player behavior, interactions, NPC logic, doors, puzzles, and game rules.

The C# hosting strategy, runtime version, sandboxing, and deployment model remain open technical decisions.

## Relay Event Editor

The primary visual scripting workflow is intended to be inspired by Clickteam Fusion's Event Editor rather than relying exclusively on a node graph.

A typical event would contain conditions and actions arranged in rows. Planned concepts include:

- Multiple conditions and actions per event.
- AND/OR logic.
- Groups and subgroups.
- Enable/disable individual events or groups.
- Loops and repeat events.
- Global and local variables.
- Object-specific conditions and actions.
- Comments, labels, search, and filtering.
- Event ordering and execution controls.
- Debugging and inspection of event values.

The goal is to make structured gameplay logic approachable to developers familiar with event-based tools.

## Entity I/O

Relay should also offer a Source-inspired entity input/output system. An entity output could trigger an input on another entity, with target names, event names, parameters, delays, and optional firing limits.

Entity I/O is complementary to the Event Editor, not a replacement for it.

## Interoperability

The systems should be able to work together. For example, an event could invoke a C# method, a C# script could trigger an entity input, and a C++ module could expose an action to the Event Editor.

The runtime needs one coherent event and object model so developers do not have to maintain duplicate representations of the same game state.

## Visual editor representation

The Event Editor should prioritize readable rows, condition/action columns, groups, and event organization. Node-based sub-tools may still be useful for specialized tasks, but they should not replace the Fusion-inspired event workflow.

## Open questions

- Event execution order and scheduling.
- Script lifetime and object ownership.
- How visual events are serialized and versioned.
- Whether event graphs compile to code, bytecode, or an intermediate representation.
- Hot reload and debugging behavior.
- How native and managed exceptions are handled.
