# Relay Profiling and Debugging

[Back to the main README](../../README.md)

> **Status: Planned.** No profiler, debugger integration, or diagnostic suite has been implemented.

## Goal

Relay should make performance problems and runtime behavior visible to developers. A system that cannot be measured or debugged is difficult to optimize and maintain.

## Planned tools

- CPU frame and task timing.
- GPU frame timing where supported.
- Memory allocation and resource tracking.
- Module and plugin performance.
- Asset loading and streaming diagnostics.
- Entity and NPC update costs.
- Physics simulation timing.
- Audio voice and DSP statistics.
- Networking and bandwidth statistics.
- Job scheduler queues and worker utilization.
- Crash reports and structured logs.
- Runtime entity and game-state inspection.

## Performance overlays

A developer should be able to enable overlays showing frame time, CPU and GPU usage, memory, draw calls, active entities, physics bodies, audio voices, and streaming queues.

Metrics must be clearly labeled and should not imply that one number represents total system performance.

## Replay and reproduction

A planned Relay Replay tool may capture selected deterministic inputs, events, and diagnostic state to help reproduce bugs. Full deterministic recording of every physics and network event may not always be possible, so the tool should identify what was and was not captured.

## Crash handling

The engine should capture useful diagnostic context while avoiding secondary crashes in the crash handler. Reports should be opt-in where they involve sending data outside the local machine, and should avoid collecting personal or unrelated files.

## Low-overhead operation

Profiling tools themselves must have configurable overhead. Lightweight runtime diagnostics should be available without enabling expensive editor visualizations.

## Related documentation

- [Performance and Legacy Compatibility](../Performance-Compatibility/README.md)
- [Testing Framework](../Testing/README.md)
- [Relay AI](../Relay-AI/README.md)
