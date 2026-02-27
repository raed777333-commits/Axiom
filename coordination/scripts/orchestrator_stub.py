#!/usr/bin/env python3
"""Coordinator runtime for Project Axiom's hybrid 50-agent workflow.

This tool stays dependency-free so it can run in local dev or CI.
It provides:
- scaffold/contract verification
- coordination status reporting
- master ledger team snapshot synchronization
- QuestionPacket append for blocker/non-blocker routing
"""

from __future__ import annotations

import argparse
import re
from dataclasses import dataclass, field
from datetime import datetime, timezone
from pathlib import Path
from typing import Dict, Iterable, List, Tuple


ROOT = Path("/Users/shadi/Documents/Educational Game/coordination")
CONTEXT_DIR = ROOT / "context"
AGENTS_DIR = CONTEXT_DIR / "agents"
MASTER_CONTEXT = CONTEXT_DIR / "master_context.md"
QUESTIONS = ROOT / "inbox" / "questions.md"
DAILY_DIGEST = ROOT / "inbox" / "daily_digest.md"
BACKLOG = ROOT / "tasks" / "backlog.yaml"
ROSTER = CONTEXT_DIR / "agent_roster.md"
CONTRACTS = ROOT / "contracts.md"

REQUIRED_MASTER_SECTIONS = [
    "Active Mission",
    "Locked Decisions",
    "Open Blockers",
    "Open Questions To User",
    "Team Status Snapshot",
    "Assumptions In Force",
    "Archived (Closed/Obsolete)",
]

REQUIRED_AGENT_SECTIONS = [
    "Role Scope",
    "Current Assignment",
    "Source References",
    "Findings",
    "Open Questions",
    "Dependencies",
    "Obsolete/Archived Notes",
    "Last Sync Metadata (timestamp, synced_by)",
]

TEAM_PREFIX_TO_CODE: Dict[str, str] = {
    "CPP": "ROLE1_CPP",
    "BP": "ROLE2_BP",
    "LVL": "ROLE3_LEVEL",
    "AST": "ROLE4_ASSET",
    "CNT": "ROLE5_CONTENT",
    "QA": "ROLE6_QA",
    "AUD": "ROLE7_AUDIO",
    "OPS": "ROLE8_DEVOPS",
    "VRT": "ROLE9_VIRTUE",
    "NPC": "ROLE10_NPC",
}

TEAM_EXPECTED_COUNTS: Dict[str, int] = {
    "CPP": 8,
    "BP": 4,
    "LVL": 6,
    "AST": 4,
    "CNT": 6,
    "QA": 10,
    "AUD": 3,
    "OPS": 3,
    "VRT": 3,
    "NPC": 3,
}

PLACEHOLDER_QUESTION_MARKERS = [
    "follow /users/shadi/documents/educational game/coordination/inbox/questions.md",
    "follow /users/shadi/documents/educational game/coordination/inbox/daily_digest.md",
    "team-specific non-blocking queue is currently empty",
    "no active blocker questions currently",
    "none",
]


@dataclass
class QuestionPacket:
    id: str
    priority: str
    team: str
    agent_id: str
    topic: str
    decision_needed: str
    options: List[str] = field(default_factory=list)
    recommended_option: str = ""
    impact_if_delayed: str = ""
    related_specs: List[str] = field(default_factory=list)

    def to_yaml_block(self) -> str:
        lines = [
            f"id: {self.id}",
            f"priority: {self.priority}",
            f"team: {self.team}",
            f"agent_id: {self.agent_id}",
            f"topic: {self.topic}",
            f"decision_needed: {self.decision_needed}",
            "options:",
        ]
        for opt in self.options:
            lines.append(f"  - {opt}")
        lines.append(f"recommended_option: {self.recommended_option}")
        lines.append(f"impact_if_delayed: {self.impact_if_delayed}")
        specs = ", ".join(f'"{item}"' for item in self.related_specs)
        lines.append(f"related_specs: [{specs}]")
        return "\n".join(lines)


@dataclass
class TaskRecord:
    id: str
    team: str
    agent_id: str
    focus_area: str
    status: str
    dependencies: List[str]
    deliverable: str
    acceptance_criteria: str


def now_utc() -> str:
    return datetime.now(timezone.utc).replace(microsecond=0).isoformat().replace("+00:00", "Z")


