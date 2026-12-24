# Relay Project Protection

[Back to the main README](../../README.md)

> **Status: Planned policy and technical design.** No protection system has been implemented. Technical protections can raise the cost of unauthorized inspection, but cannot guarantee that a distributed program will never be reverse engineered.

## Purpose

Relay is intended to provide game developers with controls that communicate and enforce their published permissions through official Relay tools. The goal is to respect creators' work and discourage unauthorized reconstruction or extraction.

## Allow Decomp

A planned project setting named **Allow Decomp** will determine whether official Relay decompilation and project-inspection tools may reconstruct supported project information from a distributed game.

The intended default is disabled unless a developer explicitly permits decompilation.

When disabled, official Relay decompilation tools should refuse the protected operation. This policy should be represented in signed build metadata and enforced by the official toolchain and runtime protection components.

## Related permissions

Decompilation is not the same as modding or asset extraction. A future project configuration may expose separate permissions, such as:

- Allow Decomp — whether official tools may reconstruct supported project information.
- Allow Asset Extraction — whether supported tools may export game assets.
- Allow Modding — whether supported mod packages may be loaded.
- Allow Script Inspection — whether distributed script information may be inspected.
- Allow Project Editing — whether editable project data is provided.

The exact meaning and enforcement scope of each permission must be specified before implementation.

## Technical limits

No client-side setting, signed file, DLL, encryption scheme, or integrity check can make reverse engineering mathematically impossible after a game is distributed to a machine controlled by someone else.

A determined attacker may patch a local executable, inspect memory, observe files after decryption, or write an independent tool that does not honor Relay's policy.

Relay can:

- Make official tools respect project permissions.
- Use signed metadata and integrity checks.
- Omit unnecessary editor metadata from release builds.
- Protect selected assets at rest where appropriate.
- Use server-side logic for sensitive online systems.
- Publish clear legal terms and respond to documented violations.

Relay must not promise an unbreakable "no decompilation ever" guarantee.

## AI usage policy

The project owner intends to prevent official Relay AI integrations from using protected project content without explicit authorization. AI features should be opt-in, explain what project data they process, and respect the game's published permissions.

Relay cannot technically control every third-party AI service or prevent an unrelated external model from helping someone write general-purpose code. The project's terms can govern use of Relay services and access to protected project data, but they cannot guarantee control over systems outside Relay's operation.

## Proprietary protection components

Some protection-related components may be distributed in compiled form and remain proprietary, while other engine components are source-distributed under their own licenses. The boundaries and licenses must be stated clearly.

Keeping a component closed source does not, by itself, make its enforcement impossible to bypass.

## Enforcement and reporting

The project may establish a process for reporting tools or services that violate valid license terms or redistribute protected material without permission. Any takedown request should be based on a specific legal or platform policy basis and handled through the relevant platform's procedures; criticism or interoperability tools should not be treated as infringing merely because they exist.

## Developer responsibility

Game developers are responsible for choosing permissions, publishing clear terms, and ensuring that they have the rights to protect or distribute the material included in their games.
