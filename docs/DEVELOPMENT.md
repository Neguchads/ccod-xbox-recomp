# Repository layout and development configuration

## Where changes belong

| Path | Responsibility |
| --- | --- |
| `src/common/` | Host runtime, menu, input, settings, graphics, audio and diagnostics. |
| `src/game/` | Xbox game hooks and adapters. |
| `tools/` and `tools/ci/` | Build, packaging and verification tools, and standalone tests without game assets. |
| `docs/specs/` | Spec template and specs that belong in repository history. Link smaller specs from issues or pull requests. |
| `docs/consolidation/` | Active worktree and branch roles, roadmap, handoff and native validation. |
| `docs/FEATURE_STATUS.md` | Evidence and limitations by feature. |
| `.github/` | Shared issue and PR templates, dependency maintenance, CI and release checks. |
| `LICENSES/` | Notices for source or dependencies the project incorporates. [License scope](../LICENSE_SCOPE.md) |

The renderer for the Windows candidate is `src/common/d3d12_diagnostics.cpp` with `d3d12_runtime.inc`. Confirm the entry point in CMake or the build graph before porting code from the SDK or a fork. Menu changes start at `src/common/dev_menu.cpp` and must account for layout, search, English translations and defaults where relevant.

## Canonical configuration

- [CMake presets](../CMakePresets.json) set Ninja, Clang, the architecture flags, build type and output path. [CMakeLists.txt](../CMakeLists.txt) sets C++20, CMake 3.25+ and the fallback SDK commit. For the current candidate the reviewed XboxXBERecomp commit is `e0de3e44d10443c1c9aad512f36baf133cdd4a60`. Check any explicit `XBE_SDK_DIR` against that revision for release validation.
- [Windows build entry point](../build.bat) configures, generates symbols and builds. Set `CI=1` before invoking it to build without prompting to play. The [native validation procedure](consolidation/NATIVE_VALIDATION.md) covers independent builds and gameplay. Check required game signatures in the locally generated `config/game.toml` before treating a build as equivalent to the candidate.
- The [regression workflow](../.github/workflows/regression.yml) is the CI source of truth for the Windows/Linux source-only checks. It uses Python 3.12 for packaging, hygiene and documentation. The complete Windows game build and owner-operated gameplay checks use the local runtime and a disposable QA folder.
- Read the current [handoff](consolidation/HANDOFF.md) for branch and PR roles. Sync with an ordinary push or fast-forward after checking the branch and its remote. Review source against the exact head SHA and compare the EXE/DLL build receipt separately.

## Local state

`assets/`, `generated/`, `config/game.toml`, `out/`, `.local/`, `logs/` and `hdd/` contain game input, build output or machine-specific state. Keep them in their designated local folders. Workspace maps, launchers with absolute paths, `CMakeUserPresets.json` and `compile_commands.json` belong to the individual machine. Record portable steps here and report evidence rather than copying private data into Git.

[Agent instructions](../AGENTS.md) · [Contribution workflow](../CONTRIBUTING.md) · [Spec template](specs/TEMPLATE.md)
