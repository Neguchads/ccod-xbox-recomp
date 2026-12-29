# Consolidation roadmap

## Update — 2026-12-29

- PC save/load wording is connected to the runtime hook on a temporary branch based on `development`. Automated coverage checks all 62 IDs in both languages and preserves native fallback behavior.
- Release build, local regression suite, focused CTest and scoped Gitleaks scans passed. In-game dialog review and PR integration remain open.
- Visual acceptance should cover a disposable profile, empty and occupied slots, overwrite/cancel prompts, and switching between PT-BR and English. Preserve the user's normal saves.

## Current branch unification — 2026-12-21

- [x] Merge PRs #40, #41 and #42; synchronize CodeQL v4.39.7 and setup-python v7.1.0 across `main`, `development` and `tests`.
- [x] Isolate the documentation/governance payload of PR #38 on current `development`, excluding conflicting runtime changes.
- [x] Change the branch governance contract and regression CI trigger to require exactly `main`, `development` and `tests`.
- [x] Run docs/source-only checks on PR #43 and merge it; synchronize `tests` with PR #44 and verify equal trees.
- [x] Isolate the five code/spec commits from PR #39 on current development, excluding stale handoff-only commits and the unrelated integration history.
- [x] Build and run Windows source-only CTest (11/11) and selected Python checks (30/30) for the isolated PR #39 candidate.
- [x] Restore the missing runtime settings declarations from the matching integration header and build the full Windows Release target; run `tools/test-local.cmd` (101 Python tests, 3 known skips, plus its C++/WARP checks).
- [ ] Refresh candidate handoff/spec evidence, obtain independent review and exact-head CI for the replacement PR.
- [ ] Keep the user's dirty graphics worktree separate while reviewing/integrating its unique implementation.
- [ ] Audit every remaining local and remote branch for unique commits, open PR dependencies and worktree ownership; preserve any work before deletion.
- [ ] Synchronize `tests` to each accepted `development` head; only promote to `main` after the reviewed release gate.

