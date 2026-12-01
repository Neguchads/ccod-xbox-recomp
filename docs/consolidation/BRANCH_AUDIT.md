# Branch consolidation audit

Date: 2026-12-01. Comparison target: archived main `77312ca303c287577ad197c3c9023555092cfdff`; development `0f4ec4e42d077412f8147f994b1bc21f1d268804`. Ahead/behind counts measure ancestry, not unique content after squash merges. No branch is deleted on the basis of those counts.

| Original branch | Ahead / behind main | Decision |
| --- | ---: | --- |
| main | 0 / 0 | Preserve release branch; archive exact head before integration. |
| development | 2 / 18 | Preserve both parents in the integration merge commit; keep English landing page. |
| docs/ccod-readme-showcase | 2 / 18 | Landing page already integrated through PR #28 on development; retain branch until file equivalence and PR history review. |
| feat/autoverify-final-release | 0 / 32 | No exclusive commits; candidate for deletion after checking external references; retained now. |
| docs/feature-assurance | 1 / 28 | Template and feature-audit changes overlap existing main documents; retain pending exact file-equivalence review. |
| feat/graphics-pipeline | 4 / 3 | Graphics and menu files overlap main; no blind merge of older branch. Preserve incomplete renderer work; review actual runtime calls and shader implementation. |
| publish/public-safe | 2 / 27 | Contains graphics cache, texture helpers, CI and provenance/license changes; retain pending file-level and upstream-license audit. |
| automation/security-ci-licenses-20261123 | 4 / 43 | Main already contains license and scope, Dependabot and workflow-security files; exact equivalence not established. |
| chore/ci-dependabot-20261120 | 2 / 44 | Main already has Dependabot and Python helper CI; retain until exact equivalence is confirmed. |
| ci/advanced-quality-callers-20261124 | 5 / 40 | Main calls a pinned reusable workflow. Do not restore old local callers blindly. |
| ci/finalize-supply-chain-20261124 | 1 / 39 | Main has source-only SBOM and attestation workflow; compare exact differences before cleanup. |
| ci/stage1-codeql-regression-cache-20261124 | 3 / 42 | Main has CodeQL and regression CI; candidate extends development coverage and fixes assertion configuration. |
| ci/stage2-e2e-release-provenance-20261124 | 3 / 41 | Main has manual/default-branch evidence workflow and CI automation docs; preserve release boundary. |
| ci/windows-source-homologation-20261124 | 1 / 38 | Main already has Windows source-only regression job; retain until exact equivalence. |

The branch listing returned 14 original names; the continuation returned no additional entries in the preceding inventory. The open-PR query returned no results before consolidation. This is an ancestry and changed-path audit with targeted source inspection, not a claim of full semantic equivalence for all legacy branches.

## Security and distribution

- Preserve existing license and LICENSE_SCOPE without extending rights to game-derived content.
- Main CodeQL originally targeted only main; candidate targets development as well. Existing Python, regression and workflow-security push triggers now cover development. Existing workflows use pinned action SHAs in the inspected sections. No external action trust or dependency audit is implied.
- Preserve supply-chain evidence attestation as a manual/default-branch operation; no release publication or asset upload added.
- Public hygiene test forbids top-level assets, generated code, local private configuration and machine paths. New documentation artwork is under docs/assets; no private/generated artifacts added by this candidate.
- CodeQL, zizmor, dependency scan, full source-hygiene check and Windows build still need successful results on the candidate; no security certification.
