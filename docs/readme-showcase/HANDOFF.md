# README showcase — handoff

Date: 2026-12-01. Documentation-only feature branch based on development `9310970e702c6db98b5b4ed357aacdbb4c135953`.

## Scope

Use the CDOS Nintendo DS recomp landing page as a structural reference: hero, badges, concise feature table, install flow, evidence dashboard, community links, documentation and legal notice. Preserve the existing full bilingual guides in separate files. Artwork is original SVG and not a game capture. No runtime code or license file changed.

## Evidence and decisions

- Source: CCOD README, GUIDE, FEATURE_STATUS, LICENSE_SCOPE and RecompLauncher manifest on development.
- Dashboard: eight registered audit items at baseline 3578409 (2 gameplay documented, 1 automated evidence, 1 ready, 4 open). This is a scoped historical snapshot, not implementation coverage or full-campaign verification.
- Launcher manifest contains placeholder hash and size, so the badge links to the listing without implying verified distribution.
- The old README's undecided-license sentence conflicts with LICENSE and LICENSE_SCOPE. The guides now describe the actual proposed MIT scope without expanding it.
- PR #26 is development-only/experimental; do not advertise it as stable.
- Preserve old README section anchor destinations by routing readers to the appropriate installation or documentation section. Full original text (apart from navigation, license correction and absolute release links) remains in the language guides.
- No screenshots were published. Obtain authorized real captures before adding them.
- Main and development diverge; do not promote unrelated runtime changes via this docs PR.

## Review gates

Verify GitHub-rendered SVG artwork in light/dark themes and mobile, badge destinations, all guide links and language navigation. Recount the dashboard when the audit changes; update the source baseline and both theme assets together. Review CI results before integration. No build or gameplay test claimed for this documentation-only work.

## Portfolio alignment — 2026-12-05

Reference inventory: CDOS NDS (hero, split language navigation, theme-aware status and subsystem cards), CAOS GBA (same visual family, development-first evidence, roadmap), CSOTN Saturn (honest developer-preview setup and device limitations), Chad Standard Recomp (English-first engineering navigation), RecompLauncher SDK (verified distribution metadata boundary), and saturn-recomp (technical reference, not a game landing page). Only CCOD is modified. The original vector fortress hero and language badge are retained. New locally authored SVG quick-navigation cards and subsystem cards use the semantic light/dark colors in .github/design-system.json; icon artwork is original simple line geometry, not imported library files. Status is still the existing eight-item historical audit, not new gameplay evidence. The dashboard uses no invented completion percentages. All navigation has accessible text alternatives and an ordinary Markdown equivalent. No screenshots exist in the verified development tree; do not represent the artwork as gameplay.

Implementation base: development `a2387b34d8829ac3b85707c58b0ad063c387c6f1`. PR #29 and stacked PR #32 also edit README.md; preserve their reviewed technical changes and the visual layout during reconciliation. PR #30 is closed and unmerged; its proposal remains available as historical planning, not an adopted release. Do not merge any runtime candidate solely for homepage publication. Main remains unchanged until the owner-approved promotion path. Only docs and SVG assets changed. GitHub rendering on mobile and both themes and CI are pending.

## Expanded portfolio layout

The maintainer explicitly approved the four-layer card system and provided the exact finished banner. The attached WebP (2048 × 682; 200968 bytes) is committed unchanged at docs/assets/readme/hero.webp; Git blob e3901aca178f829cb35e23c833e3c8509c7dd3f1, SHA-256 474856ad577d4659145eb3cd4a13c90ad14aa0b32426760dcc3e1f2e8126bf88. The original vector hero remains as a fallback. The new banner is illustrative, not gameplay; underlying artwork provenance/publication rights must be reviewed before public default-branch promotion. No rights transfer is inferred. Both language pages reference the same banner. English remains the landing-page language, and the Brazilian Portuguese guide has a separate link.

Four navigation, eight feature, six evidence, and four ecosystem cards use individual GitHub links, original line icons, semantic theme colors, legible labels, explicit CTA, and alternative text. The feature table and evidence table remain accessible in expandable text sections; the ecosystem has text links, and the existing light/dark status overview stays intact. Features are documented scope, not release certification; evidence cards retain the historical eight-item inventory. The older combined subsystem SVGs remain available for compatibility. Do not merge runtime PRs #29/#32 solely for page publication. No gameplay, build, security policy, release artifact or game data modified. Static verification checks paths, same-page anchors and new SVG safety. Real GitHub rendering, current-head CI and artwork provenance review remain gates.

## Scoped progress bars

Added numerical progress indicators to feature/evidence cards, the development navigation card and CCOD ecosystem card in both themes; all 22 cards share a 420×234 viewBox. The historical audit yields six of sixteen credited evidence steps (37.5%), not v1.0 readiness. Four feature cards are not measured; unrelated navigation and external project cards do not claim completion. README accessible alternative text includes the scoped score, and [PROGRESS.md](PROGRESS.md) defines the exact status weighting, per-item mapping and refresh process. No runtime or release claim changed. Static checks and current-head CI/visual review are required; no automated refresh added.

## Final portfolio evidence model — 2026-12-05

Supersedes the historical 37.5% index with the bounded 46-criterion inventory pinned to runtime 665b631db8bd8b460ff6190a239d7dd0e4380069. Results: 41/46 implementation, 23/46 recorded automated evidence, 8/36 recorded native observations, 0/7 final release gates. Four source workflows passed at the reviewed runtime head, not on this new documentation commit. All 22 cards and the overview have deterministic theme variants. PROGRESS.json is the data source; PROGRESS.md records sources, limitations, optional backlog and maintenance. Node renderer is dependency-free and static; its rendering function was executed twice against the same model for deterministic equality. The local Node CLI and browser rendering have not been independently run. Current candidate HUD notes conflict; orbital mode was removed, no current acceptance credited. Preserve source branches and release gates. No gameplay code modified. A separate combined preview will preserve both runtime and portfolio parents, not promote either permanent branch.

## Combined review preview

This non-promoted integration snapshot merges runtime 665b631db8bd8b460ff6190a239d7dd0e4380069 and visual da3da79cb3a0203cb4e2c13143a581cebe1f7b22 with both parents retained. Resolved only README.md and README.pt-BR.md using the final visual layout, current manifest wording, contribution link, candidate limitations and complete Portuguese runtime guide. All non-documentation runtime files are preserved byte-for-byte. The snapshot does not replace PR #29, #32 or #33; use it to review reconciliation. Revalidate if source heads move. No release approval or publication. Artwork provenance and native gameplay remain blockers.

## Integrated review checkpoint — 2026-12-05

Final preview combines PR #29 (`35594c6`), PR #32 (`665b631`) and PR #33 (`da3da79`), including the current development design contract and original main ancestry. The pre-review merge `8f055180` was checked against all three heads; the current follow-up corrects obsolete orbital camera and FSR 1 descriptions, duplicate/conflicting HUD notes, and the malformed roadmap table. The previous Portuguese historical entries are retained where not superseded. Native validation instructions now target the actual combined review branch. All changes in this follow-up are documentation, evidence-generator input validation and a CI check; runtime code is untouched. The previous runtime and portfolio heads each passed four executed workflows; PR #29 passed five. These are not evidence for the combined head. Verify all applicable checks, including CodeQL, generated SVG consistency and source regressions on the final PR; review actual findings, artwork and third-party provenance, mandatory reviews, owner-operated Windows build/gameplay and save isolation. No automatic merge, branch deletion, main promotion or release.