- [x] Inventory all original branches and compare ancestry/changed paths.
- [x] Preserve exact main and development recovery refs.
- [x] Create a two-parent integration candidate without rewriting either branch.
- [x] Restore full F1 interface and native-only Stage Select; block misleading Quick Save activation.
- [x] Reconcile English homepage and language guides with actual experimental status.
- [x] Add existing Stage Select test to source-only CI and keep Release assertions active; extend development CI coverage.
- [x] Execute targeted Clang/GCC tests and compare relevant source blob hashes; record snapshot Python test limits.
- [x] Obtain successful five-workflow PR CI on snapshot 5704e45, including Linux/Windows standalone regression, public hygiene and packaging.
- [x] Revalidate current head after follow-up documentation/CI changes; inspect CodeQL and dependency findings. All 6 workflows passed on `8f62905` (#35 upload-artifact v7.0.2, #36 setup-python v7.1.0, #37 CodeQL v4.39.5 aligned).
- [ ] Build full Windows recomp with original SDK and user's legal game copy; confirm hook registration, F1 pages, input, graphics, normal saves and native transition with disposable saves.
- [ ] Review Quick Save prototype and graphics pipeline only for consolidation/defects; no new feature work.
- [x] Complete exact changed-path blob comparisons for all legacy refs (99 records).
- [ ] Complete semantic/provenance review of differing files and absent publish/public-safe work. Archive or delete only proven redundant branches after review.
- [x] Merge reviewed integration into development preserving both histories. Re-run checks on resulting head — `main` commit `1fffaae` merges development + CI deps + 3 local main commits.
- [ ] Promote development to main only with release evidence, independent review where required, and confirmed distribution rights; preserve both permanent branches.

No force push, branch deletion or release publication in this candidate. The scope is stabilization, not expansion.

### CI and integration follow-up

- [x] Inspect initial PR Actions: four workflows passed; CodeQL failed on a version mismatch.
- [x] Align both CodeQL actions on the verified v4.39.5 SHA and group Dependabot updates.
- [x] Remove the unsupported graphics SDK callback and quarantine unlinked replacement-menu and experimental renderer sources from the host build.
- [x] Remove Quick Save prototype self-test and unlinked standalone test from active test paths; remove presentation-thread prototype tracking.
- [x] Compare exact blobs for four legacy automation branches (eight changed-path comparisons).
- [x] Re-run candidate CI on 5704e45: 5/5 workflows passed; both CodeQL languages uploaded results.
- [x] Restore previously present /tools Dependabot scope and development advanced-quality push coverage.
- [x] Document local Windows acceptance procedure and repository protection findings.
- [x] Verify current-head CI — all 6 workflows passed on `8f62905` (CodeQL, regression build, package integrity/SBOM, zizmor, Python helpers, advanced quality).
- [ ] Inspect alert inventory, apply branch protections through repository administration, and collect local native build/gameplay evidence.

### Stable release preparation and security review

- [x] Verify five successful workflows on snapshot 4459ac3.
- [x] Inspect PR security review; address alert #8 with seven-day version-update cooldown for all Dependabot scopes.
- [x] Register release v1.0.0 plan in separate PR #30.
- [ ] Confirm the cooldown finding clears on the new head; review full alert inventory through authorized GitHub Security access.
- [ ] Rerun exact-head CI and native acceptance gates before any merge. Do not treat green workflow conclusions as zero alerts.

### Distribution and documentation follow-up

- [x] Confirm five successful workflows on 8366a20 and resolved cooldown review thread.
- [x] Correct offline kit document/legal-notice inventory and add synthetic full-kit regression.
- [x] Reconcile documentation language tests with split homepage and English engineering docs; fix manifest links and run doc checks in CI.
- [ ] Verify latest exact-head checks and any new findings; test actual Windows public kit and verify redistribution rights.


## 2026-12-07 — Current repository checkpoint

- [x] Verify main `d2c222c36603fbb7cc6220a66a329705ca395b8a` contains development `9fb22b0a4ed7ad3da95bcedce0f4c69f6c458571` (27 additional commits); PRs #29/#33/#34 are reachable from main.
- [x] Confirm five successful workflows on the exact public baseline; this is not a clean security inventory or native acceptance.
- [x] Document the [minimal branch lifecycle and recovery inventory](../BRANCHES.md).
- [ ] Review synchronization candidate into development with inherited runtime changes and all applicable gates.
- [ ] Review legacy branch content/provenance before owner-approved cleanup; preserve recovery refs.
- [ ] Correct launcher metadata and executable mismatch with actual release assets (#22).
- [ ] Restore reviewed maintainer policy, independent approvals and security inventory; validate native build, campaign and saves.


- [x] Prepare Chad Branch Governance v1.0 on existing PR #38; no duplicate PR.
- [ ] Complete owner-reviewed legacy equivalence, cleanup and administrative protection verification.


- [x] Vendor the read-only CHAD governance validator and contract tests.
- [ ] Verify exact new-head CI and independent review.

## 2026-12-21 — Branch synchronization and main promotion gate

- [x] Merge reviewed PR #45 into `development`; exact-head CI passed.
- [x] Merge PR #46 into `tests`; verify `development` and `tests` tree hashes are identical.
- [x] Advance local `development` and `tests` refs to their GitHub heads.
- [x] Remove five remote refs whose patches were already represented in the permanent histories and had no open PR/worktree: `ci/finalize-supply-chain-20261124`, `ci/windows-source-homologation-20261124`, `dependabot/github_actions/actions/upload-artifact-7.0.2`, `docs/ccod-readme-showcase`, `docs/feature-assurance`.
- [x] Close the unsafe main-promotion PR #47 before merge after identifying committed conflict markers and Quick Save/Load scope limitations.
- [ ] Reconcile main-only renderer/menu/runtime history with development; do not choose full-file sides without preserving required behavior.
- [ ] Remove every committed conflict marker from the candidate and build the actual Windows Release executable from that exact candidate.
- [ ] Decide and implement a real native gameplay save-state mechanism before exposing save/load hotkeys; current settings serialization is not a game state.
- [ ] Audit remaining unique remote branches and preserve useful commits before deleting branch refs.
- [ ] Publish a reviewed PR to `main`, rerun exact-head checks and then sync `tests` through a PR.
- [ ] Keep in-game shadow/HUD acceptance and sustained 60 FPS as owner-run release gates.

**Checkpoint refs:** `main` `524e352`; `development` `fe54134`; `tests` `e1be361`. `development` and `tests` share tree `51e6d98`. Open PR count after closing #47: zero.

## 2026-12-21 — Main reconciliation candidate

- [x] Prepare an isolated merge candidate from main and the reviewed development snapshot.
- [x] Replace committed conflict markers in the runtime/menu files with the tested development implementations.
- [x] Resolve stale menu-string/search entries that caused 18 unused-key failures in the first candidate run.
- [x] Build Windows Release with the project's SDK and run `tools/test-local.cmd`: 101 Python tests passed, 3 skipped, and the C++/D3D12 WARP suite passed.
- [ ] Review candidate diff and exact-head GitHub checks.
- [ ] Merge the reviewed candidate into main and sync tests through a PR.
- [ ] Audit and integrate the remaining unique security/CI/graphics/integration branch content before deleting those branch refs.
- [ ] Keep game launch, visual shadow/HUD review, native save state and sustained 60 FPS as explicit acceptance gates.

## 2026-12-21 — Reconciliation merged

- [x] Merge PR #50 into main after exact-head CI and independent code review.
- [x] Build the reconciled snapshot locally and run the project's existing local verification script.
- [ ] Merge PR #51 into development, then sync tests through PR and verify all three tree hashes.
- [ ] Audit the remaining unique remote branch history before deleting extra branch refs.
- [ ] Run owner in-game checks for shadow, HUD, save state, and sustained 60 FPS.

## 2026-12-21 — Permanent branch synchronization

- [x] Merge #50 into main after review and CI.
- [x] Merge #51 into development and #52 into tests.
- [x] Verify that development and tests share the same tree.
- [ ] Synchronize the latest handoff/roadmap into main and verify all three permanent branch tree hashes match.
- [ ] Review the eight preserved remote branches with unique commits. Integrate or archive each only after content review.
- [ ] Preserve final in-game acceptance gates for shadow/HUD, native save state and sustained 60 FPS.

## 2026-12-21 — Three permanent branches

- [x] Synchronize `main`, `development`, and `tests` through reviewed PRs and verify a common tree.
- [x] Reduce GitHub branch refs to `main`, `development`, and `tests`.
- [x] Preserve former graphics/integration/public-safe branch tips as archive tags and delete their branch names.
- [x] Remove five superseded historical CI/legal branch refs after confirming current workflow, license and test versions cover their changes.
- [ ] Review the archive tags and port useful unique behavior into development through bounded PRs. The old complete integration tag retains 43 patch-unique commits and is the first candidate for a scoped inventory.
- [ ] Sync each accepted development PR to tests and main through reviewed PRs, then verify all three trees.
- [ ] Keep native save-state support, advanced graphics runtime, in-game shadow/HUD checks and sustained 60 FPS as release gates.
