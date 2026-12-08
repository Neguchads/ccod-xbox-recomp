# Branch lifecycle

## Target model

Only `main` (public) and `development` (reviewed integration) are permanent. Use short-lived `fix/<topic>`, `docs/<topic>`, `ci/<topic>` or, only for necessary consolidation, `integration/<topic>`. Before stable v1.0.0 no new feature scope. Prefer lowercase English kebab-case and short descriptive names such as `docs/home`, `fix/launcher`, `fix/water`, `ci/checks`, `integration/sync`. One branch per active PR; reuse an existing scoped PR instead of duplicating it. Avoid dates, agent names and version suffixes unless required for recovery. Dependabot branches are managed separately. Aim for two permanent branches plus no more than three active human task branches, excluding recovery refs and bot branches; do not delete work merely to satisfy the target.

## Lifecycle and safeguards

1. Fetch remote refs and check exact main/development ancestry. Start from reviewed development; a public-baseline synchronization PR may be used when development is an ancestor of main.
2. Open a scoped PR into development, preserve required reviews, exact-head CI, security/provenance and applicable native acceptance. Never push directly to either permanent branch; main promotion is a separate human decision.
3. After a reviewed merge, confirm the remote branch tip has not changed, all its work is preserved, no open/stacked PR depends on it, and no recovery or ownership requirement remains. Squash/cherry-pick histories require semantic and license review, not commit-count assumptions.
4. Only the repository owner may approve and perform remote branch deletion or archive conversion. Keep recovery refs until owner-approved immutable recovery exists. The scheduled maintainer must not delete refs, force-push, change protections or publish releases/tags.
5. Review stale branches at least weekly; document exact heads, disposition and any retained work. Prefer automatic deletion of merged short-lived branches only if the owner explicitly configures it after reviewing its effect on recovery and stacked PRs.

## Recovery inventory — 2026-12-07

Public baseline `d2c222c36603fbb7cc6220a66a329705ca395b8a`; development `9fb22b0a4ed7ad3da95bcedce0f4c69f6c458571`. Counts are relative to the public baseline and describe history, not missing features. No refs have been deleted or renamed by this candidate.

| Branch | Exact tip | Ahead / behind | Disposition |
| --- | --- | --- | --- |
| `archive/pre-consolidation-development-20261201` | `0f4ec4e42d077412f8147f994b1bc21f1d268804` | 0 / 32 | Preserve recovery |
| `archive/pre-consolidation-main-20261201` | `77312ca303c287577ad197c3c9023555092cfdff` | 0 / 16 | Preserve recovery |
| `automation/security-ci-licenses-20261123` | `3139cf28e764f9b871c1542a2ffff3173e4d4315` | 4 / 59 | Semantic equivalence and ownership review |
| `chore/ci-dependabot-20261120` | `db2252c123e879f760f172172893253b4831e8a2` | 2 / 60 | Semantic equivalence and ownership review |
| `ci/advanced-quality-callers-20261124` | `f01861f2fa95f0e5d1afd7f0ff5995d3b8dea5e3` | 5 / 56 | Semantic equivalence and ownership review |
| `ci/finalize-supply-chain-20261124` | `97100bcd3f05217536a7aa734b14c64c6eb5299f` | 1 / 55 | Semantic equivalence and ownership review |
| `ci/stage1-codeql-regression-cache-20261124` | `acc7cacfaf1af10a90948b9e66d81f4bb284688d` | 3 / 58 | Semantic equivalence and ownership review |
| `ci/stage2-e2e-release-provenance-20261124` | `041f655656a91d2512461724f13ca162c7f9f6a4` | 3 / 57 | Semantic equivalence and ownership review |
| `ci/windows-source-homologation-20261124` | `094d394faec0cd56d76acd183c3a20bc54a8672d` | 1 / 54 | Semantic equivalence and ownership review |
| `dependabot/github_actions/actions/upload-artifact-7.0.2` | `fea778ac1f64fd70b352983ee265eeb1e47e503a` | 1 / 16 | Semantic equivalence and ownership review |
| `development` | `9fb22b0a4ed7ad3da95bcedce0f4c69f6c458571` | 0 / 27 | Permanent |
| `docs/ccod-readme-showcase` | `737bebfa9ced56591e6c11fa9de45db2a13f4027` | 1 / 33 | Semantic equivalence and ownership review |
| `docs/feature-assurance` | `f2d015deb7ad0fcc2e81607a348732fdfc84f5fa` | 1 / 44 | Semantic equivalence and ownership review |
| `feat/autoverify-final-release` | `2eb00ce048df5208322b64979efce0b15cb68692` | 0 / 48 | Ancestor; owner cleanup candidate after dependency check |
| `feat/graphics-pipeline` | `95dd1c53ad5a67a7651aec02320977b400ef3381` | 4 / 19 | Semantic equivalence and ownership review |
| `integration/complete-ccod` | `665b631db8bd8b460ff6190a239d7dd0e4380069` | 43 / 14 | Priority content/provenance review |
| `main` | `d2c222c36603fbb7cc6220a66a329705ca395b8a` | 0 / 0 | Permanent |
| `publish/public-safe` | `bf12df2722f206a5fdf10bfed55fefb7e3c7c608` | 2 / 43 | Semantic equivalence and ownership review |

## Read-only cleanup audit

Use `git fetch --prune origin`, `git branch -r --merged origin/main`, and `git branch -r --merged origin/development` in a clean authorized clone. For each candidate use `git log --left-right --cherry-pick origin/main...origin/<branch>` and `git diff origin/main origin/<branch>`; compare relevant files and upstream notices, inspect PR dependencies and check remote head again before any owner-approved operation. Preserve the exact tips above. Never infer equivalence from a closed PR or a green workflow alone. The target count is conditional on verified preservation, not a deadline.


## Chad Branch Governance v1.0

Target: two permanent refs and zero to three active human topic refs; seven active refs only as a documented exception. Review inactive topics after seven days. No feature expansion before stable v1.0.0. Preserve archive recovery refs, contributor ownership and bot-managed branches. Legacy names are grandfathered until reviewed; never rename an active PR head merely for naming. Require PR-only main and development, no force pushes/deletion, exact applicable CI, resolved review threads and required independent review; public promotion is human-only. Administrative protections and deletion require owner action; this file does not enable them. Machine-readable policy: `.github/branch-governance.json`. No new automation authority.


## Read-only policy validation

Vendored from CHAD reference commit `06bcd5f3694ee05420798760f80ec03824482c86`. Run `python tools/branch_governance.py .github/branch-governance.json`; optional `--inventory` accepts a JSON list of unique branch names. Existing CI runs the seven contract tests. Reports are advisory and cannot authorize deletion, establish equivalence, or change settings. Keep local policy exceptions and existing stronger gates. Update the vendored revision only through reviewed PRs.
