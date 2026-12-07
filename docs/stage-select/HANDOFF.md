# Native Stage Select — Handoff

Date: 2026-12-01. Experimental QA feature; do not merge or release before Windows build and gameplay validation.

## Changes

- Native teleporter destination catalog, guarded one-shot request and game-thread dispatch through the original transition functions.
- F1 Gameplay > Saves and session; English localization, menu search, unit tests and local test runner integration.
- See [technical notes](../STAGE-SELECT.md) for static evidence and exact addresses.

## Verification

- Patch contexts matched remote base `b79768a1168b86977d65486dd756b5b36b1634fd`.
- On the supplied source snapshot (line endings normalized): `git apply --check` and application succeeded; `clang++` and `g++` C++20 rule tests passed with `-Wall -Wextra -Werror`; `python -m unittest discover -s tools -p 'test_menu*.py'` passed all five tests.
- The remote tree itself has not been built. Windows SDK compilation, hook registration, image compatibility, native transition behavior and save isolation require local verification. Source-only tests do not certify gameplay.

## Next session

Use a separate play folder and disposable save. Run `tools\\test-local.cmd`, compile with the existing SDK, ensure generated code is regenerated/relinked for the hook, and follow the [roadmap](ROADMAP.md). Do not start the game automatically. Never upload generated game code, assets, personal saves or private local notes.

## Consolidation candidate (2026-12-01)

The previous full F1 interface and native-only rule set are restored. The shared request/status storage remains in `stage_select.cpp` from main. The extended hard-coded destination catalog is excluded because room and spawn validity were not established. See [consolidation handoff](../consolidation/HANDOFF.md). Prior tests are historical; full runtime verification remains a gate.