def read_text(path: Path) -> str:
    return path.read_text(encoding="utf-8")


def write_text(path: Path, text: str) -> None:
    path.write_text(text, encoding="utf-8")


def section_pattern(section_title: str) -> re.Pattern[str]:
    return re.compile(rf"(^## {re.escape(section_title)}\n)(.*?)(?=^## |\Z)", re.MULTILINE | re.DOTALL)


def get_section(text: str, section_title: str) -> str:
    match = section_pattern(section_title).search(text)
    if not match:
        raise ValueError(f"Missing section '{section_title}'")
    return match.group(2)


def replace_section(text: str, section_title: str, new_body: str) -> str:
    match = section_pattern(section_title).search(text)
    if not match:
        raise ValueError(f"Missing section '{section_title}'")
    body_start, body_end = match.span(2)
    normalized = new_body.rstrip() + "\n\n"
    return text[:body_start] + normalized + text[body_end:]


def list_agent_files() -> List[Path]:
    return sorted(AGENTS_DIR.glob("*.md"))


def parse_backlog() -> List[TaskRecord]:
    records: List[TaskRecord] = []
    current: Dict[str, str] | None = None
    raw_text = read_text(BACKLOG)
    for raw_line in raw_text.splitlines():
        line = raw_line.strip()
        if not line:
            continue

        if line.startswith("- id: T-"):
            if current:
                records.append(
                    TaskRecord(
                        id=current.get("id", ""),
                        team=current.get("team", ""),
                        agent_id=current.get("agent_id", ""),
                        focus_area=current.get("focus_area", ""),
                        status=current.get("status", ""),
                        dependencies=[],
                        deliverable=current.get("deliverable", ""),
                        acceptance_criteria=current.get("acceptance_criteria", ""),
                    )
                )
            current = {"id": line.split(":", 1)[1].strip()}
            continue

        if current and ":" in line:
            key, value = line.split(":", 1)
            current[key.strip()] = value.strip().strip('"')

    if current:
        records.append(
            TaskRecord(
                id=current.get("id", ""),
                team=current.get("team", ""),
                agent_id=current.get("agent_id", ""),
                focus_area=current.get("focus_area", ""),
                status=current.get("status", ""),
                dependencies=[],
                deliverable=current.get("deliverable", ""),
                acceptance_criteria=current.get("acceptance_criteria", ""),
            )
        )

    return records


def parse_agent_open_question_count(agent_path: Path) -> int:
    text = read_text(agent_path)
    try:
        open_questions = get_section(text, "Open Questions")
    except ValueError:
        return 0

    count = 0
    for raw_line in open_questions.splitlines():
        line = raw_line.strip()
        if not line.startswith("- "):
            continue
        content = line[2:].strip()
        lowered = content.lower()
        if any(marker in lowered for marker in PLACEHOLDER_QUESTION_MARKERS):
            continue
        count += 1
    return count


def parse_agent_last_sync(agent_path: Path) -> str:
    text = read_text(agent_path)
    try:
        section = get_section(text, "Last Sync Metadata (timestamp, synced_by)")
    except ValueError:
        return "missing"

    match = re.search(r"timestamp:\s*([^\n]+)", section)
    return match.group(1).strip() if match else "missing"


def gather_team_metrics() -> Tuple[Dict[str, int], Dict[str, int], int]:
    per_team_agents: Dict[str, int] = {code: 0 for code in TEAM_PREFIX_TO_CODE.values()}
    per_team_questions: Dict[str, int] = {code: 0 for code in TEAM_PREFIX_TO_CODE.values()}
    stale_or_missing_sync = 0

    for agent_file in list_agent_files():
        agent_id = agent_file.stem
        prefix = agent_id.split("-", 1)[0]
        team_code = TEAM_PREFIX_TO_CODE.get(prefix)
        if not team_code:
            continue
        per_team_agents[team_code] += 1
        per_team_questions[team_code] += parse_agent_open_question_count(agent_file)
        if parse_agent_last_sync(agent_file) == "missing":
            stale_or_missing_sync += 1

    return per_team_agents, per_team_questions, stale_or_missing_sync


