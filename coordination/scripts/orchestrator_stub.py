#!/usr/bin/env python3
"""Coordinator-first orchestration stub for Project Axiom.

This script is intentionally lightweight and dependency-free. It provides
typed templates and a minimal command surface for future Python orchestration.
"""

from __future__ import annotations

from dataclasses import dataclass, field
from pathlib import Path
from typing import List


ROOT = Path("/Users/shadi/Documents/Educational Game/coordination")
MASTER_CONTEXT = ROOT / "context" / "master_context.md"
QUESTIONS = ROOT / "inbox" / "questions.md"
DAILY_DIGEST = ROOT / "inbox" / "daily_digest.md"
BACKLOG = ROOT / "tasks" / "backlog.yaml"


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
            f"- id: {self.id}",
            f"  priority: {self.priority}",
            f"  team: {self.team}",
            f"  agent_id: {self.agent_id}",
            f"  topic: {self.topic}",
            f"  decision_needed: {self.decision_needed}",
            "  options:",
        ]
        lines.extend([f"    - {opt}" for opt in self.options])
        lines.append(f"  recommended_option: {self.recommended_option}")
        lines.append(f"  impact_if_delayed: {self.impact_if_delayed}")
        spec_list = ", ".join([f'"{spec}"' for spec in self.related_specs])
        lines.append(f"  related_specs: [{spec_list}]")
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

    def to_yaml_block(self) -> str:
        deps = ", ".join(self.dependencies)
        return "\n".join(
            [
                f"  - id: {self.id}",
                f"    team: {self.team}",
                f"    agent_id: {self.agent_id}",
                f"    focus_area: {self.focus_area}",
                f"    status: {self.status}",
                f"    dependencies: [{deps}]",
                f"    deliverable: {self.deliverable}",
                f"    acceptance_criteria: {self.acceptance_criteria}",
            ]
        )


def verify_scaffold() -> List[str]:
    required = [MASTER_CONTEXT, QUESTIONS, DAILY_DIGEST, BACKLOG]
    missing = [str(path) for path in required if not path.exists()]
    return missing


def main() -> int:
    missing = verify_scaffold()
    if missing:
        print("Missing required coordination files:")
        for path in missing:
            print(f"- {path}")
        return 1

    print("Coordination scaffold verified.")
    print("Use QuestionPacket/TaskRecord dataclasses in this file as canonical Python templates.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
