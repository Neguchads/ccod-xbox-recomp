# Consolidation handoff

## PC save/load text checkpoint — 2026-12-29 19:06 UTC

- Temporary branch `codex/pc-save-dialogs` is based on `development` at `529ec89`. The original graphics worktree at `9b1f4c9` remains separate and preserved.
- `src/common/pc_save_text.h` was already present on development. This slice connects hook `sub_003681B0` for English and PT-BR, shares content-keyed storage with keyboard prompts and preserves native text for unmapped IDs.
- `tools/test_pc_save_text.cpp` asserts the exact 62 mapped IDs, representative save/load wording, `[size]` and `[port]` placeholders, and absence of Xbox, PS2 and memory-card wording. It is registered in CMake and `tools/test-local.cmd`.
- The Windows Release build passed. `tools/test-local.cmd` passed with 101 Python tests, 3 skips and native/D3D12/WARP regressions. CTest `pc_save_text` passed. The build artifacts are in this worktree.
- The game was not launched. Check new-save, load, overwrite, empty/occupied slots and language changes in-game before promoting the UI.
- Gitleaks 8.30.1 was downloaded into ignored `.local/build-tools`, verified against its official checksum, and run against history plus separate `src` and `tools` scans. Those scoped scans passed; generated/local material had four fixture-like matches outside those paths.

## Branch synchronization checkpoint — 2026-12-21

- Required permanent refs: `main`, `development`, `tests`. The policy and CI checks now require all three.
- PRs #40, #41 and #42 are merged. PR #43 replaced #38 and merged at `5beeb84`; PR #44 synced `tests` to the same tree (`78ad40a`) as development. Current refs: main `524e352`, development `5beeb84`, tests `46fca16`.
- PR #39's original base (`integration/complete-ccod`) carried 61 inherited commits and conflicted against development. Its nine unique commits were reviewed and five code/spec commits were cherry-picked onto `fix/render-pr39-on-development`; stale handoff-only commits were omitted. Candidate head is `c8e01f1`.
- The isolated candidate required the matching `dev_runtime.h` declarations from the integration history: the development runtime/menu source already referenced those settings, but its header did not declare them. With that header restored, the full Windows Release target linked, `tools/test-local.cmd` passed (101 Python tests, 3 known skips, plus its C++/WARP cases), Windows source-only CTest passed 11/11, selected Python checks passed 30/30, Python compile checks passed, and `git diff --check` passed. No game was launched.
- PR #39 remains open and its GitHub base was retargeted to development, where it now reports conflicts. Keep its original branch and the isolated candidate until the candidate is independently reviewed and its fresh exact-head CI passes. The local graphics worktree remains untouched.
- There are 20 remote branches, so the exact-three total is not yet reached. Several refs have unique integration, graphics or historical content; audit and preserve each before cleanup.
- First resume: commit the current header/docs verification update, ask independent review of `fix/render-pr39-on-development`, push it as a replacement PR, then synchronize `tests` through a PR after accepted development changes.

Date: 2026-12-01. No feature expansion. Review candidate only.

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

## 2026-12-21 — Synchronization checkpoint

- PR #45 (render/Hector pacing) is merged into `development` at `fe541341f385ce60419a74b7eb5a00d9bbd52558`.
- PR #46 is merged into `tests` at `e1be361d5d6e1b256062e6b1a9a8f09afe8878e5`. The `development` and `tests` tree hashes match (`51e6d98e6d8c5db93b15e0a2875481a59db79f11`); the merge is recorded through the PR workflow.
- Exact-head checks for #45 and #46 passed: source-only, Windows source-only, Python helpers/quality, CodeQL C/C++, and workflow security/zizmor. Docs and Node quality were skipped because the changed paths do not require them. The Release executable built in the isolated PR #45 worktree; gameplay visuals and sustained 60 FPS remain unverified in-game.
- PR #47, a proposed promotion from development to main, was closed before merge. Review found committed conflict markers in `main` (`src/common/d3d12_runtime.inc`, `src/common/dev_menu.cpp`, `src/common/dev_runtime.cpp`) and non-equivalent renderer/menu history. The main branch must be reconciled and validated before promotion.
- Quick Save/Load currently persists menu/configuration settings only. It does not save or restore campaign/RAM state. Keep F5/F12 and automatic gameplay save/load disabled until a native state mechanism is implemented and tested.
- Remote non-permanent branches still contain unique historical work; do not delete them until semantic equivalence or archival is verified: `automation/security-ci-licenses-20261123`, `chore/ci-dependabot-20261120`, `ci/advanced-quality-callers-20261124`, `ci/stage1-codeql-regression-cache-20261124`, `ci/stage2-e2e-release-provenance-20261124`, `feat/graphics-pipeline`, `integration/complete-ccod`, and `publish/public-safe`.
- Local extra worktrees and the dirty graphics-scene/UI worktree contain local build/configuration or uncommitted work. Preserve them while consolidating. The local `development` and `tests` pointers now match their remotes; `main` remains at `524e352` until the source reconciliation is complete.

### Next step

Audit the main-only renderer and menu changes against the current development runtime and the dirty graphics-scene/UI worktree. Resolve the committed conflict-marker code in an isolated worktree, retain only demonstrated behavior, then run the full Windows build and existing automated checks on the exact promotion candidate. Synchronize `tests` through a PR after any development merge. Do not call the release final until the native campaign/save checks and in-game visual/performance acceptance pass.