def gather_backlog_metrics(records: Iterable[TaskRecord]) -> Tuple[Dict[str, int], Dict[str, Dict[str, int]]]:
    status_totals = {"queued": 0, "in_progress": 0, "blocked": 0, "done": 0}
    team_breakdown: Dict[str, Dict[str, int]] = {
        code: {"queued": 0, "in_progress": 0, "blocked": 0, "done": 0}
        for code in TEAM_PREFIX_TO_CODE.values()
    }

    for record in records:
        status = record.status
        if status not in status_totals:
            continue
        status_totals[status] += 1
        if record.team in team_breakdown:
            team_breakdown[record.team][status] += 1

    return status_totals, team_breakdown


def update_master_last_updated(text: str, timestamp: str) -> str:
    if re.search(r"^> Last Updated: .*$", text, flags=re.MULTILINE):
        return re.sub(r"^> Last Updated: .*$", f"> Last Updated: {timestamp}", text, flags=re.MULTILINE)
    return text


def build_team_status_snapshot() -> str:
    records = parse_backlog()
    status_totals, team_breakdown = gather_backlog_metrics(records)
    per_team_agents, per_team_questions, stale_or_missing_sync = gather_team_metrics()

    lines = [
        f"- Coordinator sync timestamp: {now_utc()}",
        f"- Agent roster files detected: {len(list_agent_files())}/50",
        (
            "- Backlog totals: "
            f"queued={status_totals['queued']}, "
            f"in_progress={status_totals['in_progress']}, "
            f"blocked={status_totals['blocked']}, "
            f"done={status_totals['done']}"
        ),
        f"- Agents with missing sync timestamps: {stale_or_missing_sync}",
        "- Team summary:",
    ]

    for prefix, team_code in TEAM_PREFIX_TO_CODE.items():
        breakdown = team_breakdown[team_code]
        line = (
            f"- {team_code}: agents={per_team_agents[team_code]}, "
            f"tasks(done/in_progress/blocked/queued)="
            f"{breakdown['done']}/{breakdown['in_progress']}/{breakdown['blocked']}/{breakdown['queued']}, "
            f"open_questions={per_team_questions[team_code]}"
        )
        lines.append(line)

    return "\n".join(lines)


def verify_scaffold() -> List[str]:
    errors: List[str] = []

    for required in [MASTER_CONTEXT, QUESTIONS, DAILY_DIGEST, BACKLOG, ROSTER, CONTRACTS]:
        if not required.exists():
            errors.append(f"Missing required file: {required}")

    agent_files = list_agent_files()
    if len(agent_files) != 50:
        errors.append(f"Expected 50 agent files, found {len(agent_files)}")

    for prefix, expected in TEAM_EXPECTED_COUNTS.items():
        found = len(list(AGENTS_DIR.glob(f"{prefix}-*.md")))
        if found != expected:
            errors.append(f"Team {prefix} expected {expected} files, found {found}")

    if MASTER_CONTEXT.exists():
        master_text = read_text(MASTER_CONTEXT)
        if "coordinator-only" not in master_text.lower():
            errors.append("Master write-authority marker missing")
        for section in REQUIRED_MASTER_SECTIONS:
            if f"## {section}" not in master_text:
                errors.append(f"Missing master section: {section}")

    for agent_file in agent_files:
        text = read_text(agent_file)
        for section in REQUIRED_AGENT_SECTIONS:
            if f"## {section}" not in text:
                errors.append(f"Missing section '{section}' in {agent_file.name}")

    if BACKLOG.exists():
        records = parse_backlog()
        if len(records) == 0:
            errors.append("Backlog contains zero task records")
        for record in records:
            if not record.id or not record.team or not record.agent_id:
                errors.append(f"Incomplete task record: {record}")

    return errors


def print_report() -> None:
    records = parse_backlog()
    status_totals, team_breakdown = gather_backlog_metrics(records)
    per_team_agents, per_team_questions, stale_or_missing_sync = gather_team_metrics()

    print("Project Axiom Coordination Report")
    print(f"- Generated: {now_utc()}")
    print(f"- Agent files: {len(list_agent_files())}/50")
    print(f"- Missing sync timestamps: {stale_or_missing_sync}")
    print(
        "- Backlog totals: "
        f"queued={status_totals['queued']}, "
        f"in_progress={status_totals['in_progress']}, "
        f"blocked={status_totals['blocked']}, "
        f"done={status_totals['done']}"
    )
    print("- Team breakdown:")
    for prefix, team_code in TEAM_PREFIX_TO_CODE.items():
        breakdown = team_breakdown[team_code]
        print(
            f"  {team_code} ({prefix}): agents={per_team_agents[team_code]}, "
            f"tasks={breakdown['done']}/{breakdown['in_progress']}/{breakdown['blocked']}/{breakdown['queued']} "
            f"(done/in_progress/blocked/queued), open_questions={per_team_questions[team_code]}"
        )


