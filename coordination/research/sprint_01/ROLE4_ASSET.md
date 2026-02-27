# Sprint 01 Research - ROLE4_ASSET (Asset Pipeline)

## Objective
Define compliant source strategy, import-retarget standards, and license audit template.

## Traceable Spec Inputs
- §11.3 Asset Sourcing
- §20.2 ROLE 4
- §2.1 Content Purity Policy

## Findings
- Preferred source order for Sprint 01: Kenney (CC0), Poly Haven (CC0), Quaternius (CC0), then vetted Sketchfab CC-BY with explicit attribution logs.
- Every asset import requires provenance tuple: `asset_id`, `source_url`, `license`, `author`, `download_date`, `hash`.
- Retarget policy: convert all humanoid rigs out of scope; robotic skeleton profile only.
- Texture/material pipeline must enforce PBR consistency and reject content purity violations at intake.

## Import Standards
- Units normalized to centimeters (UE default).
- Forward axis +X, up axis +Z.
- LOD sanity checks and collision primitives required before placement.
- Broken UV or scale mismatch triggers re-import workflow.

## Risk Notes
- High risk: CC-BY attribution omissions.
- Medium risk: hidden suggestive geometry slipping through manual checks without automated content scan.

## Exit Status
- Sprint 01 research complete.
