# Consolidation handoff

Date: 2026-12-07. Status: public source contains development; reverse synchronization and release acceptance pending.

## Latest verified checkpoint — 2026-12-07

Main `d2c222c36603fbb7cc6220a66a329705ca395b8a` contains development `9fb22b0a4ed7ad3da95bcedce0f4c69f6c458571` and is 27 commits ahead. Five exact-public-head workflows were successful: [Python](https://github.com/Neguchads/ccod-xbox-recomp/actions/runs/47926669716), [zizmor](https://github.com/Neguchads/ccod-xbox-recomp/actions/runs/47926669410), [advanced quality](https://github.com/Neguchads/ccod-xbox-recomp/actions/runs/47926670617), [regression](https://github.com/Neguchads/ccod-xbox-recomp/actions/runs/47926670668), [CodeQL](https://github.com/Neguchads/ccod-xbox-recomp/actions/runs/47926669706). These results do not certify native gameplay or alert clearance. The homepage refresh is based on that public revision, adds documentation only relative to it, and must be reviewed against development because inherited runtime changes are included. Preserve both permanent branches and recovery refs; no direct permanent ref updates. See [branch lifecycle](../BRANCHES.md).

## 2026-12-07 — Synchronization complete

All three open Dependabot PRs were merged into `origin/main` in the recommended order #37 → #36 → #35, then development was synchronized into a test branch (`ci-merge-prs-35-36-37`), and finally everything was merged into `main` (commit `1fffaae`).

- **#37** CodeQL `init` pinned to verified upstream `915412ff23e8b7659517e607487dbeae018f2934` (v4.39.5), aligning init/analyze and fixing the version divergence that broke CodeQL scanning.
- **#36** `actions/setup-python` bumped v5.6.0 → v7.1.0 (Python 3.12 retained).
- **#35** `actions/upload-artifact` bumped v4.6.2 → v7.0.2 for the evidence workflow (`supply-chain.yml`).
- **development → ci-merge-prs-35-36-37 → main**: 14 conflicts resolved across 14 files (codeql.yml, README.md, docs/stage-select/*, src/common/stage_select.{h,cpp}, src/game/hooks.cpp, tools/ci/CMakeLists.txt, tools/test-local.cmd, tools/test_stage_select.cpp, etc.).
- Resolution kept native-only scope for Stage Select (extended destinations excluded — not yet validated per consolidation HANDOFF).
- Quick Save prototype test excluded from `test-local.cmd` (unsafe self-test with loaded image).
- Standalone CI gains `stage_select` test with `-UNDEBUG` assertions.
- All 6 GitHub Actions workflows passed on commit `8f62905` (CodeQL, regression build, package integrity/SBOM, zizmor, Python helpers, advanced quality).
- `recomplauncher.json` kept from main (complete release manifest with SHA-256, optional packs, launch and build info).
- No unresolved merge conflicts; working tree clean; `main` is 42 commits ahead of `origin/publish/public-safe`.

## Recovery and ancestry

- main before integration: `77312ca303c287577ad197c3c9023555092cfdff` — archive/pre-consolidation-main-20261201.
- development before integration: `0f4ec4e42d077412f8147f994b1bc21f1d268804` — archive/pre-consolidation-development-20261201.
- Integration: integration/consolidate-20261201. Merge commit uses development as first parent and main as second parent; no rebase or force push. The tree starts with main and selectively retains the development homepage and safer QA scope.
- See [branch audit](BRANCH_AUDIT.md) and [roadmap](ROADMAP.md).

## Conflict resolution and concrete defects

1. Restore the complete pre-redesign development F1 menu because main replaced multiple pages, including Saves and session and character selection, with stubs. Keep main's new menu and rendering source files in the tree/history for subsequent review, without advertising them as functional. No new renderer capabilities added.
2. Keep the main shared request/status implementation in stage_select.cpp, use a compatible extern header, restore the native-only stage rules, test and native consumer section from development, and preserve other main hooks. Main's extended list was not validated against actual room/spawn data; its array contained default-filled entries and its test both accepted extended index 11 and rejected packed value 12. Do not accept fabricated destinations.
3. Quick Save currently serializes settings, not native campaign state. Remove F5/F12 activation, force auto-save off when reading/writing settings, disable automatic save/load entrypoints, and correct ReadStageRoom to check two bytes before reading the byte-sized stage and room. Do not remove existing files or claim that game saves are restored.
4. Keep main's rendering/PC prompt changes and all other source as review candidates; DXR contains a placeholder instead of demonstrated DispatchRays, and the old menu Apply button only set a local status flag. Do not describe these as production capabilities.
5. Add the existing Stage Select rule test to source-only CI and undefine NDEBUG for standalone Release tests, so assert-based tests are not silently disabled. Extend CI and CodeQL branch coverage without changing release publication.
6. Preserve new English landing page, separate PT-BR guide, original vector artwork and evidence dashboard. Correct experimental feature descriptions; no fake progress or screenshot.

## Evidence

On the supplied local source snapshot with the earlier native-only patch applied: Clang and GCC C++20 with -Wall -Wextra -Werror -DNDEBUG -UNDEBUG passed Stage Select, damage rules and capture path (six executions). Five Python menu tests passed on the supplied snapshot. Git blob checks after LF normalization matched main's area_names.h, damage and capture tests and respective headers; native-only stage rules and test matched development. These exact source-level checks do not establish integration build or gameplay correctness. The Python snapshot was not proven equivalent to the candidate. The sandbox cannot resolve github.com for a full clone and has no Windows SDK or legal local game assets for a complete runtime build. Gitleaks was not installed. No full candidate CI result was available before opening the PR.

## Merge boundary

Do not promote to main or release. Do not merge this integration into development until candidate CI and technical review pass, including local Windows linkage (new menu/runtime source interactions), stage transition and save isolation. Keep old branches until semantic equivalence/ownership is verified. No game data, generated code, proprietary binary, save or private local note was added.

## CI follow-up — 2026-12-01

For integration commit `0cd34004f0ad2c4620643a3b7d1aa85e6596ce14`, GitHub Actions completed Python helpers (#73), advanced quality (#61), workflow security/zizmor (#49), and source-only regression (#65, both Linux and Windows including public hygiene and packaging) successfully. CodeQL (#61) failed for both languages at Analyze source because init used v4.39.4 and analyze used v4.39.5. Both actions are now pinned to the same verified upstream v4.39.5 commit `915412ff23e8b7659517e607487dbeae018f2934`; Dependabot groups CodeQL action updates. The previous results apply only to the previous commit. New CI must run.

The pinned XboxXBERecomp SDK's `runtime/app/app.h` does not declare `app::g_render_frame_hook`. Remove the incompatible automatic pipeline registration and unused output accessor, and exclude the unfinished renderer and replacement menu translation units from the host build while preserving their sources and history. The original renderer and full F1 menu remain the integration path. Quick Save's runtime self-test assumed no guest image and empty live slots but ran with a loaded image, potentially writing files; remove the unsafe self-test and unlinked standalone executable from the local runner. Remove per-frame prototype tracking/auto-save call. Do not claim Quick Save support or a fully built executable. The isolated settings prototype remains in source, not a campaign save.

Exact blob comparisons against archived main: automation/security-ci-licenses has identical Dependabot, LICENSE and LICENSE_SCOPE blobs, but workflow-security differs. The old chore/CI Dependabot and CI files, supply-chain branch workflow, and Windows regression branch workflow differ from main. Retain these branches for semantic review; no deletions. Full Windows build, runtime testing and new checks are still required.

## Verified Actions and legacy inventory follow-up

All five workflows completed successfully on reviewed snapshot `5704e4551d10c8c258dafe7c97e3f4ba22c92ee6`: [Python helpers](https://github.com/Neguchads/ccod-xbox-recomp/actions/runs/46771077444), [zizmor](https://github.com/Neguchads/ccod-xbox-recomp/actions/runs/46771077469), [advanced quality](https://github.com/Neguchads/ccod-xbox-recomp/actions/runs/46771078106), [regression](https://github.com/Neguchads/ccod-xbox-recomp/actions/runs/46771077449) and [CodeQL](https://github.com/Neguchads/ccod-xbox-recomp/actions/runs/46771077663). Linux and Windows standalone regressions, public hygiene and packaging passed. Python and C++ CodeQL jobs uploaded SARIF results successfully. Job logs do not establish an empty alert inventory; review Security > Code scanning alerts and dependency alerts separately. The advanced-quality workflow ran Python quality; docs/node jobs were skipped. These results are tied to the snapshot above, not the subsequent documentation/CI commit.

Complete exact changed-path comparison of all legacy refs is recorded in BRANCH_AUDIT.md (99 branch/path records: 42 identical, 48 different, nine absent). Do not delete any branch or treat differing hashes as proof of missing functionality. Verified donor license boundary from the exact upstream README revision. Restore /tools Dependabot coverage and advanced-quality pushes to development; no release behavior changed.

## Local Windows approval procedure

See [NATIVE_VALIDATION.md](NATIVE_VALIDATION.md). Only the owner runs the legal local game. Do not automatically launch or overwrite existing saves. Full runtime build, hook binding, save isolation, gameplay and independent release review are outstanding. The PR is mergeable mechanically, but remains Draft and unapproved by policy. No successful full native build is claimed. Main and development remain unchanged.

## Security review follow-up

Reviewed integration snapshot `4459ac3f79f4b7859f21c2263b59f3367f1f8783`: [zizmor](https://github.com/Neguchads/ccod-xbox-recomp/actions/runs/46772215209), [CodeQL](https://github.com/Neguchads/ccod-xbox-recomp/actions/runs/46772215170), [advanced quality](https://github.com/Neguchads/ccod-xbox-recomp/actions/runs/46772215896), [Python helpers](https://github.com/Neguchads/ccod-xbox-recomp/actions/runs/46772215354), and [Linux/Windows standalone regression](https://github.com/Neguchads/ccod-xbox-recomp/actions/runs/46772215411) all completed successfully. However, the PR security review contains unresolved [zizmor alert #8](https://github.com/Neguchads/ccod-xbox-recomp/security/code-scanning/8) for insufficient Dependabot cooldown. Set `cooldown.default-days: 7` for all three update scopes (root pip, tools pip and GitHub Actions) without modifying existing pins or groups. GitHub documents that cooldown applies to version updates, not security updates: https://docs.github.com/en/code-security/reference/supply-chain-security/dependabot-options-reference#cooldown. Recheck the alert and new exact-head CI before resolution. The connector rejected direct Code Scanning and Dependabot alert inventory requests; full alert review still requires access through the repository Security tab. No review was dismissed or marked resolved.

Stable release planning is now tracked independently in [PR #30](https://github.com/Neguchads/ccod-xbox-recomp/pull/30), targeting development. It contains the seven-gate roadmap, 26 native QA cases and handoff in English. Do not merge PR #29 without full native validation; no feature expansion.

## Distribution and documentation follow-up

All five workflows passed on `8366a2062ca339da5bd0b55c6e195d6ee1008a75`; the Dependabot cooldown review thread is resolved in GitHub. Full repository alert inventory remains inaccessible through this connection. PR #30 documentation-only checks also passed (four executed workflows), but independent review remains pending. No merge or release.

Issue #22: the existing release kit carried the GitHub homepage without its linked artwork, language guides and other repository documents, and did not explicitly include LICENSE or LICENSE_SCOPE.md. Keep the generated bilingual offline README.txt and existing player/mod/localization guides, include both root legal notices, and link source-build instructions to the online repository. Do not package the GitHub-only homepage or relax proprietary-file exclusions. Add a synthetic complete-kit regression (mocked VC runtime and SDK notices, no actual game data), checking notices, allowed contents, CRC and digest. The old local documentation test required every Markdown file to use the same bilingual layout and prohibited separate PT-BR files; reconcile it with the agreed homepage/language split while retaining link validation and bilingual checks for existing guides. Correct both relative launcher-manifest links in the feature audit and include doc-link tests in source-only CI. New commit results pending; no actual Windows release archive generated. Final launcher metadata remains blocked on verified release bytes.


## Chad Branch Governance v1.0 adoption

Owner requested portfolio-wide adoption. Extend existing docs/home PR #38. Policy/configuration are advisory until reviewed integration and owner-managed protection/cleanup. Prior candidate `16f492ab5a97234ff0a4d23ac17af371c3db3587`; new-head checks and reviews required. Rollback by reviewed revert, not ref rewriting.


## Read-only validator adoption

Source: CHAD `06bcd5f3694ee05420798760f80ec03824482c86`; previous candidate `eb3509efcedb31a0f021ad921013b8dda386cc34`. Added seven tests to existing CI; no new workflow, permissions, ref cleanup or runtime change. Exact new-head CI pending; rollback by reviewed revert.


## Consumer fixture compatibility

The common validator is unchanged. Adapt unit-test fixtures to the local publication branch, permitted prefixes and already configured state-ref exceptions. CCOD/CDOS CI identified reference-specific fixture assumptions; CAOS has the documented master exception. Keep all seven assertions and existing checks. New-head CI pending.
