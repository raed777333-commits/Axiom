# Sprint 01 Research - ROLE3_LEVEL (Level Construction)

## Objective
Produce a build checklist for Urban Decay biome with measurable navmesh and lighting quality gates.

## Traceable Spec Inputs
- §6 Biome & Environmental Systems
- §17 Graphics & Rendering
- §20.2 ROLE 3
- §21 Phase 2 (one biome vertical slice)

## Findings
- Level assembly sequence should be: terrain blockout -> traversal routes -> critical mission beats -> prop pass -> lighting pass -> navmesh validation.
- Nav mesh target of 95%+ walkable coverage is realistic if traversal blockers and prop collision channels are validated before final bake.
- Lumen constraints: maintain consistent exposure volumes and avoid emissive overdrive in fog-heavy zones.
- PCG rules need hard exclusion volumes for water/lava/mission-critical puzzle zones.

## Urban Decay Checklist
- Landmark anchors: collapsed transit hub, flooded power substation, civic command shell.
- Traversal loops: primary, alternate, emergency route.
- Hazard placement: electrical surge pockets, unstable structures, contaminated water.
- Spawn logic: hostile bots, civilians, repair points, legal/civic terminals.

## Risk Notes
- Medium risk: floating props and Z-fighting in densely layered debris sets.
- Medium risk: Lumen noise in low-light rain scenarios without reflection budget limits.

## Exit Status
- Sprint 01 research complete.
