# CCOD Xbox Recomp — Road to v1.0.0

**Status:** release plan registered for maintainer review, 2026-12-01. All native QA and release gates remain pending until verified. Repository: [Neguchads/ccod-xbox-recomp](https://github.com/Neguchads/ccod-xbox-recomp).

## Objective and scope freeze

Deliver a stable Windows x64 native port of the supported USA original Xbox game with a complete, uninterrupted normal campaign, working native saves, reliable installation, and truthful documentation. Stable is a quality milestone, not a feature-count milestone. No new rendering engines, arbitrary warps, savestate system, Linux port or additional dependencies are required for 1.0. Existing enhancements are eligible only if verified; otherwise disable them or document them as unsupported. Never distribute proprietary game assets, generated original-game source/code DLLs, personal saves or unlicensed third-party packs.

## Verified starting point

- Latest listed published release: [v0.1.0](https://github.com/Neguchads/ccod-xbox-recomp/releases/tag/v0.1.0), November 3, 2026; Windows ZIP and SHA256SUMS.txt listed. No verification of those asset bytes is claimed.
- [PR #29](https://github.com/Neguchads/ccod-xbox-recomp/pull/29) is open, draft and unmerged. Head `4459ac3f79f4b7859f21c2263b59f3367f1f8783`; five Actions workflows completed successfully on that exact head: CodeQL, zizmor, Linux/Windows standalone regression, Python helpers and advanced quality. Full Windows runtime build, gameplay and security-alert review are not established.
- Original main `77312ca303c287577ad197c3c9023555092cfdff`, development `0f4ec4e42d077412f8147f994b1bc21f1d268804`. Integration contains both histories; backups remain. 17 refs listed previously, including two recovery refs and integration. Legacy branch audit: 99 branch/path comparisons, 42 identical, 48 different, 9 missing in candidate; not semantic equivalence.
- Four open issues at inspection: #4 moving textures, #19 Mortvia survey, #20 fairy push, #22 RecompLauncher.
- Manifest points to a not-yet-published v0.2.0 with placeholder hash and size. Manifest executable `CastlevaniaCOD-Recomp.exe` disagrees with guide/build `CastlevaniaCOD.exe`. Manifest compiler and CMake metadata also need reconciliation with actual build (CMake minimum 3.25; project uses clang toolchain). Verify real package rather than guessing.
- Pinned SDK: `e0de3e44d10443c1c9aad512f36baf133cdd4a60`.

## Milestones and exit gates

| Gate | Work | Required evidence | Ownership |
|---|---|---|---|
| G0 — Consolidation | Freeze scope; review PR #29, old branches, provenance, actual code-scanning/dependency findings and branch rules | Exact-head CI green; preserve parents; no unreviewed conflicting changes; documented dispositions | Maintainer + code reviewer |
| G1 — Native baseline | Build the integration on Windows with the pinned SDK and owner-provided media; run verify.cmd; validate hook linkage, native saves and F1 | Full native build and local tests pass; secret scan passes; actual boot and smoke tests; personal save isolation confirmed | Owner + technical reviewer |
| G2 — Campaign QA | Resolve P0/P1 defects; complete a default-settings campaign from new game through final credits; exercise ordinary save/load, events, bosses and transitions | Signed-off QA matrix with actual build SHA, results and reproducible evidence; no progression blockers or save loss | Owner + volunteer testers |
| G3 — Performance and compatibility | Compare identical scenes and settings to validated baseline; test keyboard, controller, display/audio, suspend/focus behavior and optional validated enhancements | Performance baseline and regression measurements; Windows test configurations documented; no unresolved critical instability | Maintainer + testers |
| G4 — v1.0.0-beta.1 | Publish only a reviewed prerelease package; gather focused reports; fix regressions only | Verified clean install and update, authorized ZIP, checksums, QA feedback and triage; no known P0/P1 in candidate | Maintainer + community |
| G5 — v1.0.0-rc.1 | Freeze candidate code; validate exact delivery archive and launcher integration if claimed | Clean PC install; upgrade preserves saves/settings; all release-blocking tests pass; reviewed security and licenses; independent sign-off | Release owner + reviewer |
| G6 — v1.0.0 | Promote approved development via release PR to main; build/verify final artifact from exact approved commit; publish manually | Exact tag, final ZIP/checksums, authorized contents, release notes, verified manifest or explicit unsupported status, rollback plan | Release owner |

Every change invalidates evidence for the affected build; rerun applicable tests on the final candidate. CI source-only tests do not replace the native build or full campaign playthrough. No release dates are promised. A new beta/RC is issued only when a material change requires it. An internal stabilization build is enough before beta; v0.2.0 is not mandatory just because the old manifest references it.

## G0/G1 — Immediate execution sequence

1. Keep PR #29 draft until its documented gates are satisfied. Inspect actual GitHub Security alerts, not only successful CodeQL/zizmor runs. Check unresolved reviews, mergeability, and exact head/base before integration.
2. Protect main and development: require PRs, appropriate named checks, reviewed changes, disallow force-push/deletion; require maintainer review before release. Administrative access is needed. Do not enable automatic deletion of the permanent development branch. Existing connector cannot apply admin settings.
3. Review divergent legacy files. The graphics pipeline prototype is already preserved but excluded from host build. Missing `publish/public-safe` shader-cache, PNG/mipmap work and tests are not automatically imported. Verify file-level provenance and license, then decide whether recovery is necessary for release; defer nonessential work. Retain all unresolved refs. No branch is deleted just because commits look redundant.
4. On an isolated worktree use the [native validation procedure](https://github.com/Neguchads/ccod-xbox-recomp/blob/integration/consolidate-20261201/docs/consolidation/NATIVE_VALIDATION.md): full Windows build with the pinned SDK, `tools/verify.cmd` (build, source tests and Gitleaks), verify generated hook linkage, and owner-operated runtime checks. Do not launch automatically or use personal saves. No proprietary material is uploaded.
5. Restore only demonstrated behavior if compilation or linkage fails. Keep Quick Save disabled as it serializes settings, not campaign progress. Keep the incomplete alternate menu and graphics prototypes inactive. Stage Select is debug-only and native-destination-only; if unverified or unsafe, leave it unavailable in the public stable build. Do not require it for campaign QA; normal play remains the ground truth.
6. After native checks and technical review pass, merge PR #29 into development using merge commit, not squash. Verify both archived heads are ancestors. Rerun CI on resulting head. All subsequent fixes start from development and are scoped to a bug/QA ticket.

## Issue priority and disposition

| Issue | Priority | Release decision |
|---|---|---|
| [#4](https://github.com/Neguchads/ccod-xbox-recomp/issues/4) moving textures/water/clouds | P1 initially; P0 if it blocks play | Reproduce in Abandoned Castle bridge/river and balcony/cloud/fog; capture identical scenes before/after with default settings. Fix major default-path corruption, no broad renderer rewrite. |
| [#19](https://github.com/Neguchads/ccod-xbox-recomp/issues/19) Mortvia CCODex survey | P2 QA research | Reproduce 10/0 water if useful to #4 or another observed defect; report fork SHA and packet evidence, do not equate fork counts with main rendering correctness. Defer survey tooling if not needed. |
| [#20](https://github.com/Neguchads/ccod-xbox-recomp/issues/20) fairy push toggle | P2 optional | No feature expansion. If already implemented in candidate, verify original default behavior and isolate optional setting; otherwise defer. A demonstrated default-path regression is P1. |
| [#22](https://github.com/Neguchads/ccod-xbox-recomp/issues/22) launcher distribution | P1 for an advertised integration | Verify manifest asset filename, executable, version, size, SHA-256, requirements, legal media flow and clean install. Standalone installation is mandatory; launcher may be deferred only if not advertised as supported. |

P0: crash preventing boot/progress, data corruption/loss, security or unlawful package content. P1: serious regression in a supported default path (major rendering/audio/input issue, broken save/load/installer). P2: non-blocking defect, optional enhancement or documented limitation. P3: cosmetic or future work. Zero unresolved P0/P1 defects in supported release scope; accepted P2/P3 limitations are documented. Do not close an issue based only on CI or absence of a new report.

## G2/G3 — Definition of stable gameplay

Use [QA_MATRIX.md](QA_MATRIX.md). Run a continuous normal Hector campaign through credits without debug warps or cheats; supplementary area/boss tests and disposable-save scenarios provide coverage, not a substitute. Cover original bonus modes if advertised. Verify supported game identity, error messages for unsupported copies, first boot and subsequent boot, controls, audio/cutscenes, native doors/teleporters, inventory/shops/crafting, Innocent Devils, boss events, saving and loading after process restart. Test vanilla/default settings first. Validate optional camera, cheats, minimap and localization only when exposed; fix or disable unverified options. PT-BR/HD4K must be optional, locally supplied and authorized; vanilla play must not depend on them.

Performance acceptance proposal (not existing measurements): capture frame time, FPS, memory/VRAM and stutter in identical scenes/configuration; record hardware/driver and compare to a known working build. Aim for original game timing and smooth pacing, not a fabricated universal FPS guarantee. Investigate repeatable major regression (suggested trigger >10% median frame time on the same setup) and sustained memory growth. Test on the owner's documented Windows setup, and at least one materially different GPU/CPU configuration if possible; claim only validated support. Windows 10 support requires actual tests if advertised. Linux/Proton is experimental/out of scope until independently validated.

## G4/G5 — Public distribution and community

- Use private/disposable test saves; share redacted evidence, not saves/game code. Collect build SHA/tag, GPU/CPU, driver, settings, location, reproduction steps, expected/actual behavior, severity and sanitized logs. Use GitHub Issues as source of truth; Discord routes reports into issues.
- Beta and RC contain no new features. For each accepted patch, rerun targeted regressions and the release gate tests. Candidate must be installable on a clean supported Windows PC using only documented prerequisites and the user's own legally obtained game copy. Exercise first-time local code generation and reuse, update and recovery; verify personal saves/settings are preserved.
- Public build uses `COD_PUBLIC_BUILD=ON`. Review the existing `tools/release_kit.py` and tests before packaging. Verify the actual ZIP allowlist, bundled tools and licenses, exact release file SHA-256, and absence of ISO/XBE, game-derived code DLL/source, private catalog, secrets, local paths, personal saves and unauthorized packs. The packager's synthetic tests are necessary, not proof of final asset compliance.
- Keep existing source-only SBOM/provenance workflow separate from native artifact provenance. Record final build commit, SDK pin, compiler/tool versions, build flags, ZIP file list and hashes; verify final archive independently. AutoVerify is stable-release-only per existing docs, optional hash lookup, not a malware-free certificate.
- Update actual RecompLauncher manifest values only after the final artifact is produced. Check entry executable and metadata against package, never use placeholder size/hash or dead release URL; reconcile build/toolchain requirements and attribution. If launcher cannot be verified, explicitly mark it unsupported and do not advertise verified install.

## G6 — Release checklist

- [ ] Release owner and reviewer accept scope; all supported-path QA rows passed or documented non-blocking exceptions.
- [ ] No open P0/P1 bugs, unresolved material security findings, or known save corruption. Review actual alerts, licenses and provenance. CI on exact release source is green; native build and `tools/verify.cmd` pass.
- [ ] Merge approved release PR to main, preserve history; tag `v1.0.0` at the approved source commit. If merge changes source, repeat relevant build/test gates on final SHA. No force push.
- [ ] Produce exact authorized Windows ZIP and SHA256SUMS.txt. Verify clean install and update from delivery bytes; record hashes, file size, and version. Release notes include supported platform/media, install, known limitations, credits, license scope and rollback instructions.
- [ ] Publish via reviewed GitHub release; verify download and checksum. Keep previous validated release accessible. Update launcher metadata/listings only when real artifact is available and verified. If metadata requires a follow-up commit, record its relationship to the immutable release tag; do not retag different source silently.
- [ ] Homepage in English only with PT-BR link, real screenshots when authorized, dated status, tested platforms and clear stable vs experimental distinctions. Update FEATURE_STATUS, ROADMAP, HANDOFF and user guide; no fabricated progress. Keep optional mods and licenses separate.
- [ ] Triage post-release reports. Halt distribution or mark affected release clearly if serious corruption/security issue emerges, preserve evidence, and issue a reviewed v1.0.1 hotfix. Do not silently replace a released ZIP; publish a new version/checksum.

## Post-1.0 backlog (not release blockers unless an existing regression affects stable scope)

Full savestates and campaign Quick Save, arbitrary room/boss warp, expanded graphics pipeline (TAA, FSR, HDR, DXR, DLSS), recovery of optional legacy graphics enhancements, new menu architecture, Linux/Proton, expanded CCODex and optional gameplay proposals. Preserve history; evaluate separately with provenance and native tests. No additional feature branches until baseline is stable.
