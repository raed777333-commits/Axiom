# Sprint 01 Research - ROLE8_DEVOPS (Infrastructure)

## Objective
Define UE5 + MCP environment architecture, CI quality gates, and observability baseline.

## Traceable Spec Inputs
- §16 UE5 MCP / Remote Control API Integration
- §20.2 ROLE 8
- §21 Phase 1-2

## Findings
- Environment should separate editor-time MCP services from runtime game server infrastructure.
- CI pipeline stages: lint/static checks -> build -> unit/integration tests -> package artifacts -> deploy preview.
- First observability set should include server health, crash rate, player count, latency percentiles, and virtue score distribution dashboards.
- Build reproducibility requires pinned UE5 source revision and deterministic plugin manifest.

## Baseline Topology
- Build workers for UE5 source builds and test execution.
- MCP service endpoint on controlled network segment, authenticated and audit-logged.
- Artifact repository for binaries, symbols, and test reports.

## Risk Notes
- High risk: long UE5 build times causing pipeline bottlenecks.
- Medium risk: experimental MCP plugin behavior across engine updates.

## Exit Status
- Sprint 01 research complete.

## Decision Update (2026-02-27)
- User selected AWS-native-first for Sprint 02 infrastructure prototypes.
- Prerequisite set: active AWS account, IAM role/policy setup, and network/API access for build and deployment automation.
- Cost-control mode selected: `$0-first` local development, with AWS used only for scheduled smoke/proof tests.
