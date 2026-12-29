# Relay SDK

[Back to the main README](../../README.md)

> **Status: Planned.** No SDK has been released.

## Overview

The Relay SDK is intended to make Relay a platform for game development and engine extension, not only a tool used internally by SHAPELESS GOAT STUDIOS.

The Base SDK is planned to ship the source code for the distributable engine components alongside development libraries, tools, headers, documentation, samples, and build utilities. Components intentionally designated proprietary—such as certain project-protection components—may be distributed in compiled form under separate terms.

The exact licensing and source-availability boundaries must be published before an SDK release.

## Base SDK

The general-purpose Base SDK is intended to include:

- Engine source code for components designated source-distributed.
- Public C++ headers and libraries.
- C# APIs and runtime integration components.
- Module development interfaces.
- Entity and gameplay APIs.
- Event Editor extension APIs.
- Rendering, physics, audio, UI, and networking interfaces.
- Asset import and compilation interfaces.
- Standalone development tools.
- Tools that can also be docked inside Relay Studio.
- Documentation, examples, templates, and test projects.
- Version and dependency information.

## Game SDKs

A game developer may distribute a game-specific SDK containing the tools and interfaces needed to create content for that particular game.

Possible contents include:

- Game-specific entity definitions.
- Map editing configurations.
- Model, material, and sound authoring support.
- Game-specific scripting interfaces.
- Example maps and projects.
- Build and validation tools.
- Modding documentation.
- A compatibility declaration for the game's version.

A game SDK should not automatically include proprietary game assets or grant rights the game developer does not possess.

## Modding SDK

The Modding SDK is intended for developers who want to create compatible content or extensions without needing the original full development project.

Possible capabilities include map creation, asset import, custom entities, gameplay extensions, package creation, and supported UI customization. Actual permissions depend on the game developer's published modding terms and project configuration.

## External format SDKs

Relay may use independently maintained format SDKs when their APIs, licenses, and platform requirements are compatible with the engine. These dependencies should be version-pinned and documented separately from the Relay SDK itself.

One planned integration is the public [RBGI Format SDK](https://github.com/sonicFanTech/RBGIFormat-SDK), which provides the format layer for loading, saving, and validating `.RBGI` files. The official [MozAluz RBGI Viewer and Editor](https://sonicfantech.org/Site/MozAluz-RBGITools/) are separate applications and are not part of the Relay SDK.

See [Asset Formats and External Tools](../Asset-Formats/README.md) for the current planned format list and external project references.

## SDK versioning

SDK releases should be matched to engine versions and declare:

- Engine version compatibility.
- API version.
- Module versions.
- Tool versions.
- Required runtimes and compilers.
- Breaking changes and migration notes.
- Licensing for included components and dependencies.

## Source distribution and proprietary components

Relay's intended distribution model is a hybrid: many engine components are planned to have source available, while a limited number of components may remain proprietary and be distributed only in compiled form.

The project must clearly identify each component's license and source-availability status. "Source available" and "open source" are not interchangeable labels.

## SDK Manager

A future Relay SDK Manager may install engine versions, SDK versions, modules, tools, documentation, and samples. It should identify incompatible versions before changing a developer's environment.

## Related documents

- [Modular Architecture](../Modularity/README.md)
- [Development Tools](../Development-Tools/README.md)
- [Project Protection](../Protection/README.md)
