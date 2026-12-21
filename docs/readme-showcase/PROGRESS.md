# Development evidence model v2

Reviewed runtime snapshot: [PR #32 commit 665b631](https://github.com/Neguchads/ccod-xbox-recomp/commit/665b631db8bd8b460ff6190a239d7dd0e4380069), 2026-12-05. The portfolio PR is documentation-only; its scores describe that exact separate candidate, not main or development. This replaces the eight-item historical maturity index. The inventory is a bounded, equally weighted checklist, not percent of game code, engineering effort, campaign or stable release. Partial implementations are not credited as complete rows. Automated evidence means a relevant recorded test, not full subsystem coverage; historical and exact-head results are distinguished in notes. Live evidence means a related native observation, not complete acceptance. N/A excludes non-gameplay rows from the live denominator. Optional research is separate; no automatic release approval.

## Current checkpoint — 2026-12-07

Public source `d2c222c36603fbb7cc6220a66a329705ca395b8a` is not runtime snapshot `665b631`. Five successful push workflows were recorded for that public source; no new criterion-level native or automated acceptance is inferred. PR #32 is closed without merge. Keep the following historical numbers and generated assets unchanged until a new criterion-level audit supports replacement. See the [consolidation handoff](../consolidation/HANDOFF.md).

## Aggregate

| Implementation | Automated evidence | Live evidence | Final release gates |
| --- | --- | --- | --- |
| 89.1% (41/46) | 50% (23/46) | 22.2% (8/36) | 0/7 |

| Subsystem | Implementation | Automated evidence | Live evidence |
| --- | --- | --- | --- |
| native | 100% (2/2) | 0% (0/2) | 100% (2/2) |
| graphics | 75% (9/12) | 33.3% (4/12) | 8.3% (1/12) |
| controls | 100% (5/5) | 40% (2/5) | 20% (1/5) |
| camera | 100% (3/3) | 0% (0/3) | 0% (0/3) |
| mods | 100% (3/3) | 66.7% (2/3) | 66.7% (2/3) |
| diagnostics | 100% (5/5) | 80% (4/5) | 33.3% (1/3) |
| gameplay | 100% (8/8) | 75% (6/8) | 12.5% (1/8) |
| distribution | 50% (2/4) | 50% (2/4) | N/A |
| build | 100% (4/4) | 75% (3/4) | N/A |

## Evidence ledger

| ID | Bounded criterion | Code | Test | Live | Source / limitation |
| --- | --- | --- | --- | --- | --- |
| N1 | Native Xbox-to-Windows execution | Yes | Not established | Yes | Guide Windows gameplay; handoff Release EXE/DLL at 1449e9c |
| N2 | Native save and title restart | Yes | Not established | Yes | Guide documents title restart in game; save integrity remains pending |
| G1 | D3D12 and internal resolution / filtering | Yes | Not established | Yes | Guide historical 4K / scaling |
| G2 | Shader disk cache | Yes | Yes | Not established | Active renderer and Windows CTest |
| G3 | PNG, mipmaps and texture lookup | Yes | Yes | Not established | Windows CTest and active paths |
| G4 | Stencil shadow | Yes | Yes | Not established | Handoff WARP/grid tests; placement pending |
| G5 | Sharpening and spatial AA | Yes | Not established | Not established | Active presentation shader, visual QA pending |
| G6 | Supersampling resolve | Yes | Not established | Not established | Active present; source math test exists, latest execution not established |
| G7 | Draw distance / fog | Yes | Yes | Not established | view_distance CTest |
| G8 | Gameplay FOV | Yes | Not established | Not established | Handoff guarded native projection |
| G9 | 4:3/16:9/16:10 scene aspect | Yes | Not established | Not established | Presentation math and active viewport |
| G10 | 16:10 native HUD and menu alignment | Not established | Not established | Not established | HUD code has aspect correction; conflicting handoff entries and pending QA; partial |
| G11 | Scene/HUD separation | Not established | Not established | Not established | Experimental scene copy; full separation and depth not complete |
| G12 | Moving water and clouds | Not established | Not established | Not established | Issue #4; fix not established |
| C1 | Keyboard and mouse remapping / wheel zoom | Yes | Not established | Not established | Guide and current handoff; wheel inversion, cursor changes pending QA |
| C2 | Digital controller and deadzone | Yes | Yes | Not established | dev_rules CTest; full analog profiles not included |
| C3 | PC button prompts | Yes | Yes | Not established | pc_prompts CTest; live UI pending |
| C4 | XAudio2 stereo playback | Yes | Not established | Yes | Guide reports working audio and partial DSP |
| C5 | Volume, mute and focus settings | Yes | Not established | Not established | Guide and menu parity |
| H1 | Native/custom/free camera | Yes | Not established | Not established | Current handoff: orbital mode removed; five modes remain |
| H2 | HUD scaling and visibility | Yes | Not established | Not established | hud.cpp; scope limited |
| H3 | Native minimap / zoom | Yes | Not established | Not established | Guide and handoff; live QA pending |
| M1 | PT-BR localization and dubbing | Yes | Yes | Yes | Guide historical gameplay; local translation tests reported |
| M2 | HD4K and title textures | Yes | Yes | Yes | Guide historical gameplay; texture lookup tests |
| M3 | Local mods and PS2 prompts | Yes | Not established | Not established | Guide documents loader and icon pack |
| D1 | F1 six tabs / 22 pages | Yes | Not established | Yes | menu_layout.h; earlier owner F1 confirmation in handoff |
| D2 | Menu language and search | Yes | Yes | Not established | Guide reports headless tests; labels pending |
| D3 | Capture path and reporting | Yes | Yes | Not established | capture_path CTest, F3/F8 documented |
| D4 | Source-level QA pipeline | Yes | Yes | N/A | Exact-head regression workflows |
| D5 | Workflow security | Yes | Yes | N/A | Exact-head zizmor; actual alert review not certified |
| P1 | Enemy HP modifier | Yes | Not established | Yes | Guide historical 185 to 925 example |
| P2 | Godmode and damage presets | Yes | Yes | Not established | Guide isolated arena; damage_rules CTest |
| P3 | Enemy size and random rolls | Yes | Yes | Not established | Guide records tests, live pending |
| P4 | Drops and Innocent Devil crystals | Yes | Yes | Not established | Guide reports automated/log evidence |
| P5 | Speedhack | Yes | Yes | Not established | Guide measured clocks 0.5–2x; full range not certified |
| P6 | Fairy contact guard | Yes | Yes | Not established | fairy_push.cpp, fairy_push CTest; fork gameplay not credited |
| P7 | Native Stage Select | Yes | Yes | Not established | Native rules and stage_select CTest; live warp pending |
| P8 | Native PC save/load wording | Yes | Not established | Not established | Handoff implementation; live wording pending |
| R1 | Public kit tool and license notices | Yes | Yes | N/A | Source-only packaging/hygiene check; real package pending |
| R2 | RecompLauncher manifest | Yes | Yes | N/A | Current format 1 JSON and historical schema test |
| R3 | Clean install / upgrade | Not established | Not established | N/A | Issue #22; actual package verification pending |
| R4 | Authorized release asset / digest | Not established | Not established | N/A | No final release bytes approved |
| B1 | Pinned SDK and Windows build tooling | Yes | Not established | N/A | CMake and handoff e0de3e4 build |
| B2 | Windows and Linux source regressions | Yes | Yes | N/A | Exact-head regression run 47544899483 |
| B3 | Python helpers | Yes | Yes | N/A | Exact-head run 47544899476 |
| B4 | Advanced quality | Yes | Yes | N/A | Exact-head run 47544899886; applicable executed jobs only |

## Sources

- [Candidate player guide](https://github.com/Neguchads/ccod-xbox-recomp/blob/665b631db8bd8b460ff6190a239d7dd0e4380069/docs/GUIDE.md), [handoff](https://github.com/Neguchads/ccod-xbox-recomp/blob/665b631db8bd8b460ff6190a239d7dd0e4380069/docs/consolidation/HANDOFF.md), [roadmap](https://github.com/Neguchads/ccod-xbox-recomp/blob/665b631db8bd8b460ff6190a239d7dd0e4380069/docs/consolidation/ROADMAP.md), [F1 parity](https://github.com/Neguchads/ccod-xbox-recomp/blob/665b631db8bd8b460ff6190a239d7dd0e4380069/docs/MENU-PARITY.md), [source tree](https://github.com/Neguchads/ccod-xbox-recomp/tree/665b631db8bd8b460ff6190a239d7dd0e4380069/src), [standalone CTest list](https://github.com/Neguchads/ccod-xbox-recomp/blob/665b631db8bd8b460ff6190a239d7dd0e4380069/tools/ci/CMakeLists.txt), [manifest](https://github.com/Neguchads/ccod-xbox-recomp/blob/665b631db8bd8b460ff6190a239d7dd0e4380069/recomplauncher.json). Guide can lag behind runtime: the current handoff removes orbital camera; conflicting 16:10 HUD notes require gameplay verification. No credit for full HUD alignment.
- Exact-head [regression](https://github.com/Neguchads/ccod-xbox-recomp/actions/runs/47544899483), [Python](https://github.com/Neguchads/ccod-xbox-recomp/actions/runs/47544899476), [advanced quality](https://github.com/Neguchads/ccod-xbox-recomp/actions/runs/47544899886), [zizmor](https://github.com/Neguchads/ccod-xbox-recomp/actions/runs/47544899489): four executed workflows passed. CodeQL not executed on this head. Earlier 9/9 CTest and 101 Python with 3 skipped are historical reports; do not present as latest counts.
- [#4](https://github.com/Neguchads/ccod-xbox-recomp/issues/4), [#19](https://github.com/Neguchads/ccod-xbox-recomp/issues/19), [#20](https://github.com/Neguchads/ccod-xbox-recomp/issues/20), [#22](https://github.com/Neguchads/ccod-xbox-recomp/issues/22). Fork gameplay is not upstream acceptance. Native full build and F1 confirmation are historical, not a new test run.

## Release gates (all pending for final candidate)

- [ ] Integration into development with preserved ancestry and review
- [ ] Exact final candidate CI and security findings reviewed
- [ ] Native Windows build and linkage at final candidate
- [ ] Complete campaign and save isolation
- [ ] Rendering defects and performance acceptance
- [ ] Authorized public package and clean install
- [ ] Release owner approval and provenance

## Separate optional/research backlog

- **Temporal reconstruction / TAA / FSR / DLSS:** Prototypes excluded.
- **HDR / frame generation / AO / DXR:** Incomplete or pending.
- **Advanced materials and HD movies:** Partial or pending.
- **Save states:** Not implemented; preference-only Quick Save disabled.
- **Linux / Proton gameplay:** Not homologated.
- **Full analog profiles / dynamic glyphs / Xbox DSP:** Partial.
- **Mortvia independent in-game survey (#19):** Synthetic fork fixture only; research, not a campaign gate.

## Maintenance

Update [PROGRESS.json](PROGRESS.json) only from reviewed evidence, preserving exact revision and source. Run `node tools/render_readme_progress.mjs` then `node tools/render_readme_progress.mjs --check`; review both themes and accessible README text, update this ledger summary and HANDOFF/ROADMAP. The generator has no network or Git side effects. It updates static SVG assets, not audit data automatically. No new schedule or CI dependency introduced. Keep release gate approval independent of percentages.
