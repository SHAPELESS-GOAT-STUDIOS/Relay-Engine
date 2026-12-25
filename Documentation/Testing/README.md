# Relay Testing Framework

[Back to the main README](../../README.md)

> **Status: Planned.** No Relay testing framework has been implemented.

## Goal

Relay should include testing tools for engine developers and game developers. Automated tests should help catch regressions in engine systems, assets, maps, scripts, and gameplay behavior.

## Planned test categories

- Unit tests for isolated engine components.
- Integration tests for modules and subsystem interaction.
- Asset validation tests.
- Map and world validation.
- Script and Event Editor tests.
- NPC behavior and navigation tests.
- Physics and collision tests.
- Audio resource validation.
- Networking tests and simulated latency.
- Packaging and installation tests.
- Performance and long-running stability tests.

## Headless testing

Where practical, tests should run without initializing a graphical renderer. This is important for continuous integration, dedicated servers, asset validation, and older or virtualized environments.

## Test fixtures

The repository should contain small, redistributable fixtures designed to exercise format readers and engine systems. Third-party game assets must not be included unless their distribution is explicitly permitted.

## Performance tests

Performance tests should record hardware, operating system, driver, configuration, and test conditions. Results should not be compared as if they came from identical machines.

## Regression testing

Bugs that are fixed should gain a regression test when practical. The testing system should preserve reproducible test inputs and produce useful failure reports.

## Developer workflow

Relay Studio may expose test discovery, execution, and results. Command-line test tools should also be available for automation.
