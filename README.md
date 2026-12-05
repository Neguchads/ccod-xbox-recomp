# Castlevania: Curse of Darkness — Recompiled

<p align="center">
  <img src="docs/assets/readme/hero.webp" alt="Castlevania: Curse of Darkness — Recompiled, original Xbox native Windows project" width="100%">
</p>

<p align="center">
  <a href="https://github.com/Neguchads/ccod-xbox-recomp/releases"><img src="https://img.shields.io/github/v/release/Neguchads/ccod-xbox-recomp?style=for-the-badge&amp;label=Releases&amp;color=8b2c43" alt="GitHub releases"></a>
  <a href="https://discord.gg/s7CWbpZJ"><img src="https://img.shields.io/badge/Discord-Community-5865F2?style=for-the-badge" alt="Discord community"></a>
  <a href="README.pt-BR.md"><img src="docs/assets/readme/language-ptbr.svg" alt="Read in Brazilian Portuguese" height="28"></a>
</p>
<p align="center">
  <a href="https://github.com/Neguchads/ccod-xbox-recomp/actions/workflows/ci.yml"><img src="https://github.com/Neguchads/ccod-xbox-recomp/actions/workflows/ci.yml/badge.svg?branch=development" alt="Development Python CI"></a>
  <a href="https://github.com/Neguchads/ccod-xbox-recomp/actions/workflows/regression.yml"><img src="https://github.com/Neguchads/ccod-xbox-recomp/actions/workflows/regression.yml/badge.svg?branch=development" alt="Development regression checks"></a>
  <a href="LICENSE_SCOPE.md"><img src="https://img.shields.io/badge/License-See%20scope-94704b" alt="License scope"></a>
  <a href="https://recomplauncher.com/game/castlevania-cod-recomp"><img src="https://img.shields.io/badge/RecompLauncher-Integration%20listing-57436d" alt="RecompLauncher integration listing"></a>
  <a href="https://recompstore.com/dev/neguchads"><img src="https://img.shields.io/badge/RecompStore-Developer%20profile-34313d" alt="RecompStore developer profile"></a>
</p>