## 2026-12-21 — Main reconciliation candidate

- A merge candidate is being prepared from `origin/main` `524e352` and `origin/development` `2feb1bc` in an isolated worktree. The user's dirty graphics worktree and QA/build worktrees remain untouched.
- Resolved the committed runtime/menu conflict markers by taking current development versions of `d3d12_runtime.inc`, `dev_menu.cpp`, and `dev_runtime.cpp`. Development's `menu_strings_en.h` and `menu_search_index.h` were also selected after the first combined test run found 18 stale Quick Save/Stage Select entries from main. `tools/test-local.cmd` then passed all 101 Python tests with 3 expected skips and the C++/D3D12 WARP suite.
- Full Windows Release CMake build completed with the local pinned XboxXBERecomp SDK and isolated links to the workspace's user assets/config. `CastlevaniaCOD.exe` and `CastlevaniaCOD.dll` linked. The executable was not launched. Gameplay visuals, native game save state, and sustained 60 FPS remain unverified.
- The candidate has no active conflict-marker lines in the repaired runtime/menu files and `git diff --cached --check` passes.
- Current main still needs this candidate reviewed and merged through PR. Once merged, sync `tests` through PR and verify identical tree hashes. This candidate does not include the user's dirty, untracked advanced graphics implementation.

## 2026-12-21 — Reconciliation merged

- PR #50 merged into `main` at `712e7474b82e35236caabaa17fe1ebac97942db1` after independent code review and passing exact-head checks for CodeQL C/C++, CodeQL Python, Windows source-only C++, source-only tests, Python, and workflow security. Docs and Node checks skipped by path conditions.
- The isolated local Release build linked `CastlevaniaCOD.exe` (SHA-256 `4551F61A72C6B5AD643F033A85E98FBCEF0933D983552D8F2900208FF99B2958`). `tools/test-local.cmd` passed 101 Python tests, with 3 skips, plus the C++/D3D12 WARP suite. The executable was not launched.
- PR #51 is syncing the reconciled main snapshot back into development. After it passes, sync tests with a PR and compare tree hashes. Then all three permanent refs should match.
- The remaining remote branches still hold unique historical patches, including graphics and integration work. They remain until their content is reviewed and either incorporated or safely archived.
- In-game validation of the Hector shadow, scene/HUD separation, real game save state, and sustained 60 FPS remains open.

## 2026-12-21 — Permanent branch synchronization

- PR #50 merged the reviewed reconciliation into `main` at `712e7474b82e35236caabaa17fe1ebac97942db1`.
- PR #51 merged that main snapshot into `development` at `010b6d2a391d957517c63423cdf0b50a81ac993f`.
- PR #52 merged the same development tree into `tests` at `e4fbedc351e6a9b1d12f4aa0ea3f8bc4cb277608`.
- Development and tests currently have identical tree `6f9de7ca51ec121e1061832a5ef3991cb9d4d367`. Main contains the same reconciled runtime and features, with an older handoff/roadmap snapshot. A small documentation synchronization PR will make all three permanent branch trees identical.
- Remote historic branch refs with unintegrated unique commits remain preserved: automation/security licensing, root CI/Dependabot, advanced quality callers, staged CodeQL/regression cache, E2E/supply-chain, graphics pipeline, complete integration, and public-safe packaging.
- Main reconciliation local Release executable remains in the isolated `main-reconcile` worktree. Its SHA-256 is `4551F61A72C6B5AD643F033A85E98FBCEF0933D983552D8F2900208FF99B2958`. The executable was not launched.
- Gameplay acceptance is still outstanding for the Hector shadow, scene/HUD split, native game saves, and sustained 60 FPS.

## 2026-12-21 — Three permanent branches

- PR #55 synchronized the latest handoff/roadmap snapshot into `main`. Immediately after that merge, `main`, `development`, and `tests` had the same tree `49dd0e8ae26fa3be7a254e3aa7c65fa844b9dc9e` and there were no open PRs.
- The remote now has exactly three branch refs: `main`, `development`, and `tests`.
- Three historical refs were preserved as GitHub archive tags before deleting their branch names:
  - `archive/feat-graphics-pipeline-20261221` at `95dd1c53ad5a67a7651aec02320977b400ef3381`.
  - `archive/integration-complete-ccod-20261221` at `665b631db8bd8b460ff6190a239d7dd0e4380069`.
  - `archive/publish-public-safe-20261221` at `bf12df2722f206a5fdf10bfed55fefb7e3c7c608`.
- The tags retain historical code for review. They do not mean every change from these old branches has been integrated into the current baseline. The `integration/complete-ccod` archive has 43 patch-unique commits relative to the prior development snapshot. Review and port useful changes from the archive in small PRs.
- Five additional old CI/legal branch names were deleted after comparison showed their changed files were superseded by the current workflows or identical legal/source files. Those current versions remain in the unified tree.
- The reconciled local Release executable and older PR #45 build remain available in isolated worktrees. No game executable was launched.
- Do not mark the game release complete. The in-game shadow/HUD review, native game save-state support, advanced graphics integration, and sustained 60 FPS remain open.
