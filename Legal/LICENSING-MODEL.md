# Relay Engine — Licensing Model (Planning)

[Back to Legal Documents](README.md) · [Back to the main README](../README.md)

> **Status: Proposed direction only.** Final licenses have not been selected.

## Intended approach

Relay Engine is planned as a hybrid-distribution project. The intention is to distribute source code for most engine components alongside the Base SDK, while keeping a small number of specifically identified components proprietary and distributing those components in compiled form.

This model must be documented precisely. A source-distributed component is not automatically open source, and a compiled component is not automatically protected from reverse engineering.

## Proposed component categories

| Category | Intended distribution | License decision |
|---|---|---|
| Engine core and general modules | Source with SDK | To be selected |
| Public C++ headers and APIs | Source | To be selected |
| C# APIs and managed libraries | Source where applicable | To be selected |
| Editor tools | Source or separately licensed packages | To be selected |
| Protection components | Compiled, proprietary | To be drafted and reviewed |
| Runtime redistribution files | Distributed with games under runtime terms | To be selected |
| Third-party dependencies | According to upstream licenses | Must be inventoried |

## Decisions required

Before release, SHAPELESS GOAT STUDIOS must decide:

- Whether source-distributed components are permissively licensed, copyleft, or source-available.
- Whether commercial game development and distribution are allowed.
- Whether modifications may be redistributed.
- Whether attribution is required.
- Whether a royalty or separate commercial agreement applies.
- How contributions are licensed.
- How proprietary modules interact with source-distributed code.
- Which runtime files can be redistributed with a game.
- How third-party notices and source offers are handled.

## Compatibility and third-party intellectual property

Relay's independent format readers and tools must be developed and distributed lawfully. Source compatibility does not transfer ownership of Valve's code, assets, or trademarks. Imported content remains subject to its own rights and licenses.

## Do not use a placeholder license as a final license

Until the above choices are made, the repository should not imply that the whole project is MIT, GPL, Apache, or another standard open-source license. Each released component should have a clear license file or notice.
