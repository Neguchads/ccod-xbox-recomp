# Scoped progress indicators

Date: 2026-12-05. Source: [Feature audit](../FEATURE_STATUS.md), historical baseline `3578409`, as recorded in portfolio candidate `fc61df2de2a9504f4f9600dbf19139ad3053e0ab`. This is an explicitly defined **documentation/evidence maturity index**, not a percentage of code implemented, the game completed, native testing passed, or v1.0 release readiness. No additional game test was performed.

## Method

Each existing audit item contributes two equally weighted evidence steps. This is a presentation convention, not a claim that these steps require equal engineering effort. Score the recorded status only; do not infer acceptance from source code, a green CI job, an open issue, or an unmerged PR.

| Recorded status | Credited steps | Maximum |
| --- | ---: | ---: |
| Gameplay documented (historical, not exact-current-head QA) | 2 | 2 |
| Automated evidence | 1 | 2 |
| Ready (manifest readiness, not installer verification) | 1 | 2 |
| Open | 0 | 2 |

Progress = credited steps / possible steps × 100. No mapped items = N/A. Zero means no credited steps in this inventory, not no work completed. 100% means that all mapped historical audit entries have gameplay documentation, not that the subsystem is fully complete or tested on the current build. The aggregate deduplicates audit IDs and does not average the overlapping cards.

| Audit ID | Recorded status | Steps |
| --- | --- | ---: |
| LOC-001 | Gameplay documented | 2/2 |
| TEX-001 | Gameplay documented | 2/2 |
| UI-001 | Automated evidence | 1/2 |
| GPU-001 | Open | 0/2 |
| MAP-001 | Open | 0/2 |
| GAME-001 | Open | 0/2 |
| PLAT-001 | Open | 0/2 |
| PLAT-002 | Ready | 1/2 |

**Aggregate: 6/16 = 37.5%.** Historical gameplay-documented entries: 2/8 = 25%. Full native build, current revision, campaign, security, package, and human approval gates remain separate.

## Card mapping

| Card | Audit IDs | Steps | Progress |
| --- | --- | ---: | ---: |
| feature-native | None | — | N/A |
| feature-graphics | GPU-001, MAP-001 | 0/4 | 0% |
| feature-controls | UI-001 | 1/2 | 50% |
| feature-camera | None | — | N/A |
| feature-mods | LOC-001, TEX-001 | 4/4 | 100% |
| feature-diagnostics | None | — | N/A |
| feature-distribution | PLAT-002 | 1/2 | 50% |
| feature-build | None | — | N/A |
| evidence-localization | LOC-001, TEX-001 | 4/4 | 100% |
| evidence-menu | UI-001 | 1/2 | 50% |
| evidence-rendering | GPU-001, MAP-001 | 0/4 | 0% |
| evidence-gameplay | GAME-001 | 0/2 | 0% |
| evidence-linux | PLAT-001 | 0/2 | 0% |
| evidence-launcher | PLAT-002 | 1/2 | 50% |
| nav-status | LOC-001, TEX-001, UI-001, GPU-001, MAP-001, GAME-001, PLAT-001, PLAT-002 | 6/16 | 37.5% |
| ecosystem-ccod | LOC-001, TEX-001, UI-001, GPU-001, MAP-001, GAME-001, PLAT-001, PLAT-002 | 6/16 | 37.5% |

Pure navigation cards have no completion indicator. Other ecosystem cards link to their own projects; their scores are not inferred from the CCOD audit. The controls feature card measures only the recorded developer-menu item, not input and audio support. All feature scores apply solely to mapped audit items, not the full feature descriptions.

## Maintenance

When the audit changes, re-read the English status rows, recompute the numerator and denominator, document new item mappings and provenance, update both SVG variants and README alternative text together, and verify visual rendering and exact-head checks. Do not automatically credit a status based on time or a completed PR. These SVGs are static repository assets; no scheduled regeneration is configured by this change. Record updates in HANDOFF and ROADMAP. Preserve the previous evidence snapshot and release gates.
