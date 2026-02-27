# Sprint 01 Research - ROLE7_AUDIO (Audio Design)

## Objective
Specify adaptive music architecture and SFX coverage for vertical-slice gameplay states.

## Traceable Spec Inputs
- §18 Audio Design
- §10C Psychovisual Moral Atmosphere
- §20.2 ROLE 7

## Findings
- Use three principal adaptive stem families: `explore`, `tension`, `combat`, with smooth crossfades driven by gameplay state and moral-atmosphere index.
- SFX taxonomy should map by system: movement servo, weapon class, repair interaction, biome ambience, UI feedback.
- Voice line synthesis constraints: robotic timbre, clean diction, no affective cues that conflict with content policy.
- Loudness normalization and anti-clipping checks must run before ingest.

## Technical Guidance
- Transition triggers should include debounce windows to prevent rapid mode flapping.
- Ambient loops should be seam-tested for at least 120 seconds.
- Deliver assets with deterministic naming and metadata tags for subsystem lookup.

## Risk Notes
- Medium risk: uncanny outputs from TTS models for NPC lines.
- Medium risk: muddy mix in high-SFX combat scenes without dynamic ducking.

## Exit Status
- Sprint 01 research complete.
