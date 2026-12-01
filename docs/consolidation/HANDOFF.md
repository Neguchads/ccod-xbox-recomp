# Consolidation handoff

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
