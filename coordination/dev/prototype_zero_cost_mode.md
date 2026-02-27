# Prototype Mode: `$0-First`

## Goal
Keep prototyping cost at or near zero while preserving an AWS-native upgrade path.

## Operating Policy
1. Local-first is default for coding, testing, and iteration.
2. AWS is used only for short, scheduled smoke tests.
3. Any always-on cloud resource is disallowed in this mode.

## Credentials Requirement
1. Local coding/prototyping start: no AWS credentials required.
2. AWS smoke tests: AWS account + IAM credentials required.
3. CI jobs that touch AWS: credentials required only for those cloud stages.

## Prototype Access by Phase
1. Research/Design phase:
- Access method: documentation artifacts only.
- User access: coordination files and reports in repository.
2. Local implementation phase:
- Access method: run prototype on local machine (editor/play mode or local build).
- User access: direct local execution and testing on your machine.
3. Internal milestone phase:
- Access method: packaged build artifact from local CI.
- User access: run build package for each milestone checkpoint.
4. Cloud smoke-test phase:
- Access method: short-lived AWS deployment windows.
- User access: connect during test window, then environment is shut down.

## Cost Guardrails
1. Local mode is default working mode.
2. Cloud tests must be time-boxed and explicitly scheduled.
3. Shut down cloud resources immediately after smoke test completion.
4. No unmanaged background services in AWS between test windows.

## When to Switch Out of `$0-First`
1. Multiplayer behavior can no longer be validated locally.
2. Latency, autoscaling, or cloud observability tests become blocking.
3. Release-readiness requires persistent staging.