An independent, unofficial native Windows port of **Castlevania: Curse of Darkness** (Xbox, 2005), built with static x86 recompilation using [XboxXBERecomp](https://github.com/TGP482/XboxXBERecomp). Experience the original game with a modern Direct3D 12 runtime, customizable controls, optional HD textures and in-game developer tools.

[Features](#features) · [How to play](#how-to-play) · [Development status](#development-status) · [Community](#community-contributions-welcome) · [Documentation](#documentation) · [Credits](#credits-and-acknowledgments) · [License](#license-and-legal-notice)

**Play** · [Windows installation](#how-to-play) · [Brazilian Portuguese guide](README.pt-BR.md)

**Build or contribute** · [Full technical guide](README.en.md) · [Build from source](README.en.md#build-from-source) · [Feature assurance](docs/FEATURE_ASSURANCE.md)

> **Active development:** [development](https://github.com/Neguchads/ccod-xbox-recomp/tree/development). The default branch and the integration candidates are not interchangeable. The full campaign has not been validated; stable v1.0.0 is the target, not a published certification. Use a legal Xbox USA copy and back up your saves.

<p align="center">
  <a href="#how-to-play"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/readme/nav-play-dark.svg"><img src="docs/assets/readme/nav-play.svg" alt="Play on Windows — PLAYER GUIDE — Installation and downloads — Original Xbox USA game required — Open installation" width="49%"></picture></a>
  <a href="#development-status"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/readme/nav-status-dark.svg"><img src="docs/assets/readme/nav-status.svg" alt="Development status — ROAD TO 1.0 — Evidence, blockers and milestones — Current integration candidates — View progress — Scoped audit: 37.5% (6/16 evidence steps); not release readiness" width="49%"></picture></a>
</p>
<p align="center">
  <a href="#documentation"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/readme/nav-docs-dark.svg"><img src="docs/assets/readme/nav-docs.svg" alt="Guides &amp; documentation — REFERENCE — Controls, mods and build tools — Player and developer documentation — Explore guides" width="49%"></picture></a>
  <a href="#community-contributions-welcome"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/readme/nav-community-dark.svg"><img src="docs/assets/readme/nav-community.svg" alt="Community &amp; contributions — OPEN COLLABORATION — Discord, issues and pull requests — Testing, review and research — Get involved" width="49%"></picture></a>
</p>

<a id="the-problem-it-solves"></a>

## Features

<p align="center">
  <a href="README.en.md#technologies-and-why"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/readme/feature-native-dark.svg"><img src="docs/assets/readme/feature-native.svg" alt="Native execution — DOCUMENTED SCOPE — Static x86 AOT recompilation — Xbox services reconstructed on PC — Direct Windows runtime — View architecture — Scoped audit: not measured" width="49%"></picture></a>
  <a href="https://github.com/Neguchads/ccod-xbox-recomp/issues/4"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/readme/feature-graphics-dark.svg"><img src="docs/assets/readme/feature-graphics.svg" alt="Graphics — NATIVE QA PENDING — Direct3D 8 to Direct3D 12 — Resolution scaling and shadows — Moving-surface defect under review — Rendering investigation — Scoped audit: 0% (0/4 evidence steps); not release readiness" width="49%"></picture></a>
</p>
<p align="center">
  <a href="docs/GUIDE.md#hotkeys"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/readme/feature-controls-dark.svg"><img src="docs/assets/readme/feature-controls.svg" alt="Controls &amp; audio — DOCUMENTED SCOPE — Keyboard, mouse and SDL3 gamepads — F1 / L3 + R3 tools menu — XAudio2 runtime — View controls — Scoped audit: 50% (1/2 evidence steps); not release readiness" width="49%"></picture></a>
  <a href="docs/HUD-CAMERA.md"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/readme/feature-camera-dark.svg"><img src="docs/assets/readme/feature-camera.svg" alt="Camera &amp; HUD — NATIVE QA PENDING — Free and orbital camera profiles — HUD controls and native minimap — See documented limitations — View camera guide — Scoped audit: not measured" width="49%"></picture></a>
</p>
<p align="center">
  <a href="MODDING.md"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/readme/feature-mods-dark.svg"><img src="docs/assets/readme/feature-mods.svg" alt="Mods &amp; localization — HISTORICAL EVIDENCE — Local file and texture replacement — HD4K, PT-BR and PS2 prompts — Authorized optional content only — Explore modding — Scoped audit: 100% (4/4 evidence steps); not release readiness" width="49%"></picture></a>
  <a href="docs/FEATURE_ASSURANCE.md"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/readme/feature-diagnostics-dark.svg"><img src="docs/assets/readme/feature-diagnostics.svg" alt="Diagnostics &amp; QA — SOURCE-LEVEL TESTS — Bug reports and performance logs — C++ and Python regression checks — Full campaign QA pending — View quality policy — Scoped audit: not measured" width="49%"></picture></a>
</p>
<p align="center">
  <a href="docs/CI_AUTOMATION.md"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/readme/feature-distribution-dark.svg"><img src="docs/assets/readme/feature-distribution.svg" alt="Distribution — PACKAGE QA PENDING — Standalone Windows release workflow — RecompLauncher manifest present — Verify actual package hash and size — View release process — Scoped audit: 50% (1/2 evidence steps); not release readiness" width="49%"></picture></a>
  <a href="README.en.md#build-from-source"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/readme/feature-build-dark.svg"><img src="docs/assets/readme/feature-build.svg" alt="Build &amp; development — DOCUMENTED TOOLCHAIN — C++20, Clang and CMake / Ninja — Pinned XboxXBERecomp SDK — Local generation from legal media — Build from source — Scoped audit: not measured" width="49%"></picture></a>
</p>

<details>
<summary>Full feature reference (text)</summary>

| Area | Highlights |
| --- | --- |
| Native execution | Static x86 AOT recompilation; custom Xbox service runtime |
| Graphics | Direct3D 8 translated to Direct3D 12; internal resolution scaling, shadow-volume correction, HD textures |
| Camera & HUD | Free and orbital camera, alternative camera profiles, HUD controls and native minimap; limitations in the guide |
| Gameplay | Difficulty presets, enemy health and size, drop modifiers, HP/MP and economy options |
| Controls | Keyboard, mouse and SDL3 controller remapping; F1 or L3 + R3 in-game menu |
| Audio | XAudio2 runtime, optional local Brazilian Portuguese dubbing |
| Mods & localization | Local file/texture replacement, HD4K, PT-BR and PS2 button prompts; obtain authorized material separately |
| Diagnostics | Bug report captures, performance logging, crash reports and source-level regression tests |
| Distribution | Windows standalone release workflow; RecompLauncher manifest present, release metadata still requires verification |

</details>

[Player guide](docs/GUIDE.md) · [Tools and mods](MODDING.md) · [Camera and HUD](docs/HUD-CAMERA.md) · [Native minimap](docs/MINIMAP.md)

<a id="download-and-play-no-build"></a>
<a id="baixar-e-jogar-sem-compilar"></a>

## How to play

**Windows x64 is the documented test platform.** Linux/Proton remains unverified. See [PC requirements](docs/GUIDE.md#pc-requirements).

1. Obtain a legal copy of the original Xbox USA game.
2. Download a suitable published Windows release from [GitHub Releases](https://github.com/Neguchads/ccod-xbox-recomp/releases), if available, and extract it.
3. Place your own ISO, or `default.xbe` and game directories, in `assets/`.
4. Open `CastlevaniaCOD.exe`. The first start generates the recompiled game code locally; subsequent starts can reuse it.
5. Press **F1** or **L3 + R3** to configure graphics, controls, gameplay and mods.

Verify the published SHA-256 checksums when provided. The RecompLauncher [manifest](recomplauncher.json) still contains placeholder hash and size values; the listing is not proof of a verified installer.

Optional packs: see [credits and original sources](docs/CREDITS.md), [translation guide](docs/TRANSLATION.md) and [modding guide](MODDING.md). Obtain third-party content only from authorized sources; no commercial game files are included.

<a id="project-status"></a>
<a id="estado-do-projeto"></a>

## Development status

<a href="docs/FEATURE_STATUS.md">
<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/assets/readme/project-status-dark.svg">
  <source media="(prefers-color-scheme: light)" srcset="docs/assets/readme/project-status.svg">
  <img alt="Scoped feature audit: 2 gameplay documented, 1 automated evidence, 1 integration ready, 4 open" src="docs/assets/readme/project-status.svg" width="880">
</picture>
</a>

### Subsystem evidence

<p align="center">
  <a href="docs/FEATURE_STATUS.md"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/readme/evidence-localization-dark.svg"><img src="docs/assets/readme/evidence-localization.svg" alt="Localization &amp; HD4K — HISTORICAL GAMEPLAY — 2 entries documented in Windows tests — LOC-001 / TEX-001 — Exact test revision not recorded — View scoped evidence — Scoped audit: 100% (4/4 evidence steps); not release readiness" width="49%"></picture></a>
  <a href="docs/GUIDE.md#implemented-and-tested-waiting-for-in-game-confirmation"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/readme/evidence-menu-dark.svg"><img src="docs/assets/readme/evidence-menu.svg" alt="Developer menu — AUTOMATED EVIDENCE — 1 entry: English language toggle — UI-001 — In-game label fit still pending — View documented test — Scoped audit: 50% (1/2 evidence steps); not release readiness" width="49%"></picture></a>
</p>
<p align="center">
  <a href="https://github.com/Neguchads/ccod-xbox-recomp/issues/4"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/readme/evidence-rendering-dark.svg"><img src="docs/assets/readme/evidence-rendering.svg" alt="Rendering — OPEN / 2 ITEMS — GPU-001 / MAP-001 — Moving surfaces and Mortvia survey — Independent reproduction pending — Open rendering issue — Scoped audit: 0% (0/4 evidence steps); not release readiness" width="49%"></picture></a>
  <a href="https://github.com/Neguchads/ccod-xbox-recomp/issues/20"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/readme/evidence-gameplay-dark.svg"><img src="docs/assets/readme/evidence-gameplay.svg" alt="Gameplay — OPEN / 1 ITEM — GAME-001: fairy contact option — Scoped proposal, not campaign coverage — Full campaign QA remains pending — Open gameplay issue — Scoped audit: 0% (0/2 evidence steps); not release readiness" width="49%"></picture></a>
</p>
<p align="center">
  <a href="docs/GUIDE.md#pc-requirements"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/readme/evidence-linux-dark.svg"><img src="docs/assets/readme/evidence-linux.svg" alt="Linux / Proton — OPEN / 1 ITEM — PLAT-001: reproducible launch — Gameplay and driver evidence pending — No compatibility certification — View platform limits — Scoped audit: 0% (0/2 evidence steps); not release readiness" width="49%"></picture></a>
  <a href="recomplauncher.json"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/readme/evidence-launcher-dark.svg"><img src="docs/assets/readme/evidence-launcher.svg" alt="RecompLauncher — READY IN AUDIT / 1 ITEM — PLAT-002: manifest present — Release asset digest and size pending — Installer acceptance not certified — View manifest — Scoped audit: 50% (1/2 evidence steps); not release readiness" width="49%"></picture></a>
</p>

<details>
<summary>Evidence reference and limitations (text)</summary>

| Area | Evidence and remaining work |
| --- | --- |
| Localization and HD4K | Historical Windows gameplay documented; exact revision not recorded |
| Developer menu | Automated evidence; in-game English label fit pending |
| Rendering | Moving-surface investigation and independent Mortvia water-survey reproduction open |
| Gameplay | Optional fairy push proposal open; full campaign QA pending |
| Linux / Proton | Reproducible gameplay evidence pending |
| RecompLauncher | Manifest present; package hash and size pending |

</details>

[Feature audit](docs/FEATURE_STATUS.md) · [Mortvia water survey](https://github.com/Neguchads/ccod-xbox-recomp/issues/19) · [Quality methodology](docs/FEATURE_ASSURANCE.md) · [CI and release automation](docs/CI_AUTOMATION.md)

The dashboard reports the eight entries in the scoped audit at baseline `3578409`. It is a documentary snapshot, not a full feature inventory, new test result or release-readiness score.

**Scoped audit progress: 37.5% (6/16 evidence steps).** Two of eight entries (25%) have historical gameplay documentation. Each item has two equally weighted evidence steps: recorded implementation evidence and recorded gameplay acceptance evidence. Automated evidence or manifest readiness earns one step; historical gameplay documentation earns two; open items earn zero. These are historical documentation scores, not implementation percentages or current-release certification. N/A means no matching audit items. Other games retain their own evidence dashboards. [Scoring rules and item mapping](docs/readme-showcase/PROGRESS.md).

### Road to stable v1.0.0

| Milestone | Review gate |
| --- | --- |
| Consolidation | [PR #29](https://github.com/Neguchads/ccod-xbox-recomp/pull/29) — native build, review and save isolation required |
| Runtime integration | [PR #32](https://github.com/Neguchads/ccod-xbox-recomp/pull/32) — stacked experimental candidate; not a released feature set |
| Campaign and rendering QA | Full campaign, native saves, graphics and regression evidence |
| Distribution | Verified clean install, package integrity, provenance and launcher acceptance |
| Beta → release candidate → stable | Human approval and verified release gates |

[Release plan proposal](https://github.com/Neguchads/ccod-xbox-recomp/pull/30) · [Current pull requests](https://github.com/Neguchads/ccod-xbox-recomp/pulls)

Native Stage Select ([PR #26](https://github.com/Neguchads/ccod-xbox-recomp/pull/26)) is experimental. The expanded F1/graphics work in PR #32 is under review; no support for TAA, FSR, HDR, DLSS or DXR is certified here.

## Castlevania recompilation ecosystem

We want to develop independent preservation projects around reusable recompilation, runtime services, graphics, audio, input, modding and reproducible quality assurance.

<p align="center">
  <a href="https://github.com/Neguchads/ccod-xbox-recomp"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/readme/ecosystem-ccod-dark.svg"><img src="docs/assets/readme/ecosystem-ccod.svg" alt="Curse of Darkness — ORIGINAL XBOX — Static x86 recompilation — Experimental Windows port — Stable 1.0 target — Explore CCOD — Scoped audit: 37.5% (6/16 evidence steps); not release readiness" width="49%"></picture></a>
  <a href="https://github.com/Neguchads/cdos-nintendods-recomp"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/readme/ecosystem-cdos-dark.svg"><img src="docs/assets/readme/ecosystem-cdos.svg" alt="Dawn of Sorrow — NINTENDO DS — Static ARM9 / ARM7 recompilation — Native PC project — See project-specific release evidence — Explore CDOS" width="49%"></picture></a>
</p>
<p align="center">
  <a href="https://github.com/Neguchads/caos-gba-recomp"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/readme/ecosystem-caos-dark.svg"><img src="docs/assets/readme/ecosystem-caos.svg" alt="Aria of Sorrow — GAME BOY ADVANCE — Static ARM7TDMI recompilation — Native PC development — ROM-backed acceptance pending — Explore CAOS" width="49%"></picture></a>
  <a href="https://github.com/Neguchads/csotn-saturn-recomp"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/readme/ecosystem-csotn-dark.svg"><img src="docs/assets/readme/ecosystem-csotn.svg" alt="Symphony of the Night — SEGA SATURN — SH-2 recompilation research — Windows developer preview — Full campaign not certified — Explore CSOTN" width="49%"></picture></a>
</p>

[Curse of Darkness](https://github.com/Neguchads/ccod-xbox-recomp) · [Dawn of Sorrow](https://github.com/Neguchads/cdos-nintendods-recomp) · [Aria of Sorrow](https://github.com/Neguchads/caos-gba-recomp) · [Symphony of the Night](https://github.com/Neguchads/csotn-saturn-recomp)

Shared engineering: [Chad Standard Recomp](https://github.com/Neguchads/chad-recomp) · [RecompLauncher SDK reference](https://github.com/Neguchads/RecompLauncher-SDK).

These are independent fan projects, not official Konami products. Shared research does not imply identical runtime capabilities or release readiness.

## Community contributions welcome

All help is welcome: testing, bug reports, code reviews, graphics and audio research, performance, documentation and translation. You do not need to be a programmer to contribute.

[Issues](https://github.com/Neguchads/ccod-xbox-recomp/issues) · [Pull requests](https://github.com/Neguchads/ccod-xbox-recomp/pulls) · [Discord](https://discord.gg/s7CWbpZJ) · [Feature assurance](docs/FEATURE_ASSURANCE.md)

Before reporting a problem, check the existing issues, feature audit and your release version. Include the tested build, hardware, reproduction steps, expected and actual behavior, and diagnostic logs where appropriate. Never attach commercial game files, generated game code or personal saves to public reports.

<a id="build-from-source"></a>
<a id="como-compilar"></a>
<a id="technologies-and-why"></a>
<a id="technical-highlights"></a>
<a id="pc-requirements"></a>
<a id="player-guide"></a>
<a id="folder-layout"></a>
<a id="demo"></a>
<a id="problema-que-resolve"></a>
<a id="tecnologias-e-por-quê"></a>
<a id="destaques-técnicos"></a>
<a id="requisitos-de-pc"></a>
<a id="guia-do-jogador"></a>
<a id="organização-das-pastas"></a>
<a id="demonstração"></a>

## Documentation

| Players | Developers |
| --- | --- |
| [Complete English guide](README.en.md) | [Build instructions](README.en.md#build-from-source) |
| [Brazilian Portuguese guide](README.pt-BR.md) | [Technical highlights and technologies](README.en.md#technical-highlights) |
| [Controls and settings](docs/GUIDE.md#hotkeys) | [Feature assurance](docs/FEATURE_ASSURANCE.md) |
| [Tools and mods](MODDING.md) | [CI and distribution](docs/CI_AUTOMATION.md) |
| [Localization](docs/TRANSLATION.md) | [Optional release verification](docs/AUTOVERIFY.md) |
| [Release history](https://github.com/Neguchads/ccod-xbox-recomp/releases) | [Licensing and provenance](LICENSE_SCOPE.md) |

The banner is maintainer-supplied illustrative artwork, not a gameplay screenshot. The original vector banner is retained in the repository as a fallback. Artwork provenance and publication rights must be reviewed before default-branch promotion. Gameplay screenshots and videos will be added when authorized real captures are available.

<a id="credits-and-status"></a>
<a id="créditos-e-estado"></a>

## Credits and acknowledgments

- [TGP482](https://github.com/TGP482) — XboxXBERecomp and upstream runtime work.
- SDL3, Dear ImGui, XAudio2, DirectXTex and the other upstream tools.
- HNNEWGAMES, STR Brasil, MATTH dubs and Os Aristocratas do Giz Vermelho — Brazilian Portuguese translation and dubbing.
- PlatinumMimic — 4K texture pack.
- All contributors, testers, mod authors and original game developers.

[Full credits and sources](docs/CREDITS.md) · [Contributors](https://github.com/Neguchads/ccod-xbox-recomp/graphs/contributors)

<a id="not-included"></a>
<a id="não-inclui"></a>

## License and legal notice

This is an independent, unofficial fan recompilation and preservation project. It is not affiliated with or endorsed by Konami. Original games, characters, marks and proprietary content remain the property of their respective owners.

The repository contains an [MIT license](LICENSE) whose proposed scope is limited to original project code and documentation authored and owned by Neguchads. This does not grant rights to the original Xbox game, generated game code or third-party content. Upstream components retain their applicable licenses. See [license scope](LICENSE_SCOPE.md) and the [XboxXBERecomp notice](LICENSES/XboxXBERecomp-MIT.txt).

No original ISO/XBE, generated game source, recompiled game DLL, commercial assets or personal saves are distributed in the source repository. This notice does not certify distribution compliance.

<a id="pt-br"></a>

**Language:** [Read the full Brazilian Portuguese guide](README.pt-BR.md).

### Optional release verification

[AutoVerify](docs/AUTOVERIFY.md) is an optional stable release-only integrity and VirusTotal hash lookup; it does not certify runtime safety.
