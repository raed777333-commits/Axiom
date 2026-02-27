# Sprint 01 Research - ROLE2_BP (Blueprint Systems)

## Objective
Define reliable Blueprint contracts for repair workbench interactions, HUD widgets, and event triggers.

## Traceable Spec Inputs
- §5 HUD & Survival Systems
- §7 Repair & Crafting
- §20.2 ROLE 2

## Findings
- Repair workflows should be expressed as explicit step graphs with validation per step (`Preconditions`, `Action`, `Verification`, `FailureHint`).
- UMG HUD widgets require event-driven updates from gameplay state dispatchers, not polling, to hit one-frame response targets.
- Trigger reliability improves with idempotent activation design and explicit lock/unlock states.
- Visual error states for invalid repair sequence are required for curriculum clarity and QA reproducibility.

## Recommended Contracts
- `IRepairStepProvider` Blueprint interface for workbench modules.
- `OnStateChanged` event channel for HUD bars (health, armor, stamina, hydration, hunger, temperature, radiation, oxygen).
- Trigger blueprint template with `CanActivate`, `Activate`, `Rollback`, `Cooldown` nodes.

## Risk Notes
- High risk: latent node chains causing race conditions in complex puzzle triggers.
- Medium risk: HUD widget dependency cycles if direct bindings are used heavily.

## Exit Status
- Sprint 01 research complete.
