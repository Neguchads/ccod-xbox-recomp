# Consolidation roadmap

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
