#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
AGENTS_DIR="$ROOT/context/agents"
RESEARCH_DIR="$ROOT/research/sprint_01"
BACKLOG="$ROOT/tasks/backlog.yaml"
MASTER="$ROOT/context/master_context.md"

fail() {
  echo "[FAIL] $1" >&2
  exit 1
}

pass() {
  echo "[PASS] $1"
}

require_file() {
  local path="$1"
  [[ -f "$path" ]] || fail "Missing file: $path"
}

require_file "$MASTER"
require_file "$ROOT/inbox/questions.md"
require_file "$ROOT/inbox/daily_digest.md"
require_file "$BACKLOG"
require_file "$ROOT/contracts.md"
require_file "$ROOT/context/agent_roster.md"

TOTAL="$(find "$AGENTS_DIR" -maxdepth 1 -type f -name '*.md' | wc -l | tr -d ' ')"
[[ "$TOTAL" == "50" ]] || fail "Expected 50 agent files, found $TOTAL"
pass "Roster integrity: 50 agent context files"

check_team_count() {
  local prefix="$1"
  local expected="$2"
  local found
  found="$(find "$AGENTS_DIR" -maxdepth 1 -type f -name "${prefix}-*.md" | wc -l | tr -d ' ')"
  [[ "$found" == "$expected" ]] || fail "Team $prefix expected $expected files, found $found"
  pass "Team count $prefix = $expected"
}

check_team_count CPP 8
check_team_count BP 4
check_team_count LVL 6
check_team_count AST 4
check_team_count CNT 6
check_team_count QA 10
check_team_count AUD 3
check_team_count OPS 3
check_team_count VRT 3
check_team_count NPC 3

rg -q "Write Authority: coordinator-only" "$MASTER" || fail "Master write authority guard missing"
pass "Context write-control marker present"

for section in \
  "## Active Mission" \
  "## Locked Decisions" \
  "## Open Blockers" \
  "## Open Questions To User" \
  "## Team Status Snapshot" \
  "## Assumptions In Force" \
  "## Archived (Closed/Obsolete)"
do
  rg -Fq "${section}" "$MASTER" || fail "Missing master section: $section"
done
pass "Master schema sections present"

for f in "$AGENTS_DIR"/*.md; do
  for section in \
    "## Role Scope" \
    "## Current Assignment" \
    "## Source References" \
    "## Findings" \
    "## Open Questions" \
    "## Dependencies" \
    "## Obsolete/Archived Notes" \
    "## Last Sync Metadata (timestamp, synced_by)"
  do
    rg -Fq "${section}" "$f" || fail "Missing section '$section' in $f"
  done
done
pass "Per-agent schema sections present"

for file in \
  ROLE1_CPP.md ROLE2_BP.md ROLE3_LEVEL.md ROLE4_ASSET.md ROLE5_CONTENT.md \
  ROLE6_QA.md ROLE7_AUDIO.md ROLE8_DEVOPS.md ROLE9_VIRTUE.md ROLE10_NPC.md SYNTHESIS.md
  do
  require_file "$RESEARCH_DIR/$file"
done
pass "Sprint 01 research deliverables present"

TASKS="$(rg -n "^  - id: T-" "$BACKLOG" | wc -l | tr -d ' ')"
[[ "$TASKS" == "10" ]] || fail "Expected 10 task records, found $TASKS"
DONE="$(rg -n "^    status: done$" "$BACKLOG" | wc -l | tr -d ' ')"
[[ "$DONE" == "10" ]] || fail "Expected 10 done tasks, found $DONE"
pass "Task backlog integrity verified"

rg -q "Archived" "$MASTER" || fail "Pruning/archival section missing"
pass "Pruning model marker present"

echo "All coordination validations passed."
