# Context Sync Protocol (Mandatory)

## Purpose
Keep coordinator and all role agents synchronized as context evolves.

## Required Workflow
1. Read `/Users/shadi/Documents/Educational Game/coordination/context/master_context.md` before starting work.
2. Read your own file in `/Users/shadi/Documents/Educational Game/coordination/context/agents/<AGENT_ID>.md`.
3. When context changes, update your agent file immediately with:
- new findings
- new dependencies
- new open questions
- obsolete notes moved to `## Obsolete/Archived Notes`
4. Submit updates to coordinator.
5. Coordinator deduplicates and writes the master ledger.

## Write Authority
- Coordinator-only: `/Users/shadi/Documents/Educational Game/coordination/context/master_context.md`
- Agent-writable: own file only under `/Users/shadi/Documents/Educational Game/coordination/context/agents/`

## Context Change Rules
- Add context only if it affects architecture, safety, legal/curriculum accuracy, quality gates, delivery risk, or user decisions.
- Remove irrelevant context from active sections and move it to archived sections with date + closure reason.
- Never delete unresolved blockers or open decisions.

## Pruning Standard (State-Based)
- Active view keeps:
- open blockers
- open questions
- current assumptions
- active assignments
- Archived view stores:
- closed blockers
- obsolete assumptions
- superseded findings

## Question Escalation
- Blockers: write to `/Users/shadi/Documents/Educational Game/coordination/inbox/questions.md` and escalate immediately in chat.
- Non-blocking: write to `/Users/shadi/Documents/Educational Game/coordination/inbox/daily_digest.md`.

## Compliance Requirement
This protocol is required for all role agents and coordinator updates.
