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

## Complete changed-path blob inventory — 2026-12-01

Compared each legacy branch's changed paths relative to the archived main merge base against integration snapshot `5704e4551d10c8c258dafe7c97e3f4ba22c92ee6`, using untruncated recursive Git trees and exact blob SHA/mode equality. Counts are per branch/path, not unique files. The 14 original branches plus three recovery/integration refs account for all 17 currently listed refs.

| Legacy branch | Paths | Identical | Different | Absent in candidate |
| --- | ---: | ---: | ---: | ---: |
| automation/security-ci-licenses-20261123 | 4 | 2 | 2 | 0 |
| chore/ci-dependabot-20261120 | 2 | 0 | 2 | 0 |
| ci/advanced-quality-callers-20261124 | 3 | 2 | 1 | 0 |
| ci/finalize-supply-chain-20261124 | 1 | 0 | 1 | 0 |
| ci/stage1-codeql-regression-cache-20261124 | 3 | 0 | 3 | 0 |
| ci/stage2-e2e-release-provenance-20261124 | 3 | 1 | 2 | 0 |
| ci/windows-source-homologation-20261124 | 1 | 0 | 1 | 0 |
| docs/ccod-readme-showcase | 20 | 11 | 9 | 0 |
| docs/feature-assurance | 7 | 1 | 6 | 0 |
| feat/autoverify-final-release | 0 | 0 | 0 | 0 |
| feat/graphics-pipeline | 27 | 24 | 3 | 0 |
| publish/public-safe | 28 | 1 | 18 | 9 |
| Total | 99 | 42 | 48 | 9 |

### Decisions

- CI: the old regression and CodeQL workflows target publish/public-safe and use older action pins; retain newer reviewed configuration. The old supply-chain workflow also targets publish/public-safe. Preserve main-only attestation. Restore the previously existing /tools Dependabot pip scope in addition to / (both requirements.txt and tools/requirements-audio.txt exist); extend advanced-quality push coverage to development. Benchmark and fuzz scripts are identical. No legacy workflow wholesale merge.
- Graphics pipeline: all 24 prototype-related paths apart from README, dev_menu.cpp and dev_runtime.cpp match the candidate exactly. The latter three differ intentionally due to stabilization. Keep prototype source quarantined, not a released capability.
- Homepage: nine differing paths are expected to include consolidation edits; original graphics and original stage rules/hooks remain preserved. Feature-assurance templates and audit still differ; no loss inferred from differing hashes alone. Retain for semantic review.
- AutoVerify: no changed paths and no exclusive commits relative to archived main. Cleanup candidate, but retain refs until external references are reviewed.
- publish/public-safe: nine paths absent, listed below. Preserve original branch, do not transplant old renderer or entire branch. Other differences span CI, licensing, docs, texture helpers and runtime. Review as a discrete existing-work recovery only after provenance and native regression evidence. No feature expansion.

### Absent paths on publish/public-safe

- `.harness/orgs/default/projects/default_project/pipelines/pipeline_Neguchads_ccod_xbox_recomp_build_879a.yaml` (older Python-only external CI; current Actions cover syntax).
- `LICENSES/graphics-cache-MIT.txt`
- `docs/GRAPHICS-UPSTREAM.md`
- `src/common/shader_disk_cache.h`
- `src/common/texture_pack_mips.h`
- `src/common/texture_pack_png.h`
- `tools/test_shader_disk_cache.cpp`
- `tools/test_texture_pack_mips.cpp`
- `tools/test_texture_pack_png.cpp`

The donor [README at the pinned revision](https://github.com/jmafort/CastlevaniaCOD-PC/blob/00408f145232c2593fef47499979adac5024ba98/README.md) confirms GPLv2 for the port and MIT for sdk-patches (TGP482). The legacy graphics provenance note and shader-cache header claim derivation from the MIT SDK patch; this does not certify file-by-file origin or license compliance. Retain copyright notices if recovered. PNG/mipmap and shader cache implementation require independent native regression evidence; do not claim them restored. No new code from these absent paths is merged.

### Repository controls

GitHub branch list reported protected=false for main and development; repository rulesets returned an empty list. This does not exclude external controls. No administration endpoint to set protections is available in this connection. Require the maintainer to configure protected main/development, PR checks, no force-push/deletion, and a reviewed merge-commit route before default-branch promotion. Keep all recovery refs.
