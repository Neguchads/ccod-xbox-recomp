# Native Stage Select — Roadmap

- [x] Trace native destination setter, transition request and gameplay consumer in the supplied local recompilation.
- [x] Implement experimental native destination select, opt-in and request validation.
- [x] Add pure C++ regression test and menu integration; local rule and Python menu tests pass.
- [ ] Run Windows full build, source tests and secret scan using existing project tooling.
- [ ] Verify hook binding and exact guest-image signatures.
- [ ] Verify one nearby destination and one different region with disposable save data; record actual stage/room, collision, player control, enemies and normal doors.
- [ ] Test rejection cases and prove personal save isolation; review transition flags and failure recovery.
- [ ] Cover supported original teleporter destinations before enabling release. Leave unknown maps, towers, Boss Rush and story/boss replay disabled until validated.

No new dependencies. No merge or release until required evidence is available. Existing graphics roadmap remains unchanged. See [technical notes](../STAGE-SELECT.md) and [handoff](HANDOFF.md).

Consolidation: native-only scope retained. Extended destination work is preserved in the archived main history; it is not an active candidate until evidence exists. Stage Select is now in standalone CI with assertions enabled in Release builds.
