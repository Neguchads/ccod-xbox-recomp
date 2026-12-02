# CCOD v1.0.0 — Native QA matrix

All rows are **Not run** for the proposed stable release until tested on its exact build. Existing source-only CI results are documented separately. Record `PASS`, `FAIL`, `BLOCKED`, or `N/A` with evidence and justification; a required row cannot be N/A simply because it was skipped. Repeat relevant rows after fixes.

## Test record

| Field | Value |
|---|---|
| Candidate tag / commit SHA | Pending |
| SDK revision / compiler / build flags | Pending |
| Windows version / CPU / GPU / driver / RAM | Pending |
| Game region and verified executable identity | Pending |
| Test date / tester / profile | Pending |
| Package SHA-256 | Pending |
| Evidence location (redacted) | Pending |

## Native and gameplay tests

| ID | Scenario | Pass criterion | Priority | Status |
|---|---|---|---|---|
| N01 | Full Windows build and link | Build completes, generated hook binding verified, no unexpected proprietary tracked files | P0 | Not run |
| N02 | Local verification | tools/verify.cmd passes build, tests and Gitleaks | P0 | Not run |
| N03 | First and subsequent start | Legal USA game identified; local preparation completes; next boot reuses compatible generated code | P0 | Not run |
| N04 | Invalid/missing game input | Actionable error; no crash or corruption | P1 | Not run |
| N05 | Default campaign | New game to final credits without cheats/debug warps; all required cutscenes, bosses, events and progression work | P0 | Not run |
| N06 | Native save/load | Save normally, exit, relaunch, load correct slot and progress; repeat across regions | P0 | Not run |
| N07 | Personal save isolation | Disposable test data; pre/post SHA-256 of personal save unchanged | P0 | Not run |
| N08 | Native doors, teleporters and transitions | Correct destinations, collision, enemies, camera, control and subsequent doors | P0 | Not run |
| N09 | Combat and bosses | Attack, dodge, targeting, damage, defeat, rewards and next story event | P0 | Not run |
| N10 | Innocent Devils, inventory, shops and crafting | Core campaign systems work without progression loss | P1 | Not run |
| N11 | Audio/video/cutscenes | Music, voices, effects, movie timing and volume/focus behavior correct enough for normal play | P1 | Not run |
| N12 | #4 moving surfaces | Same Abandoned Castle bridge/river and balcony/cloud/fog scenes compared; no serious default-path visual corruption | P1 | Not run |
| N13 | HUD/camera/minimap | Original HUD and normal camera remain usable; exposed enhancements tested or disabled | P1 | Not run |
| N14 | Input and F1 | Keyboard/mouse and controller, remapping, F1 and physical L3+R3; verify no input capture regressions | P1 | Not run |
| N15 | Options and language | Persist settings; EN/PT-BR labels fit; default behavior preserved | P1 | Not run |
| N16 | Display changes | Window/fullscreen, aspect ratio, tested resolution scaling, focus loss/restore, alt-tab | P1 | Not run |
| N17 | Debug Stage Select | If exposed, original validated destination set only, opt-in, one-shot, incompatible/unsafe/stale requests rejected; actual arrival confirmed | P1 if exposed | Not run |
| N18 | Prototype isolation | No Quick Save auto/hotkey state writes; incomplete render/menu prototypes inactive | P1 | Not run |
| N19 | Optional supported mods | Authorized local PT-BR/HD4K/button prompts; correct priority, removal restores vanilla; no unauthorized content in release | P1 if advertised | Not run |
| N20 | Original bonus modes | Test available/unlocked modes if claimed; document unverified modes | P1 if advertised | Not run |
| N21 | Long session and performance | Compare identical scenes, pacing/timing and memory; no unexplained major regression or crash | P1 | Not run |
| N22 | Runtime self-test/diagnostics | Fresh isolated session evidence; verify-dev-runtime.ps1 on corresponding logs where applicable; F8 redacted report | P1 | Not run |
| N23 | Clean install | Delivery ZIP, documented prerequisites, legal media flow; no developer machine dependencies | P0 | Not run |
| N24 | Upgrade/rollback | Preserve native saves/settings; validated prior build recoverable; document migration limits | P0 | Not run |
| N25 | Final distribution | Exact artifact hash/size, contents and permissions reviewed; no game assets/generated code/secrets/personal saves | P0 | Not run |
| N26 | Launcher | Actual manifest URL, tag, filename, executable, SHA-256 and size match delivery, clean launch; or explicitly unsupported | P1 if advertised | Not run |

## Area coverage log

Not a campaign route or complete map database. `src/common/area_names.h` names these original teleporter-linked IDs; other map IDs are unconfirmed. Record actual stage/room from diagnostics when possible, not guessed identifiers. Cover every additional area encountered during the continuous campaign, including the initial area and final encounter. For each area record entry/exit, required events, enemies/bosses, rendering, save/load where naturally available, and status.

| Area | Known map ID | Status |
|---|---:|---|
| Abandoned Castle (issue #4) | Unconfirmed in current mapping | Not run |
| Baljhet Mountains | 13 | Not run |
| Garibaldi Temple | 2 | Not run |
| Mortvia Aqueduct | 10 | Not run |
| Forest of Jigramunt | 8 | Not run |
| Cordova | 11 | Not run |
| Eneomaos Machine Tower | 3 | Not run |
| Aiolon Ruins | 4 | Not run |
| Infinite Corridor | 9 | Not run |
| Dracula's Castle | 6 | Not run |
| Boss Rush (separate original mode) | 5 | Not run |
| Other campaign areas and original optional challenges | Record actual IDs; do not invent | Not run |

## Defect report template

- Test ID / severity / exact candidate SHA:
- Windows, CPU, GPU, driver, settings and legal game revision:
- Area / room / save context (do not attach save):
- Reproduction steps:
- Expected / actual:
- Reproducibility and impact:
- Redacted evidence / issue URL:
- Retest SHA / result / reviewer:
