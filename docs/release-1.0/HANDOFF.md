# CCOD v1.0.0 — Release planning handoff

**Date:** 2026-12-01. **Work performed:** repository inspection and release planning only. This package is a proposal, not a committed release plan or approval. No GitHub changes, branch merges, tags or releases were performed during this planning turn. Preserve the already green integration commit.

## Resume here

- Repository: https://github.com/Neguchads/ccod-xbox-recomp
- PR: https://github.com/Neguchads/ccod-xbox-recomp/pull/29 (open, draft, unmerged at inspection).
- Reviewed head: `4459ac3f79f4b7859f21c2263b59f3367f1f8783`. All five Actions workflows passed on that head. Recheck before any write or merge. A successful CodeQL run is not proof of an empty security alert inventory.
- Main and development recovery refs: `archive/pre-consolidation-main-20261201`, `archive/pre-consolidation-development-20261201`. Existing integration has both histories. No force push or deletion.
- Latest listed published release: v0.1.0. No final release is approved.
- First blocking task: full Windows native build, verification, hook linkage and disposable-save gameplay testing on PR #29. Use existing `docs/consolidation/NATIVE_VALIDATION.md`; only owner launches the game. Preserve original saves and do not publish generated game code or commercial content.
- Next technical priority: issue #4, moving-surface rendering. Investigate #19 only as useful corroboration; defer #20 unless an existing regression demands a fix; complete #22 metadata/install verification if launcher is advertised.
- Branch protections and actual alert inventory require review; admin changes were not performed. Legacy branch hashes compared, semantic/provenance review not complete. GPLv2 donor port versus MIT SDK patches must be distinguished. Preserve unresolved branches and quarantined work.

## Proposed repository documentation destinations

After maintainer approves this plan, integrate via a documentation PR based on the appropriate reviewed development baseline, e.g. `docs/release-1.0/ROADMAP.md`, `docs/release-1.0/QA_MATRIX.md`, and `docs/release-1.0/HANDOFF.md`. Link from current consolidation docs and homepage without labeling any untested feature stable. If docs are added to PR #29 instead, revalidate its new head before merge. Avoid creating redundant parallel systems.

## Decision log

- Windows x64 supported USA game as first stable target; Linux/Proton deferred unless tested.
- Scope freeze; no additional save/graphics/menu features. Existing unsafe/unfinished work stays disabled or isolated until verified.
- Internal stabilization → beta → release candidate → v1.0.0; no mandatory intermediate v0.2.0 and no arbitrary dates.
- Zero known P0/P1 defects in supported scope, full normal campaign, native saves, reviewed security/license findings, verified final package, owner approval and independent review before release. QA matrix targets and priority classifications are proposed, not measured results.
- Existing release tooling and native validation scripts are reused. No new dependencies required by this plan.
- GitHub Actions coverage is source-only; actual binary and game runtime approval cannot be inferred from those checks.

## Next session inputs

Provide exact candidate SHA, SDK/toolchain versions, full build exit status, `tools/verify.cmd` outcome, sanitized relevant diagnostics, native hook evidence, disposable-save checks and any reproduction of #4. Do not attach proprietary game data, personal saves, private paths or raw secret-bearing logs. Update [ROADMAP.md](ROADMAP.md) and [QA_MATRIX.md](QA_MATRIX.md) with real results. No stable release until the release owner approves the verified gates.

## Repository registration — follow-up

The maintainer requested registration of this plan as a separate documentation PR and continued consolidation. The original planning record above is retained as historical context. This branch is based on development `0f4ec4e42d077412f8147f994b1bc21f1d268804`; it contains documentation only, not the integration runtime. PR #29 remains the native consolidation gate. Link this plan from the consolidated homepage after reconciliation, avoiding an unnecessary conflict between the two PRs. No stable release is approved.
