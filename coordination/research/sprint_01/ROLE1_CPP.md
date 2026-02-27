# Sprint 01 Research - ROLE1_CPP (C++ Gameplay)

## Objective
Validate movement, weapon prototype, replication risk, and UE5 module boundaries for the vertical slice.

## Traceable Spec Inputs
- §3 Movement System
- §4 Combat & Weapons System
- §12 Virtue Engine
- §13 NPC System
- §15 Multiplayer & Server Architecture
- §20.2 ROLE 1

## Findings
- Use `AxiomGameplay` runtime module for movement/combat/virtue integration and isolate networking helpers in `AxiomNet`.
- Implement movement as a state machine layered over `UCharacterMovementComponent` subclass with deterministic transition guards.
- Weapon prototype should start with two classes: one kinetic hitscan/hybrid and one energy overheat weapon to exercise both damage pipelines.
- Server authority with client-side prediction is feasible for target 100ms latency if reconciliation payloads are compact and state tags are explicit.
- Virtue events should be emitted as immutable gameplay events (`action`, `target`, `context`, `timestamp`) and scored by a separate service layer to avoid combat logic coupling.

## Risk Notes
- High risk: movement feel regressions if stamina/weight modifiers are applied in multiple systems.
- High risk: replication jitter during sprint-slide transitions without explicit compressed flags.
- Medium risk: virtue side effects inside weapon/NPC code paths can cause hard-to-debug feedback loops.

## Recommended Architecture Decisions
- One authoritative movement state source per pawn.
- One weapon fire contract (`TryFire`, `SimulateLocal`, `ServerCommit`) shared by kinetic/energy weapons.
- One virtue event bus consumed by scoring engine, never direct score writes from gameplay components.
- Replication budget target: reconciliation under 3 frames and no desync in synthetic 100ms tests.

## Exit Status
- Sprint 01 research complete.
