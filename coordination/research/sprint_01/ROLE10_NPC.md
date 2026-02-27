# Sprint 01 Research - ROLE10_NPC (NPC Personality & Memory)

## Objective
Define personality schema, memory persistence model, and trust dynamics for NPC interactions.

## Traceable Spec Inputs
- §13 NPC Relationship & Social System
- §20.2 ROLE 10
- §12 Virtue interactions with NPC response

## Findings
- NPC schema should include stable identity traits, role archetype, moral baseline, and communication style constraints.
- Memory model should separate short-term encounter state from long-term relationship memory with decay/retention policies.
- Trust adjustments should be asymmetric: trust loss is fast, trust recovery is slow and requires consistent pro-social actions.
- Personality differentiation requires mandatory trait distance thresholds across same-archetype NPCs.

## Data Model Recommendations
- `npc_profile`: immutable traits and narrative anchors.
- `npc_memory_log`: timestamped event impressions with confidence weighting.
- `npc_relationship_state`: trust, respect, fear, affinity, and recent trend.

## Risk Notes
- Medium risk: homogeneous dialogue if trait matrices are too narrow.
- Medium risk: memory bloat without pruning and summary snapshots.

## Exit Status
- Sprint 01 research complete.
