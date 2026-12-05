# Castlevania: Curse of Darkness — Recompiled

<p align="center">
  <img src="docs/assets/readme/hero.svg" alt="Castlevania: Curse of Darkness — Recompiled, original Xbox native Windows project" width="100%">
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
  <a href="#how-to-play"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/readme/nav-play-dark.svg"><img src="docs/assets/readme/nav-play.svg" alt="Play on Windows" width="49%"></picture></a>
  <a href="#development-status"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/readme/nav-status-dark.svg"><img src="docs/assets/readme/nav-status.svg" alt="Development status" width="49%"></picture></a>
</p>
<p align="center">
  <a href="#documentation"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/readme/nav-docs-dark.svg"><img src="docs/assets/readme/nav-docs.svg" alt="Guides and modding" width="49%"></picture></a>
  <a href="#community-contributions-welcome"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/readme/nav-community-dark.svg"><img src="docs/assets/readme/nav-community.svg" alt="Join the community" width="49%"></picture></a>
</p>

<a id="the-problem-it-solves"></a>

## Features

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

<details>
<summary>View subsystem evidence cards</summary>

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/assets/readme/subsystems-dark.svg">
  <img src="docs/assets/readme/subsystems.svg" alt="Six subsystem evidence cards: localization and HD4K, menu, rendering, gameplay, Linux/Proton and launcher" width="880">
</picture>

| Area | Evidence and remaining work |
| --- | --- |
| Localization and HD4K | Historical Windows gameplay documented; exact revision not recorded |
| Developer menu | Automated evidence; in-game English label fit pending |
| Rendering | Moving-surface investigation and independent Mortvia water-survey reproduction open |
| Gameplay | Optional fairy push proposal open; full campaign QA pending |
| Linux / Proton | Reproducible gameplay evidence pending |
| RecompLauncher | Manifest present; package hash and size pending |

</details>

[Feature audit](docs/FEATURE_STATUS.md) · [Quality methodology](docs/FEATURE_ASSURANCE.md) · [CI and release automation](docs/CI_AUTOMATION.md)

The dashboard reports the eight entries in the scoped audit at baseline `3578409`. It is a documentary snapshot, not a full feature inventory, new test result or release-readiness score.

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

| Project | Platform |
| --- | --- |
| [Curse of Darkness](https://github.com/Neguchads/ccod-xbox-recomp) | Original Xbox |
| [Dawn of Sorrow](https://github.com/Neguchads/cdos-nintendods-recomp) | Nintendo DS |
| [Aria of Sorrow](https://github.com/Neguchads/caos-gba-recomp) | Game Boy Advance |
| [Symphony of the Night](https://github.com/Neguchads/csotn-saturn-recomp) | Sega Saturn |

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

Gameplay screenshots and videos will be added when publication rights and real captures are available. The banner is original vector artwork, not a gameplay screenshot.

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
