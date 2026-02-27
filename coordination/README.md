# Project Axiom Coordination Center

This directory implements the coordinator-first operations model for Project Axiom.

## Scope
- 10 role teams, 50 worker IDs.
- Mandatory context synchronization (master + per-agent files).
- Question funnel into a single control chat.
- Sprint 01 research outputs for vertical-slice priorities.

## Canonical Project Source
- `/Users/shadi/Documents/Educational Game/Implementation Plan`

## Write Authority
- `context/master_context.md` is coordinator-only.
- Agents update only their own files under `context/agents/`.

## Core Artifacts
- `context/master_context.md`
- `context/context_sync_protocol.md`
- `context/agents/<AGENT_ID>.md`
- `inbox/questions.md`
- `inbox/daily_digest.md`
- `tasks/backlog.yaml`
- `research/sprint_01/<TEAM_CODE>.md`
- `dev/prototype_zero_cost_mode.md`

## Validation
Run:

```bash
bash /Users/shadi/Documents/Educational\ Game/coordination/scripts/validate_coordination.sh
```