def sync_master_context() -> None:
    snapshot = build_team_status_snapshot()
    text = read_text(MASTER_CONTEXT)
    text = update_master_last_updated(text, now_utc())
    text = replace_section(text, "Team Status Snapshot", snapshot)
    write_text(MASTER_CONTEXT, text)
    print(f"Synchronized Team Status Snapshot in {MASTER_CONTEXT}")


def _existing_question_ids() -> List[int]:
    values: List[int] = []
    date_tag = datetime.now(timezone.utc).strftime("%Y%m%d")
    pattern = re.compile(rf"Q-{date_tag}-(\d{{3}})")
    for path in [QUESTIONS, DAILY_DIGEST, MASTER_CONTEXT]:
        if not path.exists():
            continue
        for match in pattern.finditer(read_text(path)):
            values.append(int(match.group(1)))
    return values


def next_question_id() -> str:
    date_tag = datetime.now(timezone.utc).strftime("%Y%m%d")
    values = _existing_question_ids()
    next_value = (max(values) + 1) if values else 1
    return f"Q-{date_tag}-{next_value:03d}"


def append_question(packet: QuestionPacket) -> None:
    target = QUESTIONS if packet.priority == "blocker" else DAILY_DIGEST
    header = "## Appended Packets"
    yaml_block = f"```yaml\n{packet.to_yaml_block()}\n```\n"

    text = read_text(target) if target.exists() else ""
    if header not in text:
        if not text.endswith("\n"):
            text += "\n"
        text += f"\n{header}\n\n"
    text += f"{yaml_block}\n"
    write_text(target, text)
    print(f"Appended {packet.id} to {target}")


def build_parser() -> argparse.ArgumentParser:
    parser = argparse.ArgumentParser(description="Project Axiom coordinator CLI")
    sub = parser.add_subparsers(dest="command")

    sub.add_parser("verify", help="Validate scaffold, contracts, roster, and file schemas")
    sub.add_parser("report", help="Print a concise multi-team coordination status report")
    sub.add_parser("sync", help="Update master Team Status Snapshot from current artifacts")

    question = sub.add_parser("question", help="Append a QuestionPacket to blocker/digest inbox")
    question.add_argument("--priority", required=True, choices=["blocker", "high", "normal"])
    question.add_argument("--team", required=True)
    question.add_argument("--agent-id", required=True)
    question.add_argument("--topic", required=True)
    question.add_argument("--decision-needed", required=True)
    question.add_argument("--option", action="append", default=[])
    question.add_argument("--recommended-option", required=True)
    question.add_argument("--impact-if-delayed", required=True)
    question.add_argument("--related-spec", action="append", default=[])
    question.add_argument("--id", default="")

    return parser


def main() -> int:
    parser = build_parser()
    args = parser.parse_args()
    command = args.command or "verify"

    if command == "verify":
        errors = verify_scaffold()
        if errors:
            print("Coordination verification failed:")
            for item in errors:
                print(f"- {item}")
            return 1
        print("Coordination scaffold verified.")
        return 0

    if command == "report":
        errors = verify_scaffold()
        if errors:
            print("Cannot produce report, verification failed:")
            for item in errors:
                print(f"- {item}")
            return 1
        print_report()
        return 0

    if command == "sync":
        errors = verify_scaffold()
        if errors:
            print("Cannot sync master context, verification failed:")
            for item in errors:
                print(f"- {item}")
            return 1
        sync_master_context()
        return 0

    if command == "question":
        packet = QuestionPacket(
            id=args.id or next_question_id(),
            priority=args.priority,
            team=args.team,
            agent_id=args.agent_id,
            topic=args.topic,
            decision_needed=args.decision_needed,
            options=args.option,
            recommended_option=args.recommended_option,
            impact_if_delayed=args.impact_if_delayed,
            related_specs=args.related_spec,
        )
        append_question(packet)
        return 0

    parser.print_help()
    return 1


if __name__ == "__main__":
    raise SystemExit(main())

