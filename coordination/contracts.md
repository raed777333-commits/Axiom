# Coordination Contracts

## Paths
- `/Users/shadi/Documents/Educational Game/coordination/context/master_context.md`
- `/Users/shadi/Documents/Educational Game/coordination/context/agents/<AGENT_ID>.md`
- `/Users/shadi/Documents/Educational Game/coordination/inbox/questions.md`
- `/Users/shadi/Documents/Educational Game/coordination/inbox/daily_digest.md`
- `/Users/shadi/Documents/Educational Game/coordination/tasks/backlog.yaml`
- `/Users/shadi/Documents/Educational Game/coordination/research/sprint_01/<TEAM_CODE>.md`

## `master_context.md` schema
```md
# Master Context Ledger
## Active Mission
## Locked Decisions
## Open Blockers
## Open Questions To User
## Team Status Snapshot
## Assumptions In Force
## Archived (Closed/Obsolete)
```

## `agents/<AGENT_ID>.md` schema
```md
# Agent Context - <AGENT_ID>
## Role Scope
## Current Assignment
## Source References
## Findings
## Open Questions
## Dependencies
## Obsolete/Archived Notes
## Last Sync Metadata (timestamp, synced_by)
```

## `QuestionPacket`
```yaml
id: Q-YYYYMMDD-###
priority: blocker|high|normal
team: ROLE_CODE
agent_id: AGENT_ID
topic: short title
decision_needed: one-sentence decision request
options:
  - option_a
  - option_b
recommended_option: option_a
impact_if_delayed: one sentence
related_specs: ["§x.y", "§z.w"]
```

## `TaskRecord`
```yaml
id: T-YYYYMMDD-###
team: ROLE_CODE
agent_id: AGENT_ID
focus_area: short label
status: queued|in_progress|blocked|done
dependencies: []
deliverable: path
acceptance_criteria: one sentence
```
